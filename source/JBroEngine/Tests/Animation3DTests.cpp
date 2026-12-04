#include "TestCases.h"
#include "TestModels.h"
#include <JBro/Asset/Asset.h>
#include <JBro/Asset/AssetRegistry.h>
#include <JBro/Asset/ModelDecoder.h>
#include <JBro/Canvas/Canvas.h>
#include <JBro/Core/Core.h>
#include <JBro/Asset/AssetMetaFile.h>
#include <JBro/Asset/ModelImport.h>
#include <JBro/Framework3D/Component/Animator3D.h>
#include <JBro/Framework3D/Component/BoneAttachment3D.h>
#include <JBro/Framework3D/Handle/BoneAttachment3D.h>
#include <JBro/Framework3D/Internal/SystemContext.h>
#include <JBro/Framework3D/Service/Animation3DService.h>
#include <JBro/Framework3D/Handle/Animator3D.h>
#include <JBro/Framework3D/Component/MeshRenderer3D.h>
#include <JBro/Framework3D/Component/Transform3D.h>
#include <JBro/Framework3DSystem/Animation/AnimationPose.h>
#include <JBro/Framework3DSystem/Animation/AnimationRetarget.h>
#include <JBro/Framework3DSystem/Animation/HumanoidProfile.h>
#include <JBro/Framework3DSystem/System/Animation3DSystem.h>
#include <JBro/Framework3DSystem/System/BoneAttachment3DSystem.h>
#include <JBro/Framework3DSystem/System/Transform3DSystem.h>
#include <JBro/Runtime/TextStore.h>
#include <JBro/Platform/WindowsPlatform.h>
#include <JBro/Runtime/GameObject.h>
#include <JBro/Canvas/CanvasFile.h>
#include <JBro/Framework3D/BuiltinComponentProperties3D.h>
#include <JBro/Framework3DSystem/BuiltinComponentTypes3D.h>
#include <JBro/Framework3D/Scripting/GameScript.h>
#include <JBro/Types/Uuid.h>

#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <JBro/Types/Bool.h>
#include <JBro/Types/Float.h>
#include <JBro/Types/Int.h>
#include <JBro/Types/UInt.h>

// **뼈대 애니메이션의 자세 셈과 애니메이터 시스템**(D-457, skeletal-plan §3.3). 시험 모델은 `TestModels::SkinnedGltf` 다:
// `Armature`(z 5) > `Hip` > `Spine`(y 1), 클립 `Wave` 는 Spine 을 Z 둘레로 1 초에 90 도 돌리고 Hip 을 0.5 초에 y 2 로 옮긴다(STEP).
namespace
{
    namespace fs = std::filesystem;

    void Check(JBro::Bool condition, const char* message)
    {
        if (false == condition)
        {
            std::cout << "test failure: " << message << '\n';
            throw std::runtime_error(message);
        }
    }

    JBro::Bool Near(JBro::Float a, JBro::Float b, JBro::Float tolerance = 0.001f)
    {
        return std::fabs((a - b).Get()) <= tolerance.Get();
    }

    // 모델 메타의 그 클립 항목에 클립 설정을 적는다(D-462). 반복은 이제 클립이 정한다 - 시험이 한 번 재생 클립을 만들 때 이 길을 쓴다.
    void WriteClipSettings(const fs::path& metaPath, const JBro::AssetId& clip, const JBro::ModelClipSettings& settings)
    {
        std::string text;
        {
            std::ifstream in(metaPath, std::ios::binary);
            text.assign((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        }
        JBro::AssetMetaFile meta;
        JBro::AssetMetaError error;
        Check(JBro::ParseAssetMetaFile(text.c_str(), text.size(), meta, error), "the model meta reads");
        JBro::Bool found = false;
        for (JBro::AssetSubEntry& entry : meta.subAssets)
        {
            if (entry.id == clip)
            {
                entry.hasClip = true;
                entry.clip = settings;
                found = true;
            }
        }
        Check(found, "the clip has an entry in the model meta");
        const JBro::String written = JBro::FormatAssetMetaFile(meta);
        Check(false == written.empty(), "the meta with clip settings writes");
        std::ofstream out(metaPath, std::ios::binary | std::ios::trunc);
        out.write(written.data(), static_cast<std::streamsize>(written.size()));
    }

    JBro::ModelData DecodeWalker()
    {
        const std::string gltf = TestModels::SkinnedGltf();
        JBro::ModelData model;
        JBro::String error;
        Check(JBro::DecodeModel({reinterpret_cast<const std::byte*>(gltf.data()), static_cast<JBro::UInt32>(gltf.size())}, JBro::ModelFormat::Gltf, {}, {},
                  model, error),
            "the skinned test model decodes");
        return model;
    }

    // 행렬로 점을 옮긴다(`values[row * 4 + column]`, 열 벡터).
    JBro::Vector3 Apply(const JBro::Matrix4x4& matrix, JBro::Vector3 point)
    {
        const JBro::Float* m = matrix.values;
        return JBro::Vector3{m[0] * point.x + m[1] * point.y + m[2] * point.z + m[3], m[4] * point.x + m[5] * point.y + m[6] * point.z + m[7],
            m[8] * point.x + m[9] * point.y + m[10] * point.z + m[11]};
    }

    JBro::Bool NearPoint(JBro::Vector3 a, JBro::Vector3 b)
    {
        return Near(a.x, b.x) && Near(a.y, b.y) && Near(a.z, b.z);
    }

    // **쉬는 자세의 스키닝 행렬은 단위 행렬이다** - 역바인드가 쉬는 자세의 뼈 행렬의 역이기 때문이다(시험 모델은 바인드 = 쉬는 자세).
    // 클립을 1 초에 뽑으면 Spine 이 90 도 돌고 Hip 이 y 2 에 선다. 위 정점은 Spine 을 따라 돈다.
    void TestThePoseSamplesTheClipAndSkins()
    {
        const JBro::ModelData model = DecodeWalker();
        const JBro::ModelSkeleton& skeleton = model.skeletons[0];
        const JBro::ModelAnimation& clip = model.animations[0];
        JBro::Array<JBro::BonePose> pose;
        pose.Resize(skeleton.bones.Size());
        JBro::Array<JBro::Matrix4x4> bones;
        bones.Resize(skeleton.bones.Size());
        JBro::Array<JBro::Matrix4x4> skin;
        skin.Resize(skeleton.bones.Size());
        JBro::MakeRestPose(skeleton, pose);
        JBro::ComputeBoneMatrices(skeleton, pose, bones);
        JBro::ComputeSkinMatrices(skeleton, bones, skin);
        Check(NearPoint(Apply(bones[1], {0.0f, 0.0f, 0.0f}), {0.0f, 1.0f, 5.0f}), "at rest Spine sits at y 1 under the Armature's z 5");
        JBro::Bool identity = true;
        for (std::size_t bone = 0; bone < skin.Size(); ++bone)
        {
            for (JBro::UInt32 at = 0; at < 16; ++at)
            {
                identity = identity && Near(skin[bone].values[at.Get()], (at.Get() % 5 == 0) ? 1.0f : 0.0f);
            }
        }
        Check(identity, "at rest every skinning matrix is the identity");

        JBro::Array<JBro::Int32> tracks;
        JBro::BindClipTracks(skeleton, clip, tracks);
        Check(tracks.Size() == 2 && tracks[0] == 1 && tracks[1] == 0, "the tracks find their bones by name");
        JBro::SampleClip(clip, tracks, 0.5f, pose);
        Check(Near(pose[1].rotation.z, 0.38268f) && Near(pose[1].rotation.w, 0.92388f), "half way the rotation is 45 degrees (shortest-path nlerp)");
        JBro::MakeRestPose(skeleton, pose);
        JBro::SampleClip(clip, tracks, 0.4f, pose);
        Check(Near(pose[0].position.y, 0.0f), "a STEP track holds its earlier key before the next time");
        JBro::SampleClip(clip, tracks, 1.0f, pose);
        Check(Near(pose[0].position.y, 2.0f) && Near(pose[1].rotation.z, 0.70711f), "at the end Hip is lifted and Spine turned 90 degrees");
        JBro::ComputeBoneMatrices(skeleton, pose, bones);
        JBro::ComputeSkinMatrices(skeleton, bones, skin);
        Check(NearPoint(Apply(skin[1], {0.0f, 1.0f, 0.0f}), {0.0f, 3.0f, 0.0f}) && NearPoint(Apply(skin[1], {1.0f, 1.0f, 0.0f}), {0.0f, 4.0f, 0.0f}),
            "a vertex on Spine turns with it about its joint and rises with Hip");
        Check(NearPoint(Apply(skin[0], {1.0f, 0.0f, 0.0f}), {1.0f, 2.0f, 0.0f}), "a vertex on Hip only rises");
    }

    // **시간 맞추기·마스크·섞기·더하기.**
    void TestMasksBlendAndAddLayers()
    {
        Check(Near(JBro::WrapClipTime(2.5f, 1.0f, true), 0.5f) && Near(JBro::WrapClipTime(-0.25f, 1.0f, true), 0.75f), "a looping clip wraps both ways");
        Check(Near(JBro::WrapClipTime(2.5f, 1.0f, false), 1.0f) && Near(JBro::WrapClipTime(-1.0f, 1.0f, false), 0.0f), "a one-shot clip stops at its ends");
        Check(Near(JBro::WrapClipTime(3.0f, 0.0f, true), 0.0f), "a clip of no length stays at 0");

        const JBro::ModelData model = DecodeWalker();
        const JBro::ModelSkeleton& skeleton = model.skeletons[0];
        JBro::Array<JBro::Float> mask;
        JBro::BuildMaskWeights(skeleton, 1, 0, mask);
        Check(mask.Size() == 2 && Near(mask[0], 0.0f) && Near(mask[1], 1.0f), "a mask from Spine takes Spine and leaves Hip");
        JBro::BuildMaskWeights(skeleton, 0, 1, mask);
        Check(Near(mask[0], 0.5f) && Near(mask[1], 1.0f), "a blend depth of 1 starts the root at half and reaches full one bone down");
        JBro::BuildMaskWeights(skeleton, -1, 0, mask);
        Check(Near(mask[0], 1.0f) && Near(mask[1], 1.0f), "no root bone masks nothing");

        JBro::Array<JBro::BonePose> base;
        base.Resize(2);
        JBro::Array<JBro::BonePose> layer;
        layer.Resize(2);
        JBro::MakeRestPose(skeleton, base);
        JBro::MakeRestPose(skeleton, layer);
        layer[0].position = {0.0f, 4.0f, 0.0f};
        layer[1].position = {0.0f, 3.0f, 0.0f};
        JBro::BuildMaskWeights(skeleton, 1, 0, mask);
        JBro::BlendPose(base, layer, 0.5f, mask);
        Check(Near(base[0].position.y, 0.0f) && Near(base[1].position.y, 2.0f), "an override layer moves only the masked bones by its weight");

        JBro::Array<JBro::BonePose> reference;
        reference.Resize(2);
        JBro::MakeRestPose(skeleton, reference);
        JBro::Array<JBro::BonePose> added;
        added.Resize(2);
        JBro::MakeRestPose(skeleton, added);
        JBro::MakeRestPose(skeleton, base);
        base[1].rotation = JBro::FromAxisAngle({0.0f, 0.0f, 1.0f}, JBro::Radian(1.5707963f));
        added[1].rotation = JBro::FromAxisAngle({1.0f, 0.0f, 0.0f}, JBro::Radian(1.5707963f));
        added[0].position = {0.0f, 1.0f, 0.0f};
        const JBro::Array<JBro::Float> none;
        JBro::AddPose(base, added, reference, 1.0f, none);
        const JBro::Quaternion expected = JBro::Multiply(JBro::FromAxisAngle({0.0f, 0.0f, 1.0f}, JBro::Radian(1.5707963f)),
            JBro::FromAxisAngle({1.0f, 0.0f, 0.0f}, JBro::Radian(1.5707963f)));
        Check(Near(base[0].position.y, 1.0f) && Near(base[1].rotation.x, expected.x) && Near(base[1].rotation.y, expected.y) && Near(base[1].rotation.z, expected.z),
            "an additive layer adds its offset from the reference on top of what is there");
    }

    // **애니메이터 시스템**: 뼈대가 비면 자식 스킨 메시가 잡은 뼈대를 쓰고, `playOnStart` 클립을 재생하며, 시간이 흐른 만큼 자세가 선다.
    // 스크립트 조작(크로스페이드·레이어 가중치·마스크)이 다음 프레임의 자세에 들어간다. 애니메이터가 사라지면 상태도 치운다.
    void TestTheSystemAnimatesAnAnimator()
    {
        const fs::path root = fs::temp_directory_path() / L"JBroAnimationProbe·애니";
        fs::remove_all(root);
        fs::create_directories(root / "Art");
        {
            const std::string gltf = TestModels::SkinnedGltf();
            std::ofstream out(root / "Art" / "walker.gltf", std::ios::binary);
            out.write(gltf.data(), static_cast<std::streamsize>(gltf.size()));
        }
        JBro::JMemoryContext memory;
        JBro::WindowsPlatform platform;
        Check(platform.Initialize(memory), "the platform initializes");
        const std::u8string rootText = root.generic_u8string();
        const JBro::String rootPath(reinterpret_cast<const char*>(rootText.data()), rootText.size());
        JBro::AssetRegistry registry;
        JBro::AssetScanOptions options;
        options.createMissingMeta = true;
        JBro::AssetScanReport report;
        Check(registry.Scan(platform, rootPath.c_str(), options, report), "the folder scans");
        JBro::AssetSystem assets;
        Check(assets.Initialize(memory), "the asset system initializes");
        assets.Bind(platform, registry, rootPath.c_str());
        const JBro::AssetRecord* model = registry.FindByPath("Art/walker.gltf");
        JBro::Array<JBro::AssetId> owned;
        registry.CollectOwned(model->id, owned);
        JBro::AssetId meshId;
        JBro::AssetId clipId;
        for (const JBro::AssetId& id : owned)
        {
            meshId = registry.Find(id)->type == JBro::AssetType::Mesh ? id : meshId;
            clipId = registry.Find(id)->type == JBro::AssetType::AnimationClip ? id : clipId;
        }

        JBro::Canvas canvas(JBro::CreateDefaultAllocator());
        JBro::Object::GameObject* character = canvas.CreateObject("character");
        JBro::Object::GameObject* body = canvas.CreateObject("body");
        canvas.AttachComponent<JBro::Component::Transform3D>(character);
        canvas.AttachComponent<JBro::Component::Transform3D>(body);
        body->SetParent(character);
        auto* animator = canvas.AttachComponent<JBro::Component::Animator3D>(character);
        auto* renderer = canvas.AttachComponent<JBro::Component::MeshRenderer3D>(body);
        // 한 번 재생이다 - 반복이면 정확히 1 초에 0 으로 감긴다(감기는 `WrapClipTime` 시험이 본다). 반복은 클립 설정이다(D-462).
        {
            JBro::ModelClipSettings once;
            once.loop = false;
            WriteClipSettings(root / "Art" / "walker.gltf.jmeta", clipId, once);
        }
        // 해석 패스가 하는 일을 손으로 한다.
        renderer->mesh = assets.Load(meshId);
        animator->animationClips.Add(assets.Load(clipId));
        animator->startClip = 0;
        const JBro::MeshData* mesh = assets.GetMesh(renderer->mesh);
        Check(mesh != nullptr && mesh->skeletonAsset.generation != 0, "a skinned mesh holds its skeleton");

        JBro::System::Animation3DSystem system;
        system.SetAssets(&assets);
        system.Initialize(canvas);
        system.Update(canvas, 0.5f);
        const JBro::System::Animation3DSystem::State* state = system.FindState(animator->GetInstanceId());
        Check(state != nullptr && state->boneCount == 2, "an animator without a skeleton takes the one its child's skinned mesh holds");
        Check(Near(state->pose[1].rotation.z, 0.38268f), "the start clip plays: half a second in, Spine is at 45 degrees");
        system.Update(canvas, 0.5f);
        Check(Near(state->pose[1].rotation.z, 0.70711f) && Near(state->pose[0].position.y, 2.0f), "a second later it is at the end");
        const JBro::Array<JBro::Matrix4x4>* skin = system.FindSkinMatrices(animator->GetInstanceId());
        Check(skin != nullptr && skin->Size() == 2 && NearPoint(Apply((*skin)[1], {1.0f, 1.0f, 0.0f}), {0.0f, 4.0f, 0.0f}),
            "the skinning matrices follow the pose");
        system.Update(canvas, 0.25f);
        Check(Near(state->pose[1].rotation.z, 0.70711f), "a one-shot clip holds its last pose past the end");

        // 위 레이어가 Spine 만 덮어쓴다: 같은 클립을 0 에서 시작해 마스크를 Spine 으로.
        const JBro::InstanceId instance = animator->GetInstanceId();
        Check(system.Play(instance, 1, animator->animationClips[0]), "a script plays a clip on layer 1");
        Check(system.SetLayerMask(instance, 1, "Spine", 0), "and masks it to Spine");
        Check(false == system.SetLayerMask(instance, 1, "Tail", 0), "a bone the skeleton does not have is refused");
        Check(system.SetLayerWeight(instance, 1, 1.0f), "at full weight");
        system.Update(canvas, 0.0f);
        Check(Near(state->pose[1].rotation.z, 0.0f) && Near(state->pose[0].position.y, 2.0f),
            "layer 1 at time 0 puts Spine back at rest and leaves Hip to layer 0 (held at its end, lifted)");
        system.SetLayerWeight(instance, 1, 0.0f);
        Check(system.CrossFade(instance, 0, animator->animationClips[0], 1.0f), "a cross-fade starts");
        system.Update(canvas, 0.5f);
        Check(state->pose[1].rotation.z > 0.0f, "half way through the fade the pose mixes the old and the new time");

        // **스크립트의 명령**(D-459): 컴포넌트에 쌓고 다음 갱신이 처리하며, 레이어 상태를 컴포넌트에 돌려 적는다.
        Check(animator->Stop(1) && animator->Play(2, 0) && animator->SetLayerWeight(2, 1.0f) && animator->SetLayerMask(2, "Spine", 0),
            "a script queues commands on the component");
        Check(false == animator->Play(4, 0), "a layer past the last is refused");
        Check(false == animator->SetLayerMask(2, std::string(80, 'x'), 0), "a bone name too long for the command is refused");
        system.Update(canvas, 0.25f);
        Check(animator->IsPlaying(2) && animator->GetLayerClip(2) == 0 && Near(animator->GetLayerTime(2), 0.25f) && false == animator->IsPlaying(1),
            "the next update plays layer 2 from the clip list, stops layer 1, and writes the layer state back");
        Check(Near(state->pose[0].position.y, 2.0f) && state->pose[1].rotation.z > 0.1f && state->pose[1].rotation.z < 0.2f,
            "layer 2 masked to Spine sets Spine a quarter of the way while Hip stays with layer 0");
        Check(animator->Play(2, 7), "a clip number the list does not have is queued");
        system.Update(canvas, 0.0f);
        Check(animator->GetLayerClip(2) == 0, "and ignored by the system, which keeps what it was playing");
        system.Update(canvas, 1.0f);
        Check(false == animator->IsPlaying(2) && Near(animator->GetLayerTime(2), 1.0f), "a one-shot layer past its end holds there and is no longer playing");

        // **스크립트의 핸들**(D-459): 같은 명령을 핸들로 건다. 속도는 모든 레이어에 곱한다.
        JBro::Handle::Animator3D handle = character->GetScriptHandle().GetComponent<JBro::Handle::Animator3D>();
        Check(handle.IsValid() && handle.GetLayerClip(2) == 0 && false == handle.IsPlaying(2), "the handle reads the layer state the system wrote back");
        handle.SetSpeed(2.0f);
        Check(handle.Play(3, 0) && handle.SetLayerMask(3, "Spine") && handle.SetLayerMask(3, nullptr) && handle.CrossFade(3, 0, 0.5f)
                && handle.SetLayerWeight(3, 0.5f) && handle.SetLayerAdditive(3, false),
            "the handle queues commands, and a null bone name clears the mask");
        system.Update(canvas, 0.25f);
        Check(handle.IsPlaying(3) && Near(handle.GetLayerTime(3), 0.5f) && handle.GetSpeed() == 2.0f, "the next update plays layer 3 at twice the speed");
        Check(handle.Stop(3), "the handle stops a layer");
        system.Update(canvas, 0.0f);
        Check(false == handle.IsPlaying(3) && handle.GetLayerClip(3) == -1, "and the stopped layer has no clip");

        canvas.DestroyObject(character);
        canvas.FlushPendingDestroy();
        system.Update(canvas, 0.0f);
        Check(system.FindState(instance) == nullptr, "a destroyed animator's state is cleared");
        system.Shutdown(canvas);
        assets.Shutdown();
        platform.Shutdown();
        fs::remove_all(root);
    }
    // **위 레이어 칸과 뼈대의 이름 마스크**(D-464). 모델 메타의 뼈대 항목에 `Upper`(Spine 1)와 `Half`(Spine 0.5, Hip 0.25, 뼈대에 없는 Tail)를 적는다.
    // 바탕(레이어 0)은 아무것도 틀지 않아 쉬는 자세이고, 레이어 1 이 칸으로 `Wave` 를 `Upper` 로 튼다 - 0.5 초에 Spine 은 45 도, Hip 은 마스크 밖이라 그대로다(클립은 Hip 을 y 2 로 올린다).
    // 칸을 바꾸면 다시 걸리고, 스크립트가 바꾼 것은 칸이 다시 바뀔 때까지 산다. 없는 이름은 어떤 뼈에도 닿지 않는다. 메타를 고쳐 뼈대를 다시 읽으면 이름으로 다시 짓는다.
    void TestUpperLayerSettingsAndNamedMasks()
    {
        const fs::path root = fs::temp_directory_path() / L"JBroMaskProbe·마스크";
        fs::remove_all(root);
        fs::create_directories(root / "Art");
        {
            const std::string gltf = TestModels::SkinnedGltf();
            std::ofstream out(root / "Art" / "walker.gltf", std::ios::binary);
            out.write(gltf.data(), static_cast<std::streamsize>(gltf.size()));
        }
        JBro::JMemoryContext memory;
        JBro::WindowsPlatform platform;
        Check(platform.Initialize(memory), "the platform initializes");
        const std::u8string rootText = root.generic_u8string();
        const JBro::String rootPath(reinterpret_cast<const char*>(rootText.data()), rootText.size());
        JBro::AssetRegistry registry;
        JBro::AssetScanOptions options;
        options.createMissingMeta = true;
        JBro::AssetScanReport report;
        Check(registry.Scan(platform, rootPath.c_str(), options, report), "the folder scans");
        const JBro::AssetRecord* model = registry.FindByPath("Art/walker.gltf");
        Check(model != nullptr, "the model is registered");
        JBro::Array<JBro::AssetId> owned;
        registry.CollectOwned(model->id, owned);
        JBro::AssetId meshId;
        JBro::AssetId skeletonId;
        JBro::AssetId clipId;
        for (const JBro::AssetId& id : owned)
        {
            meshId = registry.Find(id)->type == JBro::AssetType::Mesh ? id : meshId;
            skeletonId = registry.Find(id)->type == JBro::AssetType::Skeleton ? id : skeletonId;
            clipId = registry.Find(id)->type == JBro::AssetType::AnimationClip ? id : clipId;
        }

        // ── 메타의 마스크 ──
        const fs::path metaPath = root / "Art" / "walker.gltf.jmeta";
        const std::u8string metaText = metaPath.generic_u8string();
        const JBro::String metaUtf8(reinterpret_cast<const char*>(metaText.data()), metaText.size());
        JBro::AssetMetaFile meta;
        JBro::AssetMetaError metaError;
        Check(JBro::LoadAssetMetaFile(platform, metaUtf8.c_str(), meta, metaError), "the model meta reads");
        const auto bone = [](const char* name, JBro::Float weight) {
            JBro::ModelMaskBone made;
            made.bone = name;
            made.weight = weight;
            return made;
        };
        JBro::AssetSubEntry* skeletonEntry = nullptr;
        for (std::size_t index = 0; index < meta.subAssets.Size(); ++index)
        {
            skeletonEntry = meta.subAssets[index].id == skeletonId ? &meta.subAssets[index] : skeletonEntry;
        }
        Check(skeletonEntry != nullptr, "the meta lists the skeleton");
        JBro::ModelBoneMask upper;
        upper.name = "Upper";
        upper.bones.Add(bone("Spine", 1.0f));
        JBro::ModelBoneMask half;
        half.name = "Half";
        half.bones.Add(bone("Spine", 0.5f));
        half.bones.Add(bone("Hip", 0.25f));
        half.bones.Add(bone("Tail", 1.0f));
        skeletonEntry->masks.Add(upper);
        skeletonEntry->masks.Add(half);
        const JBro::String written = JBro::FormatAssetMetaFile(meta);
        Check(written.find("Masks:") != JBro::String::npos && written.find("name: Upper") != JBro::String::npos, "the masks are written under the skeleton");
        {
            JBro::AssetMetaFile reread;
            Check(JBro::ParseAssetMetaFile(written.c_str(), written.size(), reread, metaError), "and read back");
            const JBro::AssetSubEntry* entry = nullptr;
            for (std::size_t index = 0; index < reread.subAssets.Size(); ++index)
            {
                entry = reread.subAssets[index].id == skeletonId ? &reread.subAssets[index] : entry;
            }
            Check(entry != nullptr && entry->masks.Size() == 2 && entry->masks[1].name == "Half" && entry->masks[1].bones.Size() == 3
                    && entry->masks[1].bones[1].bone == "Hip" && Near(entry->masks[1].bones[1].weight, 0.25f),
                "with their names and bone weights");
            JBro::Bool changed = true;
            JBro::String refreshError;
            Check(JBro::RefreshModelSubAssets(platform, rootPath.c_str(), "Art/walker.gltf", reread, changed, refreshError), "the sub-asset list refreshes");
            // 다시 가져오기는 항목 배열을 새로 옮겨 넣는다 - 앞의 포인터를 쓰지 않고 다시 찾는다.
            entry = nullptr;
            for (std::size_t index = 0; index < reread.subAssets.Size(); ++index)
            {
                entry = reread.subAssets[index].id == skeletonId ? &reread.subAssets[index] : entry;
            }
            Check(false == changed && entry != nullptr && entry->masks.Size() == 2 && entry->masks[0].name == "Upper",
                "refreshing the sub-asset list keeps the masks");
            JBro::AssetMetaFile wrong = reread;
            for (JBro::AssetSubEntry& each : wrong.subAssets)
            {
                if (each.id == meshId)
                {
                    each.masks.Add(upper);
                }
            }
            JBro::String ignored;
            Check(false == JBro::FormatAssetMetaFile(wrong, ignored), "only a skeleton entry carries masks - the writer refuses a mesh's");
            JBro::String meshMasks = written;
            const std::size_t meshKey = meshMasks.find("Key: Mesh/");
            const std::size_t meshLineEnd = meshKey != JBro::String::npos ? meshMasks.find('\n', meshMasks.find("Id:", meshKey)) : JBro::String::npos;
            Check(meshLineEnd != JBro::String::npos, "the test finds the mesh entry in the text");
            meshMasks.insert(meshLineEnd + 1, "    Masks:\n      - name: Nope\n");
            Check(false == JBro::ParseAssetMetaFile(meshMasks.c_str(), meshMasks.size(), reread, metaError), "a meta with masks on a mesh entry fails to read");
        }
        Check(JBro::SaveAssetMetaFile(platform, metaUtf8.c_str(), meta), "the meta with masks saves");

        JBro::AssetSystem assets;
        Check(assets.Initialize(memory), "the asset system initializes");
        assets.Bind(platform, registry, rootPath.c_str());
        const JBro::AssetHandle skeletonHandle = assets.Load(skeletonId);
        const JBro::SkeletonData* skeleton = assets.GetSkeleton(skeletonHandle);
        Check(skeleton != nullptr && skeleton->masks.Size() == 2, "the loaded skeleton carries its masks");
        JBro::Array<JBro::Float> weights;
        JBro::BuildNamedMaskWeights(skeleton->skeleton, skeleton->masks[1], weights);
        Check(weights.Size() == 2 && Near(weights[0], 0.25f) && Near(weights[1], 0.5f), "a named mask puts each written bone's weight on its number and skips a bone the skeleton lacks");

        JBro::Canvas canvas(JBro::CreateDefaultAllocator());
        JBro::Object::GameObject* character = canvas.CreateObject("character");
        JBro::Object::GameObject* body = canvas.CreateObject("body");
        canvas.AttachComponent<JBro::Component::Transform3D>(character);
        canvas.AttachComponent<JBro::Component::Transform3D>(body);
        body->SetParent(character);
        auto* animator = canvas.AttachComponent<JBro::Component::Animator3D>(character);
        auto* renderer = canvas.AttachComponent<JBro::Component::MeshRenderer3D>(body);
        renderer->mesh = assets.Load(meshId);
        animator->animationClips.Add(assets.Load(clipId));
        animator->startClip = -1;
        animator->layer1Clip = 0;
        JBro::TextStore::Get().Assign(animator->layer1Mask, "Upper", 5);

        JBro::System::Animation3DSystem system;
        system.SetAssets(&assets);
        system.Initialize(canvas);
        system.Update(canvas, 0.5f);
        const JBro::InstanceId instance = animator->GetInstanceId();
        const JBro::System::Animation3DSystem::State* state = system.FindState(instance);
        Check(state != nullptr && state->boneCount == 2, "the animator stands");
        Check(animator->IsPlaying(1) && animator->GetLayerClip(1) == 0 && false == animator->IsPlaying(0), "the layer 1 field plays its clip at the start");
        Check(state->layers[1].mask.Size() == 2 && Near(state->layers[1].mask[0], 0.0f) && Near(state->layers[1].mask[1], 1.0f),
            "through the Upper mask: Spine and not Hip");
        Check(Near(state->pose[1].rotation.z, 0.38268f) && Near(state->pose[0].position.y, 0.0f),
            "half a second in Spine turns 45 degrees and Hip stays at rest although the clip lifts it");

        // 칸을 바꾸면 다음 갱신이 다시 건다.
        JBro::TextStore::Get().Assign(animator->layer1Mask, "Half", 4);
        system.Update(canvas, 0.0f);
        Check(Near(state->layers[1].mask[0], 0.25f) && Near(state->layers[1].mask[1], 0.5f), "a changed mask field is applied again");
        Check(Near(state->pose[0].position.y, 0.5f), "and Hip rises by a quarter of the clip's lift");

        // 스크립트가 바꾼 것은 칸이 다시 바뀔 때까지 산다.
        Check(animator->UseLayerMask(1, "Upper"), "a script picks a mask by name");
        system.Update(canvas, 0.0f);
        system.Update(canvas, 0.0f);
        Check(Near(state->layers[1].mask[0], 0.0f) && Near(state->layers[1].mask[1], 1.0f), "and it holds while the field stays the same");
        JBro::Handle::Animator3D handle = character->GetScriptHandle().GetComponent<JBro::Handle::Animator3D>();
        Check(handle.UseLayerMask(1, "Nope"), "the handle queues a mask the skeleton does not have");
        system.Update(canvas, 0.0f);
        Check(Near(state->layers[1].mask[0], 0.0f) && Near(state->layers[1].mask[1], 0.0f) && Near(state->pose[1].rotation.z, 0.0f),
            "an unknown mask touches no bone");
        Check(false == animator->UseLayerMask(1, std::string(80, 'x')), "a mask name too long for the command is refused");
        Check(handle.UseLayerMask(1, nullptr), "a null name clears the mask");
        system.Update(canvas, 0.0f);
        Check(state->layers[1].mask.IsEmpty() && Near(state->pose[0].position.y, 2.0f), "and the layer covers every bone again");

        // 가중치·더하기·클립 칸.
        animator->layer1Weight = 0.5f;
        animator->layer1Additive = true;
        system.Update(canvas, 0.0f);
        Check(Near(state->layers[1].weight, 0.5f) && state->layers[1].mode == JBro::System::AnimatorLayerMode::Additive, "the weight and additive fields are applied");
        animator->layer1Additive = false;
        animator->layer1Weight = 1.0f;
        animator->layer1Clip = -1;
        system.Update(canvas, 0.0f);
        Check(false == animator->IsPlaying(1), "emptying the clip field stops the layer");
        animator->layer1Clip = 0;
        system.Update(canvas, 0.25f);
        Check(animator->IsPlaying(1) && Near(animator->GetLayerTime(1), 0.25f), "setting it again plays the clip from the start");

        // 메타를 고쳐 뼈대를 다시 읽으면 레이어가 이름으로 다시 짓는다.
        JBro::TextStore::Get().Assign(animator->layer1Mask, "Upper", 5);
        system.Update(canvas, 0.0f);
        skeletonEntry->masks[0].bones[0].weight = 0.5f;
        skeletonEntry->masks[0].bones.Add(bone("Hip", 1.0f));
        Check(JBro::SaveAssetMetaFile(platform, metaUtf8.c_str(), meta), "the edited meta saves");
        Check(assets.ReloadInPlace(skeletonId), "the skeleton reloads in place");
        system.Update(canvas, 0.0f);
        Check(Near(state->layers[1].mask[0], 1.0f) && Near(state->layers[1].mask[1], 0.5f), "a reloaded skeleton rebuilds the layer's mask by name");

        // 캔버스 파일에 칸이 저장되고 다시 읽힌다.
        {
            JBro::Component::RegisterBuiltinComponentProperties3D();
            JBro::Component::RegisterBuiltinComponentTypes3D();
            JBro::Canvas saved(JBro::CreateDefaultAllocator());
            JBro::Object::GameObject* rig = saved.CreateObject("rig");
            auto* stored = saved.AttachComponent<JBro::Component::Animator3D>(rig);
            stored->layer2Clip = 1;
            stored->layer2Weight = 0.75f;
            stored->layer2Additive = true;
            JBro::TextStore::Get().Assign(stored->layer2Mask, "Upper", 5);
            JBro::String text;
            JBro::CanvasFileError error;
            Check(JBro::WriteCanvasText(saved, text, error), "a canvas with layer fields writes");
            Check(text.find("layer2Mask: Upper") != JBro::String::npos, "the mask name is written as text");
            JBro::Canvas loaded(JBro::CreateDefaultAllocator());
            Check(JBro::ReadCanvasText(loaded, text.c_str(), text.size(), error), "and reads back");
            const JBro::Component::Animator3D* back = nullptr;
            loaded.ForEach<JBro::Component::Animator3D>([&](JBro::Component::Animator3D& each) { back = &each; });
            Check(back != nullptr && back->layer2Clip == 1 && Near(back->layer2Weight, 0.75f) && back->layer2Additive
                    && JBro::String(JBro::TextStore::Get().GetText(back->layer2Mask).Data(), JBro::TextStore::Get().GetText(back->layer2Mask).Size()) == "Upper",
                "with the clip, weight, additive and mask of layer 2");
        }

        system.Shutdown(canvas);
        assets.Release(skeletonHandle);
        assets.Shutdown();
        platform.Shutdown();
        fs::remove_all(root);
    }
    // **뼈에 붙이기와 소켓**(D-460). 시험 모델(`TestModels::SkinnedGltf`): `Armature`(z 5) > `Hip` > `Spine`(y 1). 모델 메타의 뼈대 항목에 소켓 `Tip`(Spine 에서 y 0.5)과
    // 없는 뼈를 가리키는 `Broken`, 메시 항목에 `Grip`(Hip 에서 x 1)을 적는다. 캐릭터는 x 10 에 서고 애니메이터를 든다.
    void TestABoneAttachmentFollowsItsSocket()
    {
        const fs::path root = fs::temp_directory_path() / L"JBroSocketProbe·소켓";
        fs::remove_all(root);
        fs::create_directories(root / "Art");
        {
            const std::string gltf = TestModels::SkinnedGltf();
            std::ofstream out(root / "Art" / "walker.gltf", std::ios::binary);
            out.write(gltf.data(), static_cast<std::streamsize>(gltf.size()));
        }
        JBro::JMemoryContext memory;
        JBro::WindowsPlatform platform;
        Check(platform.Initialize(memory), "the platform initializes");
        const std::u8string rootText = root.generic_u8string();
        const JBro::String rootPath(reinterpret_cast<const char*>(rootText.data()), rootText.size());
        JBro::AssetRegistry registry;
        JBro::AssetScanOptions options;
        options.createMissingMeta = true;
        JBro::AssetScanReport report;
        Check(registry.Scan(platform, rootPath.c_str(), options, report), "the folder scans");
        const JBro::AssetRecord* model = registry.FindByPath("Art/walker.gltf");
        Check(model != nullptr, "the model is registered");
        JBro::Array<JBro::AssetId> owned;
        registry.CollectOwned(model->id, owned);
        JBro::AssetId meshId;
        JBro::AssetId skeletonId;
        JBro::AssetId clipId;
        for (const JBro::AssetId& id : owned)
        {
            meshId = registry.Find(id)->type == JBro::AssetType::Mesh ? id : meshId;
            skeletonId = registry.Find(id)->type == JBro::AssetType::Skeleton ? id : skeletonId;
            clipId = registry.Find(id)->type == JBro::AssetType::AnimationClip ? id : clipId;
        }

        // ── 메타의 소켓 ──────────────────────────────────────────────
        const fs::path metaPath = root / "Art" / "walker.gltf.jmeta";
        const std::u8string metaText = metaPath.generic_u8string();
        const JBro::String metaUtf8(reinterpret_cast<const char*>(metaText.data()), metaText.size());
        JBro::AssetMetaFile meta;
        JBro::AssetMetaError metaError;
        Check(JBro::LoadAssetMetaFile(platform, metaUtf8.c_str(), meta, metaError), "the model meta reads");
        const auto socket = [](const char* name, const char* bone, JBro::Vector3 position) {
            JBro::ModelSocket made;
            made.name = name;
            made.bone = bone;
            made.position = position;
            return made;
        };
        JBro::AssetSubEntry* skeletonEntry = nullptr;
        JBro::AssetSubEntry* meshEntry = nullptr;
        JBro::AssetSubEntry* clipEntry = nullptr;
        for (std::size_t index = 0; index < meta.subAssets.Size(); ++index)
        {
            skeletonEntry = meta.subAssets[index].id == skeletonId ? &meta.subAssets[index] : skeletonEntry;
            meshEntry = meta.subAssets[index].id == meshId ? &meta.subAssets[index] : meshEntry;
            clipEntry = meta.subAssets[index].id == clipId ? &meta.subAssets[index] : clipEntry;
        }
        Check(skeletonEntry != nullptr && meshEntry != nullptr && clipEntry != nullptr, "the meta lists the skeleton, the mesh and the clip");
        skeletonEntry->sockets.Add(socket("Tip", "Spine", {0.0f, 0.5f, 0.0f}));
        skeletonEntry->sockets.Add(socket("Broken", "NoSuchBone", {0.0f, 0.0f, 0.0f}));
        meshEntry->sockets.Add(socket("Grip", "Hip", {1.0f, 0.0f, 0.0f}));
        {
            JBro::AssetMetaFile wrong = meta;
            for (std::size_t index = 0; index < wrong.subAssets.Size(); ++index)
            {
                if (wrong.subAssets[index].id == clipId)
                {
                    wrong.subAssets[index].sockets.Add(socket("Nope", "Hip", {}));
                }
            }
            JBro::String ignored;
            Check(false == JBro::FormatAssetMetaFile(wrong, ignored), "a clip entry may not carry sockets - the writer refuses");
        }
        const JBro::String written = JBro::FormatAssetMetaFile(meta);
        Check(written.find("Sockets:") != JBro::String::npos && written.find("bone: Spine") != JBro::String::npos, "the sockets are written under their entries");
        {
            JBro::AssetMetaFile reread;
            Check(JBro::ParseAssetMetaFile(written.c_str(), written.size(), reread, metaError), "and read back");
            const JBro::AssetSubEntry* entry = nullptr;
            for (std::size_t index = 0; index < reread.subAssets.Size(); ++index)
            {
                entry = reread.subAssets[index].id == skeletonId ? &reread.subAssets[index] : entry;
            }
            Check(entry != nullptr && entry->sockets.Size() == 2 && entry->sockets[0].name == "Tip" && entry->sockets[0].bone == "Spine"
                    && Near(entry->sockets[0].position.y, 0.5f),
                "with their names, bones and offsets");
            // 다시 가져와도 같은 키의 소켓은 산다.
            JBro::Bool changed = true;
            JBro::String refreshError;
            Check(JBro::RefreshModelSubAssets(platform, rootPath.c_str(), "Art/walker.gltf", reread, changed, refreshError) && false == changed,
                "refreshing the sub-asset list keeps the sockets and changes nothing");
            JBro::String clipSockets = written;
            const std::size_t clipKey = clipSockets.find("Key: AnimationClip/");
            const std::size_t clipLineEnd = clipKey != JBro::String::npos ? clipSockets.find('\n', clipSockets.find("Id:", clipKey)) : JBro::String::npos;
            Check(clipLineEnd != JBro::String::npos, "the test finds the clip entry in the text");
            clipSockets.insert(clipLineEnd + 1, "    Sockets:\n      - name: Nope\n        bone: Hip\n");
            Check(false == JBro::ParseAssetMetaFile(clipSockets.c_str(), clipSockets.size(), reread, metaError), "a meta with sockets on a clip entry fails to read");
        }
        Check(JBro::SaveAssetMetaFile(platform, metaUtf8.c_str(), meta), "the meta with sockets saves");

        JBro::AssetSystem assets;
        Check(assets.Initialize(memory), "the asset system initializes");
        assets.Bind(platform, registry, rootPath.c_str());
        JBro::Canvas canvas(JBro::CreateDefaultAllocator());
        JBro::Object::GameObject* character = canvas.CreateObject("character");
        JBro::Object::GameObject* body = canvas.CreateObject("body");
        JBro::Object::GameObject* sword = canvas.CreateObject("sword");
        JBro::Object::GameObject* gem = canvas.CreateObject("gem");
        canvas.AttachComponent<JBro::Component::Transform3D>(character)->position = {10.0f, 0.0f, 0.0f};
        canvas.AttachComponent<JBro::Component::Transform3D>(body);
        canvas.AttachComponent<JBro::Component::Transform3D>(sword);
        canvas.AttachComponent<JBro::Component::Transform3D>(gem)->position = {0.0f, 0.0f, 1.0f};
        body->SetParent(character);
        sword->SetParent(character);
        gem->SetParent(sword);
        auto* animator = canvas.AttachComponent<JBro::Component::Animator3D>(character);
        auto* renderer = canvas.AttachComponent<JBro::Component::MeshRenderer3D>(body);
        auto* attachment = canvas.AttachComponent<JBro::Component::BoneAttachment3D>(sword);
        Check(animator != nullptr && renderer != nullptr && attachment != nullptr, "the components attach");
        renderer->mesh = assets.Load(meshId);
        animator->playOnStart = false;
        const JBro::MeshData* mesh = assets.GetMesh(renderer->mesh);
        const JBro::SkeletonData* skeleton = mesh != nullptr ? assets.GetSkeleton(mesh->skeletonAsset) : nullptr;
        Check(skeleton != nullptr && skeleton->sockets.Size() == 2 && mesh->sockets.Size() == 1 && mesh->sockets[0].name == "Grip",
            "loading reads the skeleton's and the mesh's sockets from the model meta");
        JBro::TextStore::Get().Assign(attachment->socket, "Tip", 3);

        JBro::System::Transform3DSystem transforms;
        JBro::System::Animation3DSystem animation;
        JBro::System::BoneAttachment3DSystem attachments;
        animation.SetAssets(&assets);
        attachments.SetAnimation(&animation);
        const auto frame = [&](JBro::Float deltaTime) {
            transforms.Update(canvas, deltaTime);
            animation.Update(canvas, deltaTime);
            attachments.Update(canvas, deltaTime);
        };
        const auto at = [&](JBro::Object::GameObject* object) {
            return canvas.FindComponentRaw<JBro::Component::Transform3D>(object)->worldPosition;
        };
        const auto near3 = [](JBro::Vector3 value, JBro::Float x, JBro::Float y, JBro::Float z) {
            return Near(value.x, x) && Near(value.y, y) && Near(value.z, z);
        };
        frame(0.0f);
        Check(near3(at(sword), 10.0f, 1.5f, 5.0f), "a skeleton socket puts the object at the bone plus the socket offset, under the animator's place");
        Check(near3(at(gem), 10.0f, 1.5f, 6.0f), "and its children follow");
        const JBro::System::BoneAttachment3DSystem::State* state = attachments.FindState(attachment->GetInstanceId());
        const JBro::UInt32 revision = state != nullptr ? state->nameRevision : JBro::UInt32(0);
        frame(0.0f);
        Check(state != nullptr && state->found && state->nameRevision == revision, "an unchanged name is not looked up again");

        // 제 로컬 값은 소켓에서의 덧 오프셋이다.
        canvas.FindComponentRaw<JBro::Component::Transform3D>(sword)->position = {0.0f, 0.0f, 2.0f};
        frame(0.0f);
        Check(near3(at(sword), 10.0f, 1.5f, 7.0f), "the object's own position is an offset from the socket");
        canvas.FindComponentRaw<JBro::Component::Transform3D>(sword)->position = {};

        JBro::TextStore::Get().Assign(attachment->socket, "Grip", 4);
        frame(0.0f);
        Check(near3(at(sword), 11.0f, 0.0f, 5.0f), "a mesh socket of a mesh that follows the animator is found by its name");
        JBro::TextStore::Get().Assign(attachment->socket, "Spine", 5);
        frame(0.0f);
        Check(near3(at(sword), 10.0f, 1.0f, 5.0f), "a bare bone name works with no offset");
        JBro::TextStore::Get().Assign(attachment->socket, "Broken", 6);
        frame(0.0f);
        Check(false == attachments.FindState(attachment->GetInstanceId())->found && near3(at(sword), 10.0f, 0.0f, 0.0f),
            "a socket on a bone the skeleton lacks is not found and the object keeps its plain transform");

        // 스크립트 핸들이 이름을 바꾼다.
        JBro::Handle::BoneAttachment3D attachmentHandle = sword->GetScriptHandle().GetComponent<JBro::Handle::BoneAttachment3D>();
        attachmentHandle.SetSocket("Tip");
        frame(0.0f);
        Check(near3(at(sword), 10.0f, 1.5f, 5.0f), "the script handle sets the socket name");

        // 자세를 따른다: 1 초면 Spine 이 Z 둘레 90 도, Hip 은 y 2 다.
        // 1 초의 끝 자세를 본다 - 한 번 재생이다(반복은 클립 설정, D-462). 클립이 이미 실렸으면 제자리에서 다시 읽힌다.
        {
            JBro::ModelClipSettings once;
            once.loop = false;
            WriteClipSettings(metaPath, clipId, once);
            assets.ReloadInPlace(clipId);
        }
        Check(animation.Play(animator->GetInstanceId(), 0, assets.Load(clipId)), "the clip plays");
        frame(1.0f);
        Check(near3(at(sword), 9.5f, 3.0f, 5.0f), "the attachment follows the animated bone, turning its offset with the bone");
        const JBro::Quaternion turned = canvas.FindComponentRaw<JBro::Component::Transform3D>(sword)->worldRotation;
        Check(Near(turned.z, 0.70710678f) && Near(turned.w, 0.70710678f), "and takes the bone's rotation");

        // **스크립트 서비스**: 이름을 번호로 한 번 풀고 그 번호로 읽는다.
        JBro::Framework3DSystemContext systems;
        systems.Animation3D = &animation;
        JBro::BindFramework3DSystemContext(systems);
        const JBro::Service::Animation3DService service;
        JBro::Handle::Animator3D animatorHandle = character->GetScriptHandle().GetComponent<JBro::Handle::Animator3D>();
        const JBro::Int32 tip = service.FindSocket(animatorHandle, "Tip");
        Check(tip >= 0 && service.FindSocket(animatorHandle, "Tip") == tip, "the service gives a socket number, the same one each time");
        Check(service.FindSocket(animatorHandle, "Nope") == -1, "and -1 for a name that is neither a socket nor a bone");
        JBro::Vector3 position;
        JBro::Quaternion rotation;
        JBro::Vector3 scale;
        Check(service.GetSocketTransform(animatorHandle, tip, position, rotation, scale) && near3(position, 9.5f, 3.0f, 5.0f),
            "and reads the socket's world place");
        Check(false == service.GetSocketTransform(animatorHandle, 99, position, rotation, scale), "an unknown number reads nothing");

        // 소켓을 고쳐 메타를 다시 쓰고 뼈대를 제자리에서 다시 읽으면 다음 프레임이 새 오프셋으로 다시 푼다.
        skeletonEntry->sockets[0].position = {0.0f, 1.0f, 0.0f};
        Check(JBro::SaveAssetMetaFile(platform, metaUtf8.c_str(), meta), "the edited meta saves");
        Check(assets.ReloadInPlace(skeletonId), "the skeleton reloads in place");
        frame(0.0f);
        Check(near3(at(sword), 9.0f, 3.0f, 5.0f), "a reloaded skeleton's socket is looked up again");
        Check(service.GetSocketTransform(animatorHandle, tip, position, rotation, scale) && near3(position, 9.0f, 3.0f, 5.0f),
            "and the script's socket number follows the new offset");
        JBro::BindFramework3DSystemContext({});

        // 애니메이터가 없으면 붙지 않는다.
        sword->SetParent(nullptr);
        frame(0.0f);
        Check(false == attachments.FindState(attachment->GetInstanceId())->found && near3(at(sword), 0.0f, 0.0f, 0.0f),
            "an object with no animator above it keeps its plain transform");
        canvas.DestroyObject(sword);
        canvas.FlushPendingDestroy();
        frame(0.0f);
        Check(attachments.FindState(attachment->GetInstanceId()) == nullptr, "a destroyed attachment's state is cleared");
        attachments.Shutdown(canvas);
        animation.Shutdown(canvas);
        assets.Shutdown();
        platform.Shutdown();
        fs::remove_all(root);
    }
    // 이벤트를 받아 적는 3D 스크립트다(D-462).
    class EventRecorder3D final : public JBro::GameScript3D
    {
    public:
        static constexpr const char* StaticTypeName()
        {
            return "Tests::EventRecorder3D";
        }

        JBro::ComponentTypeId GetTypeId() const override
        {
            return JBro::MakeStableTypeId(StaticTypeName());
        }

        void OnAnimationEvent(const JBro::AnimationEvent3D& event) override
        {
            names += event.name;
            names += "@";
            names += std::to_string(event.layer.Get());
            names += ",";
            lastClip = event.clip;
        }

        std::string names;
        JBro::Int32 lastClip = -2;
    };

    // **클립 설정**(D-462): 메타의 `Clip` 블록 왕복과 거절, 자르기(같은 원본을 자세 셈으로 뽑아 견준다), 다시 가져와도 설정과 나눈 클립이 남는지,
    // 나눈 클립이 원본에서 읽히는지, 반복이 클립의 것인지, 이벤트가 지난 차례로 애니메이터 오브젝트의 스크립트에 가는지(한 바퀴의 끝·감기·끌어 옮김·한 번 재생·
    // 가중치 0 의 레이어·꺼진 스크립트), 옛 캔버스의 `loop` 칸을 건너뛰는지.
    void TestClipSettingsCropLoopAndEvents()
    {
        const fs::path root = fs::temp_directory_path() / L"JBroClipProbe·클립";
        fs::remove_all(root);
        fs::create_directories(root / "Art");
        {
            const std::string gltf = TestModels::SkinnedGltf();
            std::ofstream out(root / "Art" / "walker.gltf", std::ios::binary);
            out.write(gltf.data(), static_cast<std::streamsize>(gltf.size()));
        }
        JBro::JMemoryContext memory;
        JBro::WindowsPlatform platform;
        Check(platform.Initialize(memory), "the platform initializes");
        const std::u8string rootText = root.generic_u8string();
        const JBro::String rootPath(reinterpret_cast<const char*>(rootText.data()), rootText.size());
        JBro::AssetRegistry registry;
        JBro::AssetScanOptions options;
        options.createMissingMeta = true;
        JBro::AssetScanReport report;
        Check(registry.Scan(platform, rootPath.c_str(), options, report), "the folder scans");
        const JBro::AssetRecord* model = registry.FindByPath("Art/walker.gltf");
        JBro::Array<JBro::AssetId> owned;
        registry.CollectOwned(model->id, owned);
        JBro::AssetId clipId;
        JBro::AssetId skeletonId;
        for (const JBro::AssetId& id : owned)
        {
            clipId = registry.Find(id)->type == JBro::AssetType::AnimationClip ? id : clipId;
            skeletonId = registry.Find(id)->type == JBro::AssetType::Skeleton ? id : skeletonId;
        }
        const fs::path metaPath = root / "Art" / "walker.gltf.jmeta";
        // 레지스트리를 다시 훑으면 레코드가 새로 선다 - 포인터가 아니라 아이디로 든다.
        const JBro::AssetId modelId = model->id;

        // ── 메타 왕복과 거절 ──
        JBro::ModelClipSettings cropped;
        cropped.start = 0.25f;
        cropped.end = 0.75f;
        cropped.loop = false;
        cropped.events.Add(JBro::ModelClipEvent{"Step", 0.1f});
        cropped.events.Add(JBro::ModelClipEvent{"Late", 0.9f});
        cropped.events.Add(JBro::ModelClipEvent{"Zero", 0.0f});
        WriteClipSettings(metaPath, clipId, cropped);
        std::string text;
        {
            std::ifstream in(metaPath, std::ios::binary);
            text.assign((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        }
        Check(text.find("Clip:") != std::string::npos && text.find("Step") != std::string::npos, "the clip block is written into the model meta");
        JBro::AssetMetaFile meta;
        JBro::AssetMetaError metaError;
        Check(JBro::ParseAssetMetaFile(text.c_str(), text.size(), meta, metaError), "and read back");
        const JBro::AssetSubEntry* clipEntry = nullptr;
        for (const JBro::AssetSubEntry& entry : meta.subAssets)
        {
            clipEntry = entry.id == clipId ? &entry : clipEntry;
        }
        Check(clipEntry != nullptr && clipEntry->hasClip && Near(clipEntry->clip.start, 0.25f) && Near(clipEntry->clip.end, 0.75f)
                && false == clipEntry->clip.loop && clipEntry->clip.events.Size() == 3 && clipEntry->clip.events[0].name == "Step",
            "every clip field survives the round trip");
        {
            JBro::AssetMetaFile wrong = meta;
            for (JBro::AssetSubEntry& entry : wrong.subAssets)
            {
                if (entry.id == skeletonId)
                {
                    entry.hasClip = true;
                }
            }
            JBro::String ignored;
            Check(false == JBro::FormatAssetMetaFile(wrong, ignored), "a skeleton entry may not carry a clip block - the writer refuses");
            std::string skeletonClip = text;
            const std::size_t at = skeletonClip.find("Key: Skeleton/");
            Check(at != std::string::npos, "the meta lists the skeleton");
            const std::size_t lineEnd = skeletonClip.find('\n', at);
            skeletonClip.insert(lineEnd + 1, "        Clip:\n          loop: false\n");
            JBro::AssetMetaFile reread;
            Check(false == JBro::ParseAssetMetaFile(skeletonClip.c_str(), skeletonClip.size(), reread, metaError), "a meta with a clip block on a skeleton fails to read");
        }

        // ── 자르기: 클립의 0 초는 원본의 0.25 초, 계단 트랙(Hip 이 0.5 초에 y 2)은 클립의 0.25 초에 넘어간다 ──
        JBro::AssetSystem assets;
        Check(assets.Initialize(memory), "the asset system initializes");
        assets.Bind(platform, registry, rootPath.c_str());
        const JBro::AssetHandle clipHandle = assets.Load(clipId);
        const JBro::AnimationClipData* clip = assets.GetAnimationClip(clipHandle);
        Check(clip != nullptr && Near(clip->animation.duration, 0.5f) && Near(clip->sourceDuration, 1.0f) && false == clip->loop,
            "the loaded clip is cut to half a second, remembers its source length and is a one-shot");
        Check(clip != nullptr && clip->events.Size() == 2 && clip->events[0].name == "Zero" && clip->events[1].name == "Step",
            "events past the cut are dropped and the rest are in time order");
        const JBro::ModelData source = DecodeWalker();
        JBro::Array<JBro::Int32> sourceTracks;
        JBro::Array<JBro::Int32> clipTracks;
        JBro::BindClipTracks(source.skeletons[0], source.animations[0], sourceTracks);
        if (clip != nullptr)
        {
            JBro::BindClipTracks(source.skeletons[0], clip->animation, clipTracks);
        }
        JBro::Array<JBro::BonePose> expected;
        JBro::Array<JBro::BonePose> actual;
        expected.Resize(2);
        actual.Resize(2);
        JBro::MakeRestPose(source.skeletons[0], expected);
        JBro::MakeRestPose(source.skeletons[0], actual);
        JBro::SampleClip(source.animations[0], sourceTracks, 0.25f, expected);
        if (clip != nullptr)
        {
            JBro::SampleClip(clip->animation, clipTracks, 0.0f, actual);
        }
        Check(Near(actual[1].rotation.z, expected[1].rotation.z) && Near(actual[1].rotation.w, expected[1].rotation.w),
            "the cut clip at 0 s is the source at 0.25 s");
        JBro::SampleClip(source.animations[0], sourceTracks, 0.6f, expected);
        if (clip != nullptr)
        {
            JBro::SampleClip(clip->animation, clipTracks, 0.35f, actual);
        }
        Check(Near(actual[1].rotation.z, expected[1].rotation.z, 0.002f), "and at 0.35 s it is the source at 0.6 s");
        if (clip != nullptr)
        {
            JBro::SampleClip(clip->animation, clipTracks, 0.24f, actual);
            Check(Near(actual[0].position.y, 0.0f), "the step track still holds before the source's half second");
            JBro::SampleClip(clip->animation, clipTracks, 0.26f, actual);
            Check(Near(actual[0].position.y, 2.0f), "and jumps right after it");
        }

        // ── 다시 가져오기: 가져온 클립의 설정과 나눈 클립이 남는다 ──
        JBro::AssetSubEntry split;
        split.key = "AnimationClip/Wave 2";
        split.id = JBro::Uuid::Generate();
        split.hasClip = true;
        split.clip.source = "Wave";
        split.clip.start = 0.5f;
        meta.subAssets.Add(split);
        {
            const JBro::String written = JBro::FormatAssetMetaFile(meta);
            std::ofstream out(metaPath, std::ios::binary | std::ios::trunc);
            out.write(written.data(), static_cast<std::streamsize>(written.size()));
        }
        JBro::Bool changed = true;
        JBro::String refreshError;
        JBro::AssetMetaFile refreshed = meta;
        Check(JBro::RefreshModelSubAssets(platform, rootPath.c_str(), "Art/walker.gltf", refreshed, changed, refreshError), "the model is read again");
        const JBro::AssetSubEntry* keptSplit = nullptr;
        const JBro::AssetSubEntry* keptClip = nullptr;
        for (const JBro::AssetSubEntry& entry : refreshed.subAssets)
        {
            keptSplit = entry.id == split.id ? &entry : keptSplit;
            keptClip = entry.id == clipId ? &entry : keptClip;
        }
        Check(false == changed, "nothing changes when the file and the meta agree");
        Check(keptSplit != nullptr && keptSplit->key == "AnimationClip/Wave 2" && keptSplit->clip.source == "Wave" && Near(keptSplit->clip.start, 0.5f),
            "a split clip is kept with its id even though the file has no animation by that name");
        Check(keptClip != nullptr && keptClip->hasClip && Near(keptClip->clip.end, 0.75f), "the imported clip keeps its settings");
        // 나눈 클립은 레지스트리가 다시 읽으면 하위 에셋이 되고, 원본에서 읽힌다. 메타를 쓴 뒤의 제자리 다시 읽기가 메타 캐시를 비운다(에디터의 메타 커맨드와 같은 차례).
        assets.ReloadInPlace(clipId);
        Check(registry.Scan(platform, rootPath.c_str(), options, report), "the folder scans again");
        const JBro::AssetRecord* splitRecord = registry.Find(split.id);
        Check(splitRecord != nullptr && splitRecord->type == JBro::AssetType::AnimationClip && splitRecord->name == "Wave 2" && splitRecord->owner == modelId,
            "the split clip is a sub-asset of the model");
        const JBro::AssetHandle splitHandle = assets.Load(split.id);
        const JBro::AnimationClipData* splitClip = assets.GetAnimationClip(splitHandle);
        Check(splitClip != nullptr && Near(splitClip->animation.duration, 0.5f) && splitClip->loop && splitClip->animation.name == "Wave 2",
            "the split clip reads the second half of its source, loops by default and carries its own name");

        // ── 이벤트: 반복 클립의 처음·가운데·끝 ──
        JBro::ModelClipSettings looping;
        looping.events.Add(JBro::ModelClipEvent{"A", 0.0f});
        looping.events.Add(JBro::ModelClipEvent{"B", 0.5f});
        looping.events.Add(JBro::ModelClipEvent{"C", 1.0f});
        WriteClipSettings(metaPath, clipId, looping);
        Check(assets.ReloadInPlace(clipId), "the clip reloads in place");
        clip = assets.GetAnimationClip(clipHandle);
        Check(clip != nullptr && clip->loop && Near(clip->animation.duration, 1.0f) && clip->events.Size() == 3, "the clip is whole again, looping, with three events");

        JBro::Canvas canvas(JBro::CreateDefaultAllocator());
        JBro::Object::GameObject* character = canvas.CreateObject("character");
        canvas.AttachComponent<JBro::Component::Transform3D>(character);
        auto* animator = canvas.AttachComponent<JBro::Component::Animator3D>(character);
        animator->skeleton = assets.Load(skeletonId);
        animator->animationClips.Add(clipHandle);
        animator->startClip = 0;
        EventRecorder3D* recorder = canvas.AttachScript<EventRecorder3D>(character);
        Check(recorder != nullptr, "a recorder script attaches");
        JBro::System::Animation3DSystem system;
        system.SetAssets(&assets);
        system.Initialize(canvas);
        const auto step = [&](JBro::Float seconds) {
            recorder->names.clear();
            system.Update(canvas, seconds);
            return recorder->names;
        };
        Check(step(0.0f).empty(), "time that does not move fires nothing");
        Check(step(0.25f) == "A@0,", "the event at 0 s fires on the first step");
        Check(recorder->lastClip == 0, "and says which clip of the animator it came from");
        Check(step(0.25f) == "B@0,", "the middle event fires when time reaches it");
        Check(step(0.5f) == "C@0,", "the event at the end fires when the step lands on the end");
        Check(step(0.25f) == "A@0,", "the next lap starts with the event at 0 s");
        Check(step(1.5f) == "B@0,C@0,A@0,B@0,", "a step over the end walks to the end and on into the next lap, once around at most");
        const JBro::InstanceId instance = animator->GetInstanceId();
        Check(system.SetLayerTime(instance, 0, 0.9f) && step(0.05f).empty(), "a scrubbed time fires nothing on the way");
        Check(step(0.1f) == "C@0,A@0,", "and the next step wraps from there");
        // 덮어쓰는 레이어는 가중치가 0 이면 이벤트가 없다.
        Check(system.Play(instance, 1, clipHandle) && system.SetLayerWeight(instance, 1, 0.0f), "layer 1 plays at zero weight");
        Check(step(0.3f).find("@1") == std::string::npos, "a layer you cannot see fires nothing");
        Check(system.SetLayerWeight(instance, 1, 1.0f) && step(0.3f).find("B@1") != std::string::npos, "at full weight it fires its own events");
        system.Play(instance, 1, clipHandle);
        system.SetLayerWeight(instance, 1, 0.0f);
        recorder->SetEnabled(false);
        Check(step(0.3f).empty(), "a disabled script is not called");
        recorder->SetEnabled(true);

        // ── 반복은 클립이 정한다: 한 번 재생으로 바꾸면 끝에 서고 이벤트는 한 번이다 ──
        JBro::ModelClipSettings once = looping;
        once.loop = false;
        WriteClipSettings(metaPath, clipId, once);
        Check(assets.ReloadInPlace(clipId), "the clip reloads as a one-shot");
        Check(system.Play(instance, 0, clipHandle), "layer 0 starts over");
        Check(step(1.5f) == "A@0,B@0,C@0,", "a one-shot fires each event once, up to the end");
        Check(step(0.5f).empty() && false == animator->IsPlaying(0) && Near(animator->GetLayerTime(0), 1.0f),
            "past the end it fires nothing more and holds at the end, no longer playing");

        // ── 옛 캔버스의 `loop` 칸 ──
        {
            // 지금의 캔버스 글자를 쓰고 애니메이터 항목에 옛 칸을 끼운다 - 형식은 쓰는 쪽이 정한다.
            JBro::Component::RegisterBuiltinComponentProperties3D();
            JBro::Component::RegisterBuiltinComponentTypes3D();
            JBro::Canvas fresh(JBro::CreateDefaultAllocator());
            JBro::Object::GameObject* hero = fresh.CreateObject("hero");
            fresh.AttachComponent<JBro::Component::Animator3D>(hero)->speed = 2.0f;
            JBro::String written;
            JBro::CanvasFileError canvasError;
            Check(JBro::WriteCanvasText(fresh, written, canvasError), "a canvas with an animator writes");
            std::string legacy(written.data(), written.size());
            const std::size_t typeAt = legacy.find("Type: Component::Animator3D");
            Check(typeAt != std::string::npos, "the animator is in the canvas text");
            const std::size_t lineStart = legacy.rfind('\n', typeAt) + 1;
            const std::size_t lineEnd = legacy.find('\n', typeAt);
            // `- Type:` 의 들여쓰기 + 2 칸이 같은 맵의 키 자리다.
            const std::size_t dash = legacy.find('-', lineStart);
            const std::string indent(dash - lineStart + 2, ' ');
            legacy.insert(lineEnd + 1, indent + "loop: false\n");
            JBro::Canvas old(JBro::CreateDefaultAllocator());
            const JBro::Bool read = JBro::ReadCanvasText(old, legacy.c_str(), legacy.size(), canvasError);
            JBro::Float speed = 0.0f;
            old.ForEach<JBro::Component::Animator3D>([&](JBro::Component::Animator3D& each) { speed = each.speed; });
            Check(read && Near(speed, 2.0f), "an old canvas whose animator still has a loop field opens, and its other fields read");
        }

        system.Shutdown(canvas);
        assets.Shutdown();
        platform.Shutdown();
        fs::remove_all(root);
    }


    // ---- 뼈대 공유와 리타기팅(D-468) ----

    JBro::ModelBone MakeBone(const char* name, JBro::Int32 parent, JBro::Vector3 position, JBro::Quaternion rotation = {})
    {
        JBro::ModelBone bone;
        bone.name = name;
        bone.parent = parent;
        bone.position = position;
        bone.rotation = rotation;
        return bone;
    }

    JBro::Quaternion AxisAngle(JBro::Vector3 axis, JBro::Float degrees)
    {
        return JBro::FromAxisAngle(axis, JBro::Radian(degrees * 3.14159265f / 180.0f));
    }

    std::string MappedTo(const JBro::ModelSkeleton& skeleton, const JBro::Array<JBro::ModelBoneMapping>& map, const char* profile)
    {
        const JBro::Int32 bone = JBro::FindMappedBone(skeleton, map, profile);
        return bone >= 0 ? std::string(skeleton.bones[static_cast<std::size_t>(bone.Get())].name) : std::string();
    }

    // **자동 맞추기**: Mixamo 와 언리얼 마네킹의 흔한 이름을 프로필 뼈로 잇는다. 척추는 엉덩이와 목 사이 사슬을 나누고, 손가락은 뿌리 쪽부터 세 마디이며,
    // 끝 뼈(`HeadTop_End`·`LeftToe_End`·`Index4`)·비틀림·IK·손바닥뼈는 고르지 않는다.
    void TestAutoMapFindsCommonRigNames()
    {
        JBro::ModelSkeleton mixamo;
        const char* names[] = {"mixamorig:Hips", "mixamorig:Spine", "mixamorig:Spine1", "mixamorig:Spine2", "mixamorig:Neck", "mixamorig:Head",
            "mixamorig:HeadTop_End", "mixamorig:LeftShoulder", "mixamorig:LeftArm", "mixamorig:LeftForeArm", "mixamorig:LeftHand",
            "mixamorig:LeftHandThumb1", "mixamorig:LeftHandThumb2", "mixamorig:LeftHandThumb3", "mixamorig:LeftHandThumb4",
            "mixamorig:LeftHandIndex1", "mixamorig:LeftHandIndex2", "mixamorig:LeftHandIndex3", "mixamorig:LeftHandIndex4",
            "mixamorig:RightShoulder", "mixamorig:RightArm", "mixamorig:RightForeArm", "mixamorig:RightHand",
            "mixamorig:LeftUpLeg", "mixamorig:LeftLeg", "mixamorig:LeftFoot", "mixamorig:LeftToeBase", "mixamorig:LeftToe_End",
            "mixamorig:RightUpLeg", "mixamorig:RightLeg", "mixamorig:RightFoot", "mixamorig:RightToeBase"};
        const JBro::Int32 parents[] = {-1, 0, 1, 2, 3, 4, 5, 3, 7, 8, 9, 10, 11, 12, 13, 10, 15, 16, 17, 3, 19, 20, 21, 0, 23, 24, 25, 26, 0, 28, 29, 30};
        for (std::size_t bone = 0; bone < std::size(names); ++bone)
        {
            mixamo.bones.Add(MakeBone(names[bone], parents[bone], {0.0f, 0.1f, 0.0f}));
        }
        JBro::Array<JBro::ModelBoneMapping> map;
        JBro::AutoMapHumanoid(mixamo, map);
        Check(map.Size() == 28, "a Mixamo rig maps 28 profile bones (six down the middle, four per arm, three each for a thumb and an index finger, four per leg)");
        Check(MappedTo(mixamo, map, "Hips") == "mixamorig:Hips" && MappedTo(mixamo, map, "Spine") == "mixamorig:Spine"
                && MappedTo(mixamo, map, "Chest") == "mixamorig:Spine1" && MappedTo(mixamo, map, "UpperChest") == "mixamorig:Spine2"
                && MappedTo(mixamo, map, "Neck") == "mixamorig:Neck" && MappedTo(mixamo, map, "Head") == "mixamorig:Head",
            "the spine chain between the hips and the neck splits into Spine, Chest and UpperChest");
        Check(MappedTo(mixamo, map, "LeftUpperArm") == "mixamorig:LeftArm" && MappedTo(mixamo, map, "LeftLowerArm") == "mixamorig:LeftForeArm"
                && MappedTo(mixamo, map, "RightHand") == "mixamorig:RightHand" && MappedTo(mixamo, map, "LeftUpperLeg") == "mixamorig:LeftUpLeg"
                && MappedTo(mixamo, map, "LeftLowerLeg") == "mixamorig:LeftLeg" && MappedTo(mixamo, map, "RightToes") == "mixamorig:RightToeBase",
            "arm and leg words map with the side taken from Left and Right");
        Check(MappedTo(mixamo, map, "LeftThumbMetacarpal") == "mixamorig:LeftHandThumb1" && MappedTo(mixamo, map, "LeftThumbDistal") == "mixamorig:LeftHandThumb3"
                && MappedTo(mixamo, map, "LeftIndexProximal") == "mixamorig:LeftHandIndex1" && MappedTo(mixamo, map, "LeftIndexDistal") == "mixamorig:LeftHandIndex3",
            "fingers take three joints from the root, and the end bone is left out");
        Check(JBro::FindMappedProfile(map, "mixamorig:LeftForeArm") == "LeftLowerArm" && JBro::FindMappedProfile(map, "mixamorig:HeadTop_End").empty(),
            "a bone looks up its profile name, and an end bone has none");

        JBro::ModelSkeleton mannequin;
        const char* ueNames[] = {"root", "pelvis", "spine_01", "spine_02", "spine_03", "spine_04", "spine_05", "neck_01", "neck_02", "head",
            "clavicle_l", "upperarm_l", "upperarm_twist_01_l", "lowerarm_l", "hand_l", "index_metacarpal_l", "index_01_l", "index_02_l", "index_03_l",
            "thigh_l", "calf_l", "calf_twist_01_l", "foot_l", "ball_l", "ik_foot_root", "ik_foot_l"};
        const JBro::Int32 ueParents[] = {-1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 6, 10, 11, 11, 13, 14, 15, 16, 17, 1, 19, 20, 20, 22, 0, 24};
        for (std::size_t bone = 0; bone < std::size(ueNames); ++bone)
        {
            mannequin.bones.Add(MakeBone(ueNames[bone], ueParents[bone], {0.0f, 0.1f, 0.0f}));
        }
        JBro::AutoMapHumanoid(mannequin, map);
        Check(MappedTo(mannequin, map, "Root") == "root" && MappedTo(mannequin, map, "Hips") == "pelvis" && MappedTo(mannequin, map, "Spine") == "spine_01"
                && MappedTo(mannequin, map, "Chest") == "spine_03" && MappedTo(mannequin, map, "UpperChest") == "spine_05"
                && MappedTo(mannequin, map, "Neck") == "neck_01" && MappedTo(mannequin, map, "Head") == "head",
            "the mannequin's five spine bones spread over Spine, Chest and UpperChest, and the root above the pelvis is Root");
        Check(MappedTo(mannequin, map, "LeftShoulder") == "clavicle_l" && MappedTo(mannequin, map, "LeftUpperArm") == "upperarm_l"
                && MappedTo(mannequin, map, "LeftLowerArm") == "lowerarm_l" && MappedTo(mannequin, map, "LeftIndexProximal") == "index_01_l"
                && MappedTo(mannequin, map, "LeftLowerLeg") == "calf_l" && MappedTo(mannequin, map, "LeftToes") == "ball_l",
            "suffix sides map, and twist, metacarpal and IK bones are skipped");
        Check(JBro::FindMappedProfile(map, "ik_foot_l").empty() && JBro::FindMappedProfile(map, "upperarm_twist_01_l").empty(),
            "helper bones stay out of the map");
        Check(JBro::FindHumanoidBone("LeftLittleDistal") == 28 && JBro::HumanoidBoneName(55) == "RightToes" && JBro::FindHumanoidBone("Tail") == -1,
            "the profile has Godot's 56 bones in order");
    }

    // 쉬는 자세로 뼈의 모델 자리를 짓는다.
    void PoseModel(const JBro::ModelSkeleton& skeleton, const JBro::Array<JBro::BonePose>& pose, JBro::Array<JBro::Vector3>& positions)
    {
        JBro::Array<JBro::Matrix4x4> model;
        model.Resize(skeleton.bones.Size());
        JBro::ComputeBoneMatrices(skeleton, pose, model);
        positions.Resize(skeleton.bones.Size());
        for (std::size_t bone = 0; bone < skeleton.bones.Size(); ++bone)
        {
            positions[bone] = Apply(model[bone], {0.0f, 0.0f, 0.0f});
        }
    }

    JBro::Vector3 Direction(const JBro::Array<JBro::Vector3>& positions, std::size_t from, std::size_t to)
    {
        return JBro::Normalize(JBro::Subtract(positions[to], positions[from]));
    }

    // **리타기팅의 셈**: 원본은 T 자세(팔이 +X), 대상은 두 배 큰 A 자세(팔이 45 도 아래)에 팔 뼈의 축이 X 둘레로 90 도 돌아 있다(뼈 롤이 다르다).
    // 클립은 1 초에 원본 위팔을 Z 둘레로 90 도 올리고 엉덩이를 x 1 옮긴다. 쉬면 대상 팔도 수평이고(쉬는 자세 맞추기), 1 초에 대상 팔이 곧게 위를 가리키며,
    // 엉덩이는 키의 비(2 배)만큼 x 2 옮긴다. 같은 뼈대로 옮기면 그냥 뽑은 것과 같다.
    void TestRetargetAlignsRestPosesAndCarriesMotion()
    {
        JBro::ModelSkeleton source;
        source.bones.Add(MakeBone("Hips", -1, {0.0f, 1.0f, 0.0f}));
        source.bones.Add(MakeBone("Spine", 0, {0.0f, 0.2f, 0.0f}));
        source.bones.Add(MakeBone("LeftUpperArm", 1, {0.2f, 0.3f, 0.0f}));
        source.bones.Add(MakeBone("LeftLowerArm", 2, {0.3f, 0.0f, 0.0f}));
        source.bones.Add(MakeBone("LeftHand", 3, {0.25f, 0.0f, 0.0f}));
        JBro::Array<JBro::ModelBoneMapping> sourceMap;
        for (const char* name : {"Hips", "Spine", "LeftUpperArm", "LeftLowerArm", "LeftHand"})
        {
            sourceMap.Add(JBro::ModelBoneMapping{JBro::String(name), JBro::String(name)});
        }
        JBro::ModelSkeleton target;
        target.bones.Add(MakeBone("pelvis", -1, {0.0f, 2.0f, 0.0f}));
        target.bones.Add(MakeBone("spine_01", 0, {0.0f, 0.4f, 0.0f}));
        target.bones.Add(MakeBone("upperarm_l", 1, {0.4f, 0.6f, 0.0f},
            JBro::Multiply(AxisAngle({0.0f, 0.0f, 1.0f}, -45.0f), AxisAngle({1.0f, 0.0f, 0.0f}, 90.0f))));
        target.bones.Add(MakeBone("lowerarm_l", 2, {0.6f, 0.0f, 0.0f}));
        target.bones.Add(MakeBone("hand_l", 3, {0.5f, 0.0f, 0.0f}));
        JBro::Array<JBro::ModelBoneMapping> targetMap;
        const char* targetNames[] = {"pelvis", "spine_01", "upperarm_l", "lowerarm_l", "hand_l"};
        const char* profiles[] = {"Hips", "Spine", "LeftUpperArm", "LeftLowerArm", "LeftHand"};
        for (std::size_t at = 0; at < 5; ++at)
        {
            targetMap.Add(JBro::ModelBoneMapping{JBro::String(profiles[at]), JBro::String(targetNames[at])});
        }

        JBro::ModelAnimation clip;
        clip.duration = 1.0f;
        JBro::ModelAnimationTrack raise;
        raise.bone = "LeftUpperArm";
        raise.path = JBro::ModelTrackPath::Rotation;
        raise.times.Add(0.0f);
        raise.times.Add(1.0f);
        const JBro::Quaternion up = AxisAngle({0.0f, 0.0f, 1.0f}, 90.0f);
        for (JBro::Float value : {0.0f, 0.0f, 0.0f, 1.0f})
        {
            raise.values.Add(value);
        }
        for (JBro::Float value : {up.x, up.y, up.z, up.w})
        {
            raise.values.Add(value);
        }
        clip.tracks.Add(raise);
        JBro::ModelAnimationTrack move;
        move.bone = "Hips";
        move.path = JBro::ModelTrackPath::Position;
        move.times.Add(0.0f);
        move.times.Add(1.0f);
        for (JBro::Float value : {0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f})
        {
            move.values.Add(value);
        }
        clip.tracks.Add(move);

        JBro::RetargetBinding binding;
        Check(JBro::BindRetarget(source, sourceMap, target, targetMap, clip, binding) && binding.active, "two mapped skeletons bind for retargeting");
        Check(Near(binding.heightRatio, 2.0f), "the target's hips stand twice as high");
        JBro::Array<JBro::BonePose> pose;
        pose.Resize(target.bones.Size());
        JBro::Array<JBro::Vector3> positions;

        JBro::MakeRestPose(target, pose);
        PoseModel(target, pose, positions);
        Check(NearPoint(Direction(positions, 2, 3), JBro::Normalize(JBro::Vector3{1.0f, -1.0f, 0.0f})), "the target's own rest pose holds its arm 45 degrees down");
        JBro::SampleRetargeted(clip, binding, 0.0f, pose);
        PoseModel(target, pose, positions);
        Check(NearPoint(Direction(positions, 2, 3), {1.0f, 0.0f, 0.0f}) && NearPoint(Direction(positions, 3, 4), {1.0f, 0.0f, 0.0f}),
            "at the source's rest the target arm is level like the source's T pose - the A pose difference is aligned away");
        Check(NearPoint(positions[0], {0.0f, 2.0f, 0.0f}), "and the hips stay where they rest");

        JBro::MakeRestPose(target, pose);
        JBro::SampleRetargeted(clip, binding, 1.0f, pose);
        PoseModel(target, pose, positions);
        Check(NearPoint(Direction(positions, 2, 3), {0.0f, 1.0f, 0.0f}) && NearPoint(Direction(positions, 3, 4), {0.0f, 1.0f, 0.0f}),
            "raised 90 degrees, the target arm points straight up although its bone axis is rolled differently");
        Check(NearPoint(positions[0], {2.0f, 2.0f, 0.0f}), "the hips move twice as far, scaled by the height ratio");
        Check(Near(JBro::Length(JBro::Subtract(positions[3], positions[2])), 0.6f), "the target keeps its own bone lengths");

        // 같은 뼈대로 옮기면 그냥 뽑은 것과 같다.
        JBro::RetargetBinding same;
        Check(JBro::BindRetarget(source, sourceMap, source, sourceMap, clip, same), "a skeleton binds to itself");
        JBro::Array<JBro::BonePose> direct;
        direct.Resize(source.bones.Size());
        JBro::Array<JBro::BonePose> moved;
        moved.Resize(source.bones.Size());
        JBro::MakeRestPose(source, direct);
        JBro::MakeRestPose(source, moved);
        JBro::Array<JBro::Int32> tracks;
        JBro::BindClipTracks(source, clip, tracks);
        JBro::SampleClip(clip, tracks, 0.4f, direct);
        JBro::SampleRetargeted(clip, same, 0.4f, moved);
        JBro::Array<JBro::Vector3> directPositions;
        JBro::Array<JBro::Vector3> movedPositions;
        PoseModel(source, direct, directPositions);
        PoseModel(source, moved, movedPositions);
        for (std::size_t bone = 0; bone < source.bones.Size(); ++bone)
        {
            Check(NearPoint(directPositions[bone], movedPositions[bone]), "retargeting onto the same skeleton matches plain sampling");
        }
        JBro::RetargetBinding unmapped;
        Check(false == JBro::BindRetarget(source, {}, target, targetMap, clip, unmapped) && false == unmapped.active,
            "without a map on both sides there is no retargeting");
    }

    // 모델 메타의 뼈대 항목에 휴머노이드 대응표를 적는다(D-468).
    void WriteBoneMap(const fs::path& metaPath, const JBro::AssetId& skeleton, const JBro::Array<JBro::ModelBoneMapping>& map)
    {
        std::string text;
        {
            std::ifstream in(metaPath, std::ios::binary);
            text.assign((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        }
        JBro::AssetMetaFile meta;
        JBro::AssetMetaError error;
        Check(JBro::ParseAssetMetaFile(text.c_str(), text.size(), meta, error), "the model meta reads");
        JBro::Bool found = false;
        for (JBro::AssetSubEntry& entry : meta.subAssets)
        {
            if (entry.id == skeleton)
            {
                entry.boneMap = map;
                found = true;
            }
        }
        Check(found, "the skeleton has an entry in the model meta");
        const JBro::String written = JBro::FormatAssetMetaFile(meta);
        Check(written.find("BoneMap:") != JBro::String::npos, "the bone map is written under the skeleton");
        std::ofstream out(metaPath, std::ios::binary | std::ios::trunc);
        out.write(written.data(), static_cast<std::streamsize>(written.size()));
    }

    // **다른 모델의 메시와 클립**(D-468): `other.gltf` 는 시험 모델에서 `Spine` 만 `Back` 으로 바꾼 것이다. 애니메이터는 `walker` 의 뼈대로 선다.
    // (1) 대응표가 없으면: 다른 뼈대의 메시는 이름이 같은 Hip 만 잇고 Back 은 Hip 을 따르며, 다른 모델의 클립은 Back 트랙이 닿을 뼈가 없어 Spine 이 쉰다.
    // (2) 두 뼈대에 대응표(Back = Spine)를 적고 다시 읽으면: 메시의 Back 이 Spine 을 따르고, 클립은 리타기팅으로 Spine 을 1 초에 90 도 돌리며 Hip 을 y 2 로 옮긴다.
    void TestAnotherModelsMeshAndClipFollowTheAnimator()
    {
        const fs::path root = fs::temp_directory_path() / L"JBroRetargetProbe·리타";
        fs::remove_all(root);
        fs::create_directories(root / "Art");
        const std::string gltf = TestModels::SkinnedGltf();
        {
            std::ofstream out(root / "Art" / "walker.gltf", std::ios::binary);
            out.write(gltf.data(), static_cast<std::streamsize>(gltf.size()));
        }
        {
            std::string other = gltf;
            const std::string from = "{\"name\":\"Spine\"";
            const std::size_t at = other.find(from);
            Check(at != std::string::npos, "the test model names its Spine node");
            other.replace(at, from.size(), "{\"name\":\"Back\"");
            std::ofstream out(root / "Art" / "other.gltf", std::ios::binary);
            out.write(other.data(), static_cast<std::streamsize>(other.size()));
        }
        JBro::JMemoryContext memory;
        JBro::WindowsPlatform platform;
        Check(platform.Initialize(memory), "the platform initializes");
        const std::u8string rootText = root.generic_u8string();
        const JBro::String rootPath(reinterpret_cast<const char*>(rootText.data()), rootText.size());
        JBro::AssetRegistry registry;
        JBro::AssetScanOptions options;
        options.createMissingMeta = true;
        JBro::AssetScanReport report;
        Check(registry.Scan(platform, rootPath.c_str(), options, report), "the folder scans");
        struct Ids
        {
            JBro::AssetId mesh;
            JBro::AssetId skeleton;
            JBro::AssetId clip;
        };
        const auto idsOf = [&registry](const char* path)
        {
            Ids ids;
            JBro::Array<JBro::AssetId> owned;
            registry.CollectOwned(registry.FindByPath(path)->id, owned);
            for (const JBro::AssetId& id : owned)
            {
                const JBro::AssetType type = registry.Find(id)->type;
                ids.mesh = type == JBro::AssetType::Mesh ? id : ids.mesh;
                ids.skeleton = type == JBro::AssetType::Skeleton ? id : ids.skeleton;
                ids.clip = type == JBro::AssetType::AnimationClip ? id : ids.clip;
            }
            return ids;
        };
        const Ids walker = idsOf("Art/walker.gltf");
        const Ids other = idsOf("Art/other.gltf");
        JBro::ModelClipSettings once;
        once.loop = false;
        WriteClipSettings(root / "Art" / "other.gltf.jmeta", other.clip, once);

        JBro::AssetSystem assets;
        Check(assets.Initialize(memory), "the asset system initializes");
        assets.Bind(platform, registry, rootPath.c_str());
        JBro::Canvas canvas(JBro::CreateDefaultAllocator());
        JBro::Object::GameObject* character = canvas.CreateObject("character");
        JBro::Object::GameObject* body = canvas.CreateObject("body");
        canvas.AttachComponent<JBro::Component::Transform3D>(character);
        canvas.AttachComponent<JBro::Component::Transform3D>(body);
        body->SetParent(character);
        auto* animator = canvas.AttachComponent<JBro::Component::Animator3D>(character);
        auto* renderer = canvas.AttachComponent<JBro::Component::MeshRenderer3D>(body);
        animator->skeleton = assets.Load(walker.skeleton);
        renderer->mesh = assets.Load(other.mesh);
        const JBro::AssetHandle otherClip = assets.Load(other.clip);
        const JBro::AnimationClipData* clipData = assets.GetAnimationClip(otherClip);
        Check(clipData != nullptr && clipData->skeleton == other.skeleton && clipData->skeletonAsset.generation != 0,
            "a clip holds the skeleton of its own model");
        const JBro::MeshData* mesh = assets.GetMesh(renderer->mesh);
        Check(mesh != nullptr && mesh->skeleton == other.skeleton, "the mesh is bound to the other model's skeleton");

        JBro::System::Animation3DSystem system;
        system.SetAssets(&assets);
        system.Initialize(canvas);
        system.Update(canvas, 0.0f);
        const JBro::InstanceId instance = animator->GetInstanceId();
        const JBro::System::Animation3DSystem::State* state = system.FindState(instance);
        Check(state != nullptr && state->boneCount == 2, "the animator stands on the walker's skeleton");
        Check(system.Play(instance, 0, otherClip), "the other model's clip plays");
        system.Update(canvas, 1.0f);
        Check(false == state->layers[0].retarget.active && Near(state->pose[1].rotation.z, 0.0f) && Near(state->pose[0].position.y, 2.0f),
            "without bone maps the clip binds by name: Hip moves but the Back track finds no bone, so Spine rests");
        const JBro::Array<JBro::Matrix4x4>* palette = system.FindSkinMatrices(instance, mesh->skeletonAsset);
        const JBro::SkeletonData* otherSkeleton = assets.GetSkeleton(mesh->skeletonAsset);
        Check(palette != nullptr && palette != system.FindSkinMatrices(instance) && palette->Size() == 2 && otherSkeleton != nullptr,
            "a mesh on another skeleton gets its own matrices");
        const auto nearMatrix = [](const JBro::Matrix4x4& a, const JBro::Matrix4x4& b)
        {
            for (std::size_t at = 0; at < 16; ++at)
            {
                if (false == Near(a.values[at], b.values[at]))
                {
                    return false;
                }
            }
            return true;
        };
        const JBro::Int32 otherHip = JBro::FindBone(otherSkeleton->skeleton, "Hip");
        const JBro::Int32 otherBack = JBro::FindBone(otherSkeleton->skeleton, "Back");
        Check(otherHip >= 0 && otherBack >= 0, "the other skeleton has Hip and Back");
        const JBro::Matrix4x4 hipFollows = JBro::MultiplyMatrix4x4(state->model[0],
            otherSkeleton->skeleton.bones[static_cast<std::size_t>(otherHip.Get())].inverseBind);
        Check(nearMatrix((*palette)[static_cast<std::size_t>(otherHip.Get())], hipFollows), "Hip follows the animator's Hip by name");
        Check(nearMatrix((*palette)[static_cast<std::size_t>(otherBack.Get())], hipFollows),
            "Back, which the animator does not have, rides rigidly on its nearest linked ancestor Hip");

        JBro::Array<JBro::ModelBoneMapping> walkerMap;
        walkerMap.Add(JBro::ModelBoneMapping{JBro::String("Hips"), JBro::String("Hip")});
        walkerMap.Add(JBro::ModelBoneMapping{JBro::String("Spine"), JBro::String("Spine")});
        JBro::Array<JBro::ModelBoneMapping> otherMap;
        otherMap.Add(JBro::ModelBoneMapping{JBro::String("Hips"), JBro::String("Hip")});
        otherMap.Add(JBro::ModelBoneMapping{JBro::String("Spine"), JBro::String("Back")});
        WriteBoneMap(root / "Art" / "walker.gltf.jmeta", walker.skeleton, walkerMap);
        WriteBoneMap(root / "Art" / "other.gltf.jmeta", other.skeleton, otherMap);
        Check(assets.ReloadAllInPlace() > 0, "the loaded assets reload in place");
        Check(assets.GetSkeleton(mesh->skeletonAsset)->boneMap.Size() == 2, "the reloaded skeleton carries its bone map");
        Check(system.Play(instance, 0, otherClip), "the clip plays again from the start");
        system.Update(canvas, 1.0f);
        state = system.FindState(instance);
        Check(state->layers[0].retarget.active, "with bone maps on both skeletons the other model's clip is retargeted");
        Check(Near(state->pose[1].rotation.z, 0.70711f) && Near(state->pose[0].position.y, 2.0f),
            "through the map, Back's track turns the animator's Spine 90 degrees and Hip rises to y 2");
        palette = system.FindSkinMatrices(instance, assets.GetMesh(renderer->mesh)->skeletonAsset);
        otherSkeleton = assets.GetSkeleton(assets.GetMesh(renderer->mesh)->skeletonAsset);
        Check(palette != nullptr && nearMatrix((*palette)[static_cast<std::size_t>(otherBack.Get())],
                  JBro::MultiplyMatrix4x4(state->model[1], otherSkeleton->skeleton.bones[static_cast<std::size_t>(otherBack.Get())].inverseBind)),
            "and the mesh's Back now follows the animator's Spine through the map");

        system.Shutdown(canvas);
        assets.Shutdown();
        platform.Shutdown();
        fs::remove_all(root);
    }

}

JBro::Int32 RunAnimation3DTests()
{
    JBRO_CASE(TestThePoseSamplesTheClipAndSkins());
    JBRO_CASE(TestMasksBlendAndAddLayers());
    JBRO_CASE(TestTheSystemAnimatesAnAnimator());
    JBRO_CASE(TestUpperLayerSettingsAndNamedMasks());
    JBRO_CASE(TestABoneAttachmentFollowsItsSocket());
    JBRO_CASE(TestClipSettingsCropLoopAndEvents());
    JBRO_CASE(TestAutoMapFindsCommonRigNames());
    JBRO_CASE(TestRetargetAlignsRestPosesAndCarriesMotion());
    JBRO_CASE(TestAnotherModelsMeshAndClipFollowTheAnimator());
    std::cout << "Animation 3D tests passed.\n";
    return 0;
}
