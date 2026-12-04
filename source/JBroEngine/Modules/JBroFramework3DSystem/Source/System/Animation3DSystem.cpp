#include <JBro/Framework3DSystem/System/Animation3DSystem.h>

#include <JBro/Asset/Asset.h>
#include <JBro/Canvas/Canvas.h>
#include <JBro/Canvas/Internal/CanvasAccess.h>
#include <JBro/Framework3D/Component/Animator3D.h>
#include <JBro/Framework3D/Component/MeshRenderer3D.h>
#include <JBro/Framework3D/Component/Transform3D.h>
#include <JBro/Framework3D/Scripting/GameScript.h>
#include <JBro/Framework3DSystem/Animation/HumanoidProfile.h>
#include <JBro/Framework3DSystem/Math3DMatrix.h>
#include <JBro/Core/Log.h>
#include <JBro/Runtime/GameObject.h>
#include <JBro/Runtime/ScriptCallGuard.h>

#include <cmath>
#include <cstring>
#include <utility>

namespace JBro::System
{
    namespace
    {
        // 같은 크기의 자세를 옮긴다 - 배열 대입은 다시 잡을 수 있어 프레임 경로에서는 칸마다 옮긴다.
        void CopyPose(const Array<BonePose>& from, Array<BonePose>& to)
        {
            const std::size_t count = from.Size() < to.Size() ? from.Size() : to.Size();
            for (std::size_t bone = 0; bone < count; ++bone)
            {
                to[bone] = from[bone];
            }
        }

        Bool SameHandle(AssetHandle left, AssetHandle right)
        {
            return left.index == right.index && left.generation == right.generation;
        }

        // 묶은 대로 뽑는다 - 리타기팅이면 원본 뼈대로 뽑아 옮기고(D-468), 아니면 트랙이 닿는 뼈를 덮어쓴다.
        void SampleBound(const AnimationClipData& clip, const Array<Int32>& tracks, RetargetBinding& retarget, Float time, Array<BonePose>& pose)
        {
            if (retarget.active)
            {
                SampleRetargeted(clip.animation, retarget, time, pose);
            }
            else
            {
                SampleClip(clip.animation, tracks, time, pose);
            }
        }

        Bool SameText(const String& text, std::string_view name)
        {
            return std::string_view(text.data(), text.size()) == name;
        }

        // **이 애니메이터를 따르는 오브젝트**를 깊이 먼저 돈다(D-460): 애니메이터 오브젝트와 자식들이고, 제 `Animator3D` 를 든 자식 아래는
        // 다른 애니메이터의 것이라 내려가지 않는다(스킨 메시가 가장 가까운 조상의 애니메이터를 따르는 것과 같다, D-458). 할당하지 않는다.
        template <typename TVisit>
        void VisitFollowers(Canvas& canvas, Object::GameObject* root, TVisit&& visit)
        {
            Object::GameObject* stack[64];
            UInt32 depth = 0;
            if (root != nullptr)
            {
                stack[depth.Get()] = root;
                ++depth;
            }
            while (depth > 0)
            {
                --depth;
                Object::GameObject* object = stack[depth.Get()];
                if (object != root && canvas.FindComponentRaw<Component::Animator3D>(object) != nullptr)
                {
                    continue;
                }
                visit(*object);
                const Array<SafePtr<Object::GameObject>>& children = object->GetChildren();
                for (std::size_t at = children.Size(); at > 0; --at)
                {
                    Object::GameObject* child = children[at - 1].TryGet();
                    if (depth < 64 && child != nullptr)
                    {
                        stack[depth.Get()] = child;
                        ++depth;
                    }
                }
            }
        }

        // 소켓 목록에서 그 이름을 찾아 뼈 번호로 푼다. 이름이 같은 소켓이 여럿이면 처음 것이다.
        Bool FindNamedSocket(const Array<ModelSocket>& sockets, const ModelSkeleton& skeleton, std::string_view name,
            Animation3DSystem::ResolvedSocket& resolved)
        {
            for (std::size_t index = 0; index < sockets.Size(); ++index)
            {
                const ModelSocket& socket = sockets[index];
                if (socket.name.empty() || false == SameText(socket.name, name))
                {
                    continue;
                }
                const Int32 bone = FindBone(skeleton, std::string_view(socket.bone.data(), socket.bone.size()));
                if (bone < 0)
                {
                    Log::Write(LogLevel::Warning, "animation", "socket %s points at a bone the skeleton does not have: %s",
                        socket.name.c_str(), socket.bone.c_str());
                    return false;
                }
                resolved.bone = bone;
                resolved.position = socket.position;
                resolved.rotation = socket.rotation;
                resolved.scale = socket.scale;
                return true;
            }
            return false;
        }
    }

    Int32 Animation3DSystem::GetExecutionOrder() const
    {
        return ExecutionOrder;
    }

    void Animation3DSystem::SetAssets(AssetSystem* assets)
    {
        m_assets = assets;
    }

    const Animation3DSystem::State* Animation3DSystem::FindState(InstanceId animator) const
    {
        const UInt32* index = m_stateOf.Find(animator);
        return index != nullptr ? &m_states[index->Get()] : nullptr;
    }

    Animation3DSystem::State* Animation3DSystem::FindState(InstanceId animator)
    {
        const UInt32* index = m_stateOf.Find(animator);
        return index != nullptr ? &m_states[index->Get()] : nullptr;
    }

    const Array<Matrix4x4>* Animation3DSystem::FindSkinMatrices(InstanceId animator) const
    {
        const State* state = FindState(animator);
        return state != nullptr && state->boneCount > 0 ? &state->skin : nullptr;
    }

    const Array<Matrix4x4>* Animation3DSystem::FindSkinMatrices(InstanceId animator, AssetHandle meshSkeleton)
    {
        State* state = FindState(animator);
        if (state == nullptr || state->boneCount == 0 || m_assets == nullptr)
        {
            return nullptr;
        }
        const SkeletonData* target = m_assets->GetSkeleton(state->skeleton);
        const SkeletonData* mesh = meshSkeleton.generation != 0 ? m_assets->GetSkeleton(meshSkeleton) : nullptr;
        if (target == nullptr)
        {
            return nullptr;
        }
        if (mesh == nullptr || mesh == target || mesh->skeleton.bones.IsEmpty())
        {
            return &state->skin;
        }
        MeshPalette* palette = nullptr;
        for (OwnerPtr<MeshPalette>& each : state->meshPalettes)
        {
            if (SameHandle(each->skeleton, meshSkeleton))
            {
                palette = each.Get();
                break;
            }
        }
        if (palette == nullptr)
        {
            // 처음 만난 메시 뼈대다. 여기서 한 번 잡는다.
            state->meshPalettes.Add(MakeOwnerPtr<MeshPalette>());
            palette = state->meshPalettes[state->meshPalettes.Size() - 1].Get();
            palette->skeleton = meshSkeleton;
        }
        const ModelSkeleton& bones = mesh->skeleton;
        const std::size_t count = bones.bones.Size();
        if (palette->skeletonGeneration != mesh->dataGeneration || palette->targetGeneration != state->skeletonGeneration
            || palette->skin.Size() != count)
        {
            palette->skeletonGeneration = mesh->dataGeneration;
            palette->targetGeneration = state->skeletonGeneration;
            palette->animatorBone.Resize(count);
            palette->bindBone.Resize(count);
            palette->skin.Resize(count);
            const Bool mapped = false == mesh->boneMap.IsEmpty() && false == target->boneMap.IsEmpty();
            for (std::size_t bone = 0; bone < count; ++bone)
            {
                const String& name = bones.bones[bone].name;
                const std::string_view view(name.data(), name.size());
                Int32 found = FindBone(target->skeleton, view);
                if (found < 0 && mapped)
                {
                    const std::string_view profile = FindMappedProfile(mesh->boneMap, view);
                    found = profile.empty() ? Int32(-1) : FindMappedBone(target->skeleton, target->boneMap, profile);
                }
                palette->animatorBone[bone] = found;
                palette->bindBone[bone] = static_cast<Int32>(bone);
                // 이어지지 않는 뼈는 이어진 가장 가까운 조상을 따른다(부모가 늘 앞에 있어 이미 풀렸다).
                const Int32 parent = bones.bones[bone].parent;
                if (found < 0 && parent >= 0 && static_cast<std::size_t>(parent.Get()) < bone)
                {
                    palette->animatorBone[bone] = palette->animatorBone[static_cast<std::size_t>(parent.Get())];
                    palette->bindBone[bone] = palette->bindBone[static_cast<std::size_t>(parent.Get())];
                }
            }
            palette->poseSerial = state->poseSerial - 1;
        }
        if (palette->poseSerial != state->poseSerial)
        {
            palette->poseSerial = state->poseSerial;
            for (std::size_t bone = 0; bone < count; ++bone)
            {
                const Int32 at = palette->animatorBone[bone];
                if (at >= 0 && static_cast<std::size_t>(at.Get()) < state->model.Size())
                {
                    const ModelBone& bind = bones.bones[static_cast<std::size_t>(palette->bindBone[bone].Get())];
                    palette->skin[bone] = MultiplyMatrix4x4(state->model[static_cast<std::size_t>(at.Get())], bind.inverseBind);
                }
                else
                {
                    palette->skin[bone] = Matrix4x4{};
                }
            }
        }
        return &palette->skin;
    }

    UInt32 Animation3DSystem::SourceSkeletonGeneration(const AnimationClipData& clip) const
    {
        const SkeletonData* source = m_assets != nullptr && clip.skeletonAsset.generation != 0 ? m_assets->GetSkeleton(clip.skeletonAsset) : nullptr;
        return source != nullptr ? source->dataGeneration : UInt32(0);
    }

    AssetHandle Animation3DSystem::FindSkeleton(Canvas& canvas, const Component::Animator3D& animator) const
    {
        if (animator.skeleton.generation != 0)
        {
            return animator.skeleton;
        }
        if (m_assets == nullptr)
        {
            return {};
        }
        // 이 오브젝트와 자식들의 스킨 메시가 잡은 뼈대다. 깊이 먼저, 처음 만난 것이다.
        Object::GameObject* owner = Internal::CanvasAccess::GetOwner(animator);
        Object::GameObject* stack[64];
        UInt32 depth = 0;
        if (owner != nullptr)
        {
            stack[depth.Get()] = owner;
            ++depth;
        }
        while (depth > 0)
        {
            --depth;
            Object::GameObject* object = stack[depth.Get()];
            if (const auto* renderer = canvas.FindComponentRaw<Component::MeshRenderer3D>(object))
            {
                const MeshData* mesh = renderer->mesh.generation != 0 ? m_assets->GetMesh(renderer->mesh) : nullptr;
                if (mesh != nullptr && mesh->skeletonAsset.generation != 0)
                {
                    return mesh->skeletonAsset;
                }
            }
            const Array<SafePtr<Object::GameObject>>& children = object->GetChildren();
            for (std::size_t at = children.Size(); at > 0; --at)
            {
                Object::GameObject* child = children[at - 1].TryGet();
                if (depth < 64 && child != nullptr)
                {
                    stack[depth.Get()] = child;
                    ++depth;
                }
            }
        }
        return {};
    }

    Bool Animation3DSystem::BindLayerClip(const State& state, AssetHandle clip, UInt32& generation, Array<Int32>& tracks, RetargetBinding& retarget,
        UInt32& sourceGeneration)
    {
        const SkeletonData* skeleton = m_assets != nullptr ? m_assets->GetSkeleton(state.skeleton) : nullptr;
        const AnimationClipData* data = m_assets != nullptr && clip.generation != 0 ? m_assets->GetAnimationClip(clip) : nullptr;
        retarget.active = false;
        if (skeleton == nullptr || data == nullptr)
        {
            generation = 0;
            sourceGeneration = 0;
            tracks.Clear();
            return false;
        }
        sourceGeneration = SourceSkeletonGeneration(*data);
        // 다른 뼈대에서 만든 클립이고 두 뼈대 모두 대응표가 있으면 쉬는 자세 차이를 보정해 옮긴다(D-468). 아니면 이름이 같은 뼈만 받는다(D-451 - 호환 뼈대).
        const SkeletonData* source = data->skeletonAsset.generation != 0 ? m_assets->GetSkeleton(data->skeletonAsset) : nullptr;
        if (source != nullptr && source != skeleton
            && BindRetarget(source->skeleton, source->boneMap, skeleton->skeleton, skeleton->boneMap, data->animation, retarget))
        {
            tracks.Clear();
        }
        else
        {
            BindClipTracks(skeleton->skeleton, data->animation, tracks);
        }
        generation = data->dataGeneration;
        return true;
    }

    Bool Animation3DSystem::Prepare(State& state, AssetHandle skeleton)
    {
        const SkeletonData* data = m_assets != nullptr && skeleton.generation != 0 ? m_assets->GetSkeleton(skeleton) : nullptr;
        if (data == nullptr || data->skeleton.bones.IsEmpty())
        {
            state.boneCount = 0;
            return false;
        }
        const std::size_t bones = data->skeleton.bones.Size();
        state.skeleton = skeleton;
        state.skeletonGeneration = data->dataGeneration;
        state.boneCount = static_cast<UInt32>(bones);
        state.rest.Resize(bones);
        state.pose.Resize(bones);
        state.sample.Resize(bones);
        state.blend.Resize(bones);
        state.model.Resize(bones);
        state.skin.Resize(bones);
        MakeRestPose(data->skeleton, state.rest);
        CopyPose(state.rest, state.pose);
        // 뼈대가 바뀌면 트랙과 마스크의 뼈 번호가 바뀐다 - 다시 묶는다.
        for (Layer& layer : state.layers)
        {
            BindLayerClip(state, layer.clip, layer.clipGeneration, layer.tracks, layer.retarget, layer.sourceGeneration);
            BindLayerClip(state, layer.fromClip, layer.fromGeneration, layer.fromTracks, layer.fromRetarget, layer.fromSourceGeneration);
            RebuildLayerMask(*data, layer);
        }
        ComputeBoneMatrices(data->skeleton, state.pose, state.model);
        ComputeSkinMatrices(data->skeleton, state.model, state.skin);
        return true;
    }

    void Animation3DSystem::Evaluate(State& state, const Component::Animator3D& animator, Float deltaTime)
    {
        const SkeletonData* skeleton = m_assets->GetSkeleton(state.skeleton);
        if (skeleton == nullptr)
        {
            return;
        }
        Object::GameObject* owner = Internal::CanvasAccess::GetOwner(animator);
        const Float step = deltaTime * animator.speed;
        CopyPose(state.rest, state.pose);
        for (UInt32 index = 0; index < state.layers.Size(); ++index)
        {
            Layer& layer = state.layers[index.Get()];
            const AnimationClipData* clip = layer.clip.generation != 0 ? m_assets->GetAnimationClip(layer.clip) : nullptr;
            if (clip == nullptr || false == layer.playing)
            {
                continue;
            }
            // 클립이나 클립이 만들어진 뼈대가 다시 읽혔으면 다시 묶는다(드물다).
            if (clip->dataGeneration != layer.clipGeneration || SourceSkeletonGeneration(*clip) != layer.sourceGeneration)
            {
                BindLayerClip(state, layer.clip, layer.clipGeneration, layer.tracks, layer.retarget, layer.sourceGeneration);
            }
            const Float before = layer.time;
            layer.time = layer.time + step * layer.speed;
            // 이벤트는 시간이 앞으로 흐를 때만이다. 덮어쓰는 레이어는 보일 때(가중치 0 초과)만이고 바탕은 늘이다.
            if (layer.time > before && false == clip->events.IsEmpty()
                && (index == 0 || layer.mode == AnimatorLayerMode::Additive || layer.weight > 0.0f))
            {
                CollectEvents(owner, index, layer, *clip, before, layer.time);
            }
            // 시간이 흐른 뒤에만 "0 초부터" 를 거둔다 - 멈춘 첫 프레임(델타 0)이 지우면 처음 이벤트를 빠뜨린다.
            if (layer.time > before)
            {
                layer.eventsFromStart = false;
            }
            const Float time = WrapClipTime(layer.time, clip->animation.duration, clip->loop);
            // 덮어쓰기는 지금 자세에서 시작해 트랙이 닿는 뼈만 바꾼다 - 클립에 없는 뼈는 아래 레이어의 것이 남는다. 더하기는 쉬는 자세 기준의 차다.
            CopyPose(layer.mode == AnimatorLayerMode::Additive ? state.rest : state.pose, state.sample);
            SampleBound(*clip, layer.tracks, layer.retarget, time, state.sample);
            if (layer.fade > 0.0f && layer.fadeElapsed < layer.fade)
            {
                const AnimationClipData* from = layer.fromClip.generation != 0 ? m_assets->GetAnimationClip(layer.fromClip) : nullptr;
                if (from != nullptr)
                {
                    if (from->dataGeneration != layer.fromGeneration || SourceSkeletonGeneration(*from) != layer.fromSourceGeneration)
                    {
                        BindLayerClip(state, layer.fromClip, layer.fromGeneration, layer.fromTracks, layer.fromRetarget, layer.fromSourceGeneration);
                    }
                    layer.fromTime = layer.fromTime + step * layer.speed;
                    CopyPose(layer.mode == AnimatorLayerMode::Additive ? state.rest : state.pose, state.blend);
                    SampleBound(*from, layer.fromTracks, layer.fromRetarget, WrapClipTime(layer.fromTime, from->animation.duration, from->loop), state.blend);
                    // 앞 클립에서 새 클립으로 넘어가는 비율이다.
                    const Float t = layer.fadeElapsed / layer.fade;
                    const Array<Float> none;
                    BlendPose(state.blend, state.sample, t, none);
                    CopyPose(state.blend, state.sample);
                }
                layer.fadeElapsed = layer.fadeElapsed + step;
            }
            if (layer.mode == AnimatorLayerMode::Additive)
            {
                AddPose(state.pose, state.sample, state.rest, layer.weight, layer.mask);
            }
            else if (index == 0)
            {
                // 레이어 0 은 전신 바탕이다 - 가중치를 보지 않는다.
                CopyPose(state.sample, state.pose);
            }
            else
            {
                BlendPose(state.pose, state.sample, layer.weight, layer.mask);
            }
        }
        ComputeBoneMatrices(skeleton->skeleton, state.pose, state.model);
        ComputeSkinMatrices(skeleton->skeleton, state.model, state.skin);
        ++state.poseSerial;
    }

    void Animation3DSystem::OnUpdate(Canvas& canvas, Float deltaTime)
    {
        m_canvas = &canvas;
        if (m_assets == nullptr)
        {
            return;
        }
        if (m_fired.Capacity() < MaxFiredEvents)
        {
            m_fired.Reserve(MaxFiredEvents);
            m_hookTargets.Reserve(16);
        }
        m_fired.Clear();
        m_firedOverflow = false;
        ++m_stamp;
        canvas.ForEach<Component::Animator3D>([&](Component::Animator3D& animator)
        {
            if (false == animator.IsActiveComponent())
            {
                return;
            }
            const InstanceId instance = animator.GetInstanceId();
            State* state = FindState(instance);
            if (state == nullptr)
            {
                // 처음 만난 애니메이터다. 상태와 레이어 칸을 여기서 한 번 잡는다.
                m_stateOf.TryAdd(instance, static_cast<UInt32>(m_states.Size()));
                m_states.Add(State{});
                state = &m_states[m_states.Size() - 1];
                state->instance = instance;
                state->layers.Resize(MaxAnimatorLayers.Get());
            }
            state->stamp = m_stamp;
            const AssetHandle skeleton = FindSkeleton(canvas, animator);
            const SkeletonData* skeletonData = skeleton.generation != 0 ? m_assets->GetSkeleton(skeleton) : nullptr;
            if (skeletonData == nullptr)
            {
                return;
            }
            if (state->boneCount == 0 || false == SameHandle(state->skeleton, skeleton) || state->skeletonGeneration != skeletonData->dataGeneration)
            {
                if (false == Prepare(*state, skeleton))
                {
                    return;
                }
            }
            // 레이어 0 의 시작 클립이다(`animationClips[startClip]`). 처음 서면 재생한다.
            if (false == state->started)
            {
                state->started = true;
                const Int32 start = animator.startClip;
                if (animator.playOnStart && start >= 0 && static_cast<std::size_t>(start.Get()) < animator.animationClips.Size()
                    && animator.animationClips[static_cast<std::size_t>(start.Get())].generation != 0)
                {
                    Layer& base = state->layers[0];
                    base.clip = animator.animationClips[static_cast<std::size_t>(start.Get())];
                    base.clipIndex = start;
                    BindLayerClip(*state, base.clip, base.clipGeneration, base.tracks, base.retarget, base.sourceGeneration);
                    base.time = 0.0f;
                    base.playing = true;
                    base.eventsFromStart = true;
                    base.fade = 0.0f;
                }
            }
            ApplyLayerSettings(*state, animator);
            ApplyCommands(*state, animator);
            Evaluate(*state, animator, deltaTime);
            WriteBack(*state, animator);
        });
        // 사라진 애니메이터의 상태를 치운다(드물다). 뒤에서 앞으로 맨 끝 것과 바꿔 지운다.
        for (std::size_t index = m_states.Size(); index > 0; --index)
        {
            if (m_states[index - 1].stamp == m_stamp)
            {
                continue;
            }
            const std::size_t last = m_states.Size() - 1;
            m_stateOf.Remove(m_states[index - 1].instance);
            if (index - 1 != last)
            {
                m_states[index - 1] = std::move(m_states[last]);
                if (UInt32* moved = m_stateOf.Find(m_states[index - 1].instance))
                {
                    *moved = static_cast<UInt32>(index - 1);
                }
            }
            m_states.RemoveAt(last);
        }
        DispatchEvents(canvas);
    }

    void Animation3DSystem::CollectEvents(Object::GameObject* owner, UInt32 layerIndex, Layer& layer, const AnimationClipData& clip, Float from, Float to)
    {
        const Float duration = clip.animation.duration;
        // `(low, high]` 안의 이벤트를 차례로 넣는다. `low` 가 음수면 0 초의 것도 든다.
        const auto fire = [&](Float low, Float high) {
            for (const ModelClipEvent& event : clip.events)
            {
                if (event.time > low && event.time <= high)
                {
                    if (m_fired.Size() >= MaxFiredEvents)
                    {
                        m_firedOverflow = true;
                        return;
                    }
                    m_fired.Add(FiredEvent{owner, &event, layerIndex, layer.clipIndex});
                }
            }
        };
        // 반복 클립이 앞 프레임에 꼭 끝에 닿았으면(감은 값 0) 이번은 새 바퀴다 - 0 초의 이벤트를 넣는다(앞 프레임이 끝의 이벤트를 이미 넣었다).
        const Float wrappedFrom = WrapClipTime(from, duration, clip.loop);
        const Bool freshLap = clip.loop && from > 0.0f && wrappedFrom == 0.0f;
        const Float low = layer.eventsFromStart || freshLap ? Float(-1.0f) : wrappedFrom;
        if (false == clip.loop || false == (duration > 0.0f))
        {
            // 한 번 재생은 끝까지만이다. 이미 끝을 지났으면 아무것도 없다.
            if (from < duration || layer.eventsFromStart)
            {
                fire(low, to < duration ? to : duration);
            }
            return;
        }
        // 반복: 이번 걸음이 끝을 넘으면 끝까지 훑고 처음부터 다시 훑는다. 한 프레임이 클립 몇 바퀴를 건너도 한 바퀴만 훑는다(이벤트가 쏟아지지 않게).
        const Float span = to - from;
        const Float start = layer.eventsFromStart ? Float(0.0f) : wrappedFrom;
        if (start + span <= duration)
        {
            fire(low, start + span);
            return;
        }
        fire(low, duration);
        const Float rest = span - (duration - start);
        fire(-1.0f, rest < duration ? WrapClipTime(to, duration, true) : duration);
    }

    void Animation3DSystem::DispatchEvents(Canvas& canvas)
    {
        if (m_firedOverflow)
        {
            Log::Write(LogLevel::Warning, "animation", "more than %u animation events in one update; the rest were dropped",
                static_cast<unsigned>(MaxFiredEvents));
        }
        if (m_fired.IsEmpty())
        {
            return;
        }
        // 훅이 오브젝트를 지워도 지나간 객체 위에서 다음 훅이 불리지 않게 보내는 내내 파괴를 미룬다(§8, 물리의 훅과 같다).
        Canvas::IterationGuard guard(canvas);
        for (const FiredEvent& fired : m_fired)
        {
            Object::GameObject* owner = fired.owner;
            if (owner == nullptr || false == owner->IsActiveInHierarchy())
            {
                continue;
            }
            m_hookTargets.Clear();
            for (const ScriptSlot& slot : owner->GetScripts())
            {
                GameScriptBase* script = slot.reference.TryGet();
                if (script != nullptr && script->IsActiveScript())
                {
                    m_hookTargets.Add(static_cast<GameScript3D*>(script));
                }
            }
            AnimationEvent3D event;
            event.name = fired.event->name.c_str();
            event.time = fired.event->time;
            event.layer = fired.layer;
            event.clip = fired.clip;
            for (GameScript3D* script : m_hookTargets)
            {
                ScriptCallGuard::Call("OnAnimationEvent", [script, &event] { script->OnAnimationEvent(event); });
            }
        }
        m_fired.Clear();
    }

    void Animation3DSystem::ApplyCommands(State& state, Component::Animator3D& animator)
    {
        const UInt32 count = animator.m_commandCount;
        animator.m_commandCount = 0;
        for (UInt32 at = 0; at < count; ++at)
        {
            const Component::Animator3D::Command& command = animator.m_commands[at.Get()];
            if (command.layer >= state.layers.Size())
            {
                continue;
            }
            Layer& layer = state.layers[command.layer.Get()];
            const Bool known = command.clip >= 0 && static_cast<std::size_t>(command.clip.Get()) < animator.animationClips.Size();
            const AssetHandle clip = known ? animator.animationClips[static_cast<std::size_t>(command.clip.Get())] : AssetHandle{};
            switch (command.kind)
            {
            case Component::Animator3D::CommandKind::Play:
            case Component::Animator3D::CommandKind::CrossFade:
            {
                if (clip.generation == 0)
                {
                    break;
                }
                if (command.kind == Component::Animator3D::CommandKind::CrossFade && layer.playing && layer.clip.generation != 0 && command.value > 0.0f)
                {
                    layer.fromClip = layer.clip;
                    layer.fromGeneration = layer.clipGeneration;
                    std::swap(layer.fromTracks, layer.tracks);
                    std::swap(layer.fromRetarget, layer.retarget);
                    layer.fromSourceGeneration = layer.sourceGeneration;
                    layer.fromTime = layer.time;
                    layer.fade = command.value;
                    layer.fadeElapsed = 0.0f;
                }
                else
                {
                    layer.fade = 0.0f;
                    layer.fadeElapsed = 0.0f;
                }
                layer.clip = clip;
                layer.clipIndex = command.clip;
                BindLayerClip(state, clip, layer.clipGeneration, layer.tracks, layer.retarget, layer.sourceGeneration);
                layer.time = 0.0f;
                layer.playing = true;
                layer.eventsFromStart = true;
                break;
            }
            case Component::Animator3D::CommandKind::Stop:
                layer.playing = false;
                layer.fade = 0.0f;
                break;
            case Component::Animator3D::CommandKind::SetWeight:
                layer.weight = command.value < 0.0f ? Float(0.0f) : (command.value > 1.0f ? Float(1.0f) : command.value);
                break;
            case Component::Animator3D::CommandKind::SetAdditive:
                layer.mode = command.flag ? AnimatorLayerMode::Additive : AnimatorLayerMode::Override;
                break;
            case Component::Animator3D::CommandKind::SetMask:
                // 이름은 명령마다 한 번 번호로 푼다 - 프레임마다 견주지 않는다.
                SetLayerMask(state.instance, command.layer, std::string_view(command.bone, std::strlen(command.bone)),
                    static_cast<UInt32>(static_cast<std::uint32_t>(command.value.Get())));
                break;
            case Component::Animator3D::CommandKind::UseMask:
                UseLayerMask(state.instance, command.layer, std::string_view(command.bone, std::strlen(command.bone)));
                break;
            }
        }
    }

    static_assert(Component::Animator3D::LayerCount == 4, "State::applied holds one slot for every layer above the base");

    void Animation3DSystem::ApplyLayerSettings(State& state, const Component::Animator3D& animator)
    {
        const TextStore& store = TextStore::Get();
        for (UInt32 index = 1; index < state.layers.Size(); ++index)
        {
            State::AppliedSettings& applied = state.applied[index.Get() - 1];
            const Component::Animator3D::LayerSettings settings = animator.GetLayerSettings(index);
            const UInt32 maskRevision = store.GetRevision(settings.mask);
            const Bool first = false == applied.valid;
            applied.valid = true;
            Layer& layer = state.layers[index.Get()];
            if (first || applied.weight != settings.weight)
            {
                applied.weight = settings.weight;
                SetLayerWeight(state.instance, index, settings.weight);
            }
            if (first || applied.additive != settings.additive)
            {
                applied.additive = settings.additive;
                layer.mode = settings.additive ? AnimatorLayerMode::Additive : AnimatorLayerMode::Override;
            }
            // 이름은 글자 칸의 번호와 판번호로 바뀐 것을 안다 - 프레임마다 글자를 견주지 않는다.
            if (first || applied.mask.index != settings.mask.index || applied.mask.generation != settings.mask.generation || applied.maskRevision != maskRevision)
            {
                applied.mask = settings.mask;
                applied.maskRevision = maskRevision;
                const ArrayView<const char> text = store.GetText(settings.mask);
                UseLayerMask(state.instance, index, text.Data() != nullptr ? std::string_view(text.Data(), text.Size()) : std::string_view());
            }
            const Bool clipFirst = false == applied.clipValid;
            if (clipFirst || applied.clip != settings.clip)
            {
                const Bool known = settings.clip >= 0 && static_cast<std::size_t>(settings.clip.Get()) < animator.animationClips.Size();
                const AssetHandle clip = known ? animator.animationClips[static_cast<std::size_t>(settings.clip.Get())] : AssetHandle{};
                if (settings.clip < 0)
                {
                    // 처음의 빈 칸은 레이어를 건드리지 않는다(에디터의 미리보기가 시스템 함수로 건 것도 산다). 칸을 비우면 멈춘다.
                    if (false == clipFirst)
                    {
                        layer.playing = false;
                        layer.fade = 0.0f;
                    }
                    applied.clip = settings.clip;
                    applied.clipValid = true;
                }
                else if (clip.generation != 0)
                {
                    // 처음은 `playOnStart` 를 따른다. 그 뒤 칸을 바꾸면 늘 튼다(인스펙터에서 고른 클립이 바로 보인다).
                    if (false == clipFirst || animator.playOnStart)
                    {
                        Play(state.instance, index, clip);
                        layer.clipIndex = settings.clip;
                    }
                    applied.clip = settings.clip;
                    applied.clipValid = true;
                }
                else if (false == known)
                {
                    // 목록 밖의 번호다 - 틀 것이 없다.
                    applied.clip = settings.clip;
                    applied.clipValid = true;
                }
                // 목록 안이지만 아직 실리지 않은 클립이면 그대로 두어 다음 프레임에 다시 본다.
            }
        }
    }

    void Animation3DSystem::RebuildLayerMask(const SkeletonData& skeleton, Layer& layer) const
    {
        if (false == layer.maskName.empty())
        {
            for (const ModelBoneMask& mask : skeleton.masks)
            {
                if (mask.name == layer.maskName)
                {
                    BuildNamedMaskWeights(skeleton.skeleton, mask, layer.mask);
                    return;
                }
            }
            // 없는 이름은 어떤 뼈에도 닿지 않는다 - 모든 뼈 1(전신 덮어쓰기)보다 덜 놀랍다.
            layer.mask.Resize(skeleton.skeleton.bones.Size());
            for (std::size_t bone = 0; bone < layer.mask.Size(); ++bone)
            {
                layer.mask[bone] = 0.0f;
            }
            return;
        }
        if (layer.maskRoot >= 0 || false == layer.mask.IsEmpty())
        {
            BuildMaskWeights(skeleton.skeleton, layer.maskRoot, layer.maskDepth, layer.mask);
        }
    }

    void Animation3DSystem::WriteBack(const State& state, Component::Animator3D& animator) const
    {
        for (std::size_t at = 0; at < Component::Animator3D::LayerCount && at < state.layers.Size(); ++at)
        {
            const Layer& layer = state.layers[at];
            const AnimationClipData* clip = layer.clip.generation != 0 && m_assets != nullptr ? m_assets->GetAnimationClip(layer.clip) : nullptr;
            animator.m_layerTime[at] = clip != nullptr ? WrapClipTime(layer.time, clip->animation.duration, clip->loop) : Float(0.0f);
            // 한 번 재생은 끝을 지나면 서 있다 - 재생 중이 아니다.
            animator.m_layerPlaying[at] = layer.playing && clip != nullptr && (clip->loop || layer.time < clip->animation.duration);
            animator.m_layerClip[at] = layer.playing ? layer.clipIndex : Int32(-1);
        }
    }

    void Animation3DSystem::OnShutdown(Canvas& canvas)
    {
        (void)canvas;
        m_states.Clear();
        m_stateOf.Clear();
        m_canvas = nullptr;
    }

    UInt32 Animation3DSystem::GetSocketSourceRevision(Canvas& canvas, const Component::Animator3D& animator) const
    {
        const State* state = FindState(animator.GetInstanceId());
        if (state == nullptr || state->boneCount == 0 || m_assets == nullptr)
        {
            return 0;
        }
        // 정수 몇 개를 섞는다. 같은 판이 우연히 나올 수 있지만 판은 뼈대·메시 세대가 오를 때만 바뀌므로 겹칠 일이 드물다.
        UInt32 revision = state->skeleton.index * 2654435761u + state->skeleton.generation * 40503u + state->skeletonGeneration;
        UInt32 meshes = 0;
        VisitFollowers(canvas, Internal::CanvasAccess::GetOwner(animator), [&](Object::GameObject& object)
        {
            const auto* renderer = canvas.FindComponentRaw<Component::MeshRenderer3D>(&object);
            if (renderer == nullptr || renderer->mesh.generation == 0)
            {
                return;
            }
            const MeshData* mesh = m_assets->GetMesh(renderer->mesh);
            ++meshes;
            revision = revision * 31u + renderer->mesh.index * 7u + renderer->mesh.generation + (mesh != nullptr ? mesh->dataGeneration : UInt32(0));
        });
        return revision * 31u + meshes + 1u;
    }

    Bool Animation3DSystem::ResolveSocket(Canvas& canvas, const Component::Animator3D& animator, std::string_view name, ResolvedSocket& socket) const
    {
        const State* state = FindState(animator.GetInstanceId());
        const SkeletonData* skeleton = state != nullptr && state->boneCount > 0 && m_assets != nullptr ? m_assets->GetSkeleton(state->skeleton) : nullptr;
        if (skeleton == nullptr || name.empty())
        {
            return false;
        }
        socket = ResolvedSocket{};
        // 1. 뼈대 소켓 - 이 뼈대를 쓰는 모든 메시의 것이다.
        if (FindNamedSocket(skeleton->sockets, skeleton->skeleton, name, socket))
        {
            return true;
        }
        // 2. 이 애니메이터를 따르는 메시의 소켓.
        Bool found = false;
        VisitFollowers(canvas, Internal::CanvasAccess::GetOwner(animator), [&](Object::GameObject& object)
        {
            const auto* renderer = found ? nullptr : canvas.FindComponentRaw<Component::MeshRenderer3D>(&object);
            const MeshData* mesh = renderer != nullptr && renderer->mesh.generation != 0 ? m_assets->GetMesh(renderer->mesh) : nullptr;
            if (mesh != nullptr && FindNamedSocket(mesh->sockets, skeleton->skeleton, name, socket))
            {
                found = true;
            }
        });
        if (found)
        {
            return true;
        }
        // 3. 뼈 이름 - 소켓이 없어도 뼈를 그대로 고른다(오프셋 없음).
        socket = ResolvedSocket{};
        socket.bone = FindBone(skeleton->skeleton, name);
        return socket.bone >= 0;
    }

    Bool Animation3DSystem::ComputeSocketWorld(Canvas& canvas, const Component::Animator3D& animator, const ResolvedSocket& socket,
        Vector3& position, Quaternion& rotation, Vector3& scale) const
    {
        const State* state = FindState(animator.GetInstanceId());
        if (state == nullptr || state->boneCount == 0 || socket.bone < 0 || static_cast<std::size_t>(socket.bone.Get()) >= state->model.Size())
        {
            return false;
        }
        const auto* place = canvas.FindComponentRaw<Component::Transform3D>(Internal::CanvasAccess::GetOwner(animator));
        if (place == nullptr || false == place->worldValid)
        {
            return false;
        }
        Vector3 bonePosition;
        Quaternion boneRotation;
        Vector3 boneScale;
        DecomposeTransformMatrix3D(state->model[static_cast<std::size_t>(socket.bone.Get())], bonePosition, boneRotation, boneScale);
        Vector3 jointPosition;
        Quaternion jointRotation;
        Vector3 jointScale;
        ComposeTransform3D(place->worldPosition, place->worldRotation, place->worldScale, bonePosition, boneRotation, boneScale,
            jointPosition, jointRotation, jointScale);
        ComposeTransform3D(jointPosition, jointRotation, jointScale, socket.position, socket.rotation, socket.scale, position, rotation, scale);
        return true;
    }

    void Animation3DSystem::CollectSocketNames(Canvas& canvas, const Component::Animator3D& animator, Array<String>& names, Bool includeBones) const
    {
        names.Clear();
        const State* state = FindState(animator.GetInstanceId());
        const SkeletonData* skeleton = state != nullptr && state->boneCount > 0 && m_assets != nullptr ? m_assets->GetSkeleton(state->skeleton) : nullptr;
        if (skeleton == nullptr)
        {
            return;
        }
        const auto add = [&](const String& name) {
            if (name.empty())
            {
                return;
            }
            for (std::size_t index = 0; index < names.Size(); ++index)
            {
                if (names[index] == name)
                {
                    return;
                }
            }
            names.Add(name);
        };
        for (std::size_t index = 0; index < skeleton->sockets.Size(); ++index)
        {
            add(skeleton->sockets[index].name);
        }
        VisitFollowers(canvas, Internal::CanvasAccess::GetOwner(animator), [&](Object::GameObject& object)
        {
            const auto* renderer = canvas.FindComponentRaw<Component::MeshRenderer3D>(&object);
            const MeshData* mesh = renderer != nullptr && renderer->mesh.generation != 0 ? m_assets->GetMesh(renderer->mesh) : nullptr;
            for (std::size_t index = 0; mesh != nullptr && index < mesh->sockets.Size(); ++index)
            {
                add(mesh->sockets[index].name);
            }
        });
        for (std::size_t index = 0; includeBones && index < skeleton->skeleton.bones.Size(); ++index)
        {
            add(skeleton->skeleton.bones[index].name);
        }
    }

    Int32 Animation3DSystem::FindSocket(const Component::Animator3D& animator, const char* name)
    {
        State* state = FindState(animator.GetInstanceId());
        if (state == nullptr || m_canvas == nullptr || name == nullptr || *name == '\0')
        {
            return -1;
        }
        const std::string_view wanted(name);
        for (std::size_t index = 0; index < state->scriptSockets.Size(); ++index)
        {
            if (SameText(state->scriptSockets[index].name, wanted))
            {
                return static_cast<Int32>(index);
            }
        }
        ScriptSocket entry;
        entry.revision = GetSocketSourceRevision(*m_canvas, animator);
        entry.found = ResolveSocket(*m_canvas, animator, wanted, entry.socket);
        // 자세가 아직 서지 않았으면(판 0) 번호를 주고 나중에 푼다. 섰는데 없는 이름이면 -1 이다.
        if (false == entry.found && entry.revision != 0)
        {
            return -1;
        }
        entry.name.assign(name);
        state->scriptSockets.Add(std::move(entry));
        return static_cast<Int32>(state->scriptSockets.Size() - 1);
    }

    Bool Animation3DSystem::GetSocketTransform(const Component::Animator3D& animator, Int32 socket, Vector3& position, Quaternion& rotation, Vector3& scale)
    {
        State* state = FindState(animator.GetInstanceId());
        if (state == nullptr || m_canvas == nullptr || socket < 0 || static_cast<std::size_t>(socket.Get()) >= state->scriptSockets.Size())
        {
            return false;
        }
        ScriptSocket& entry = state->scriptSockets[static_cast<std::size_t>(socket.Get())];
        const UInt32 revision = GetSocketSourceRevision(*m_canvas, animator);
        if (revision != entry.revision)
        {
            // 뼈대·소켓이 다시 읽혔다. 같은 이름으로 다시 푼다(드물다).
            entry.revision = revision;
            entry.found = ResolveSocket(*m_canvas, animator, std::string_view(entry.name.data(), entry.name.size()), entry.socket);
        }
        if (false == entry.found)
        {
            return false;
        }
        return ComputeSocketWorld(*m_canvas, animator, entry.socket, position, rotation, scale);
    }

    Bool Animation3DSystem::Play(InstanceId animator, UInt32 layer, AssetHandle clip)
    {
        State* state = FindState(animator);
        if (state == nullptr || layer >= state->layers.Size() || clip.generation == 0)
        {
            return false;
        }
        Layer& target = state->layers[layer.Get()];
        target.clip = clip;
        BindLayerClip(*state, clip, target.clipGeneration, target.tracks, target.retarget, target.sourceGeneration);
        target.time = 0.0f;
        target.playing = true;
        target.eventsFromStart = true;
        target.fade = 0.0f;
        target.fadeElapsed = 0.0f;
        return true;
    }

    Bool Animation3DSystem::SetLayerTime(InstanceId animator, UInt32 layer, Float time)
    {
        State* state = FindState(animator);
        if (state == nullptr || layer >= state->layers.Size() || false == std::isfinite(time))
        {
            return false;
        }
        Layer& target = state->layers[layer.Get()];
        target.time = time;
        // 끌어 옮긴 시간은 지난 것이 아니다 - 그 자리부터 다시 훑는다.
        target.eventsFromStart = false;
        target.fade = 0.0f;
        target.fadeElapsed = 0.0f;
        return true;
    }

    Bool Animation3DSystem::CrossFade(InstanceId animator, UInt32 layer, AssetHandle clip, Float seconds)
    {
        State* state = FindState(animator);
        if (state == nullptr || layer >= state->layers.Size() || clip.generation == 0)
        {
            return false;
        }
        Layer& target = state->layers[layer.Get()];
        if (false == target.playing || target.clip.generation == 0 || false == (seconds > 0.0f))
        {
            return Play(animator, layer, clip);
        }
        // 지금 클립이 앞 클립이 된다. 트랙 배열은 맞바꿔 다시 잡지 않는다.
        target.fromClip = target.clip;
        target.fromGeneration = target.clipGeneration;
        std::swap(target.fromTracks, target.tracks);
        std::swap(target.fromRetarget, target.retarget);
        target.fromSourceGeneration = target.sourceGeneration;
        target.fromTime = target.time;
        target.clip = clip;
        BindLayerClip(*state, clip, target.clipGeneration, target.tracks, target.retarget, target.sourceGeneration);
        target.time = 0.0f;
        target.eventsFromStart = true;
        target.fade = seconds;
        target.fadeElapsed = 0.0f;
        return true;
    }

    Bool Animation3DSystem::SetLayerWeight(InstanceId animator, UInt32 layer, Float weight)
    {
        State* state = FindState(animator);
        if (state == nullptr || layer >= state->layers.Size())
        {
            return false;
        }
        state->layers[layer.Get()].weight = weight < 0.0f ? Float(0.0f) : (weight > 1.0f ? Float(1.0f) : weight);
        return true;
    }

    Bool Animation3DSystem::SetLayerMode(InstanceId animator, UInt32 layer, AnimatorLayerMode mode)
    {
        State* state = FindState(animator);
        if (state == nullptr || layer >= state->layers.Size())
        {
            return false;
        }
        state->layers[layer.Get()].mode = mode;
        return true;
    }

    Bool Animation3DSystem::SetLayerMask(InstanceId animator, UInt32 layer, std::string_view rootBone, UInt32 blendDepth)
    {
        State* state = FindState(animator);
        if (state == nullptr || layer >= state->layers.Size())
        {
            return false;
        }
        Layer& target = state->layers[layer.Get()];
        if (rootBone.empty())
        {
            target.maskRoot = -1;
            target.maskName.clear();
            target.mask.Clear();
            return true;
        }
        const SkeletonData* skeleton = m_assets != nullptr ? m_assets->GetSkeleton(state->skeleton) : nullptr;
        if (skeleton == nullptr)
        {
            return false;
        }
        const Int32 root = FindBone(skeleton->skeleton, rootBone);
        if (root < 0)
        {
            return false;
        }
        target.maskRoot = root;
        target.maskDepth = blendDepth;
        target.maskName.clear();
        BuildMaskWeights(skeleton->skeleton, root, blendDepth, target.mask);
        return true;
    }

    Bool Animation3DSystem::UseLayerMask(InstanceId animator, UInt32 layer, std::string_view mask)
    {
        State* state = FindState(animator);
        if (state == nullptr || layer >= state->layers.Size())
        {
            return false;
        }
        Layer& target = state->layers[layer.Get()];
        target.maskRoot = -1;
        if (mask.empty())
        {
            target.maskName.clear();
            target.mask.Clear();
            return true;
        }
        const SkeletonData* skeleton = m_assets != nullptr ? m_assets->GetSkeleton(state->skeleton) : nullptr;
        target.maskName = String(mask);
        if (skeleton == nullptr)
        {
            // 뼈대가 서면(`Prepare`) 이름으로 짓는다.
            target.mask.Clear();
            return false;
        }
        RebuildLayerMask(*skeleton, target);
        for (const ModelBoneMask& each : skeleton->masks)
        {
            if (SameText(each.name, mask))
            {
                return true;
            }
        }
        Log::Write(LogLevel::Warning, "animation", "the skeleton has no bone mask named %.*s; layer %u touches no bone",
            static_cast<int>(mask.size()), mask.data(), static_cast<unsigned>(layer.Get()));
        return false;
    }
}
