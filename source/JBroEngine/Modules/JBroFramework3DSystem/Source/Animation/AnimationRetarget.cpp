#include <JBro/Framework3DSystem/Animation/AnimationRetarget.h>

#include <JBro/Framework3DSystem/Animation/HumanoidProfile.h>
#include <JBro/Framework3DSystem/Math3DMatrix.h>

namespace JBro
{
    namespace
    {
        // 쉬는 자세의 모델 공간 자리를 짓는다(부모가 늘 앞에 있다).
        void ComputeRestModel(const ModelSkeleton& skeleton, const Vector3& rootPosition, const Quaternion& rootRotation, const Vector3& rootScale,
            Array<Vector3>& positions, Array<Quaternion>& rotations)
        {
            const std::size_t count = skeleton.bones.Size();
            positions.Resize(count);
            rotations.Resize(count);
            Array<Vector3> scales;
            scales.Resize(count);
            for (std::size_t bone = 0; bone < count; ++bone)
            {
                const ModelBone& each = skeleton.bones[bone];
                const Bool hasParent = each.parent >= 0 && static_cast<std::size_t>(each.parent.Get()) < bone;
                const std::size_t parent = hasParent ? static_cast<std::size_t>(each.parent.Get()) : 0;
                ComposeTransform3D(hasParent ? positions[parent] : rootPosition, hasParent ? rotations[parent] : rootRotation,
                    hasParent ? scales[parent] : rootScale, each.position, each.rotation, each.scale, positions[bone], rotations[bone], scales[bone]);
            }
        }

        Float SafeDivide(Float value, Float by)
        {
            return by > 0.000001f || by < -0.000001f ? Float(value / by) : value;
        }

        // `from` 방향을 `to` 방향으로 돌리는 가장 작은 회전이다. 둘 중 하나가 0 이면 돌리지 않는다.
        Quaternion RotationBetween(const Vector3& from, const Vector3& to)
        {
            if (false == (Length(from) > 0.000001f) || false == (Length(to) > 0.000001f))
            {
                return Quaternion{};
            }
            const Vector3 a = Normalize(from);
            const Vector3 b = Normalize(to);
            const Float dot = Dot(a, b);
            if (dot > 0.999999f)
            {
                return Quaternion{};
            }
            if (dot < -0.999999f)
            {
                // 반대 방향이면 `a` 에 수직인 아무 축으로 반 바퀴다.
                Vector3 axis = Cross(Vector3{1.0f, 0.0f, 0.0f}, a);
                if (false == (Length(axis) > 0.000001f))
                {
                    axis = Cross(Vector3{0.0f, 1.0f, 0.0f}, a);
                }
                axis = Normalize(axis);
                return Quaternion{axis.x, axis.y, axis.z, 0.0f};
            }
            const Vector3 axis = Cross(a, b);
            return Normalize(Quaternion{axis.x, axis.y, axis.z, 1.0f + dot});
        }

        Bool IsAncestorBone(const ModelSkeleton& skeleton, Int32 ancestor, Int32 bone)
        {
            UInt32 guard = 0;
            for (Int32 at = bone; at >= 0 && static_cast<std::size_t>(at.Get()) < skeleton.bones.Size() && guard < 1024; ++guard)
            {
                if (at == ancestor)
                {
                    return true;
                }
                at = skeleton.bones[static_cast<std::size_t>(at.Get())].parent;
            }
            return false;
        }

        // 쉬는 자세를 맞출 때 그 프로필 뼈의 방향을 잡는 다음 뼈다(앞의 것부터, 두 뼈대에 다 이어진 첫 것). 끝 뼈(머리·발가락·손가락 끝·눈·턱·뿌리)는 없다.
        struct DirectionRule
        {
            std::string_view bone;
            std::string_view next[3];
        };
        constexpr DirectionRule DirectionRules[] =
        {
            {"Hips", {"Spine", "Chest", "UpperChest"}},
            {"Spine", {"Chest", "UpperChest", "Neck"}},
            {"Chest", {"UpperChest", "Neck", "Head"}},
            {"UpperChest", {"Neck", "Head", {}}},
            {"Neck", {"Head", {}, {}}},
            {"LeftShoulder", {"LeftUpperArm", {}, {}}}, {"LeftUpperArm", {"LeftLowerArm", {}, {}}}, {"LeftLowerArm", {"LeftHand", {}, {}}},
            {"LeftHand", {"LeftMiddleProximal", "LeftIndexProximal", "LeftRingProximal"}},
            {"RightShoulder", {"RightUpperArm", {}, {}}}, {"RightUpperArm", {"RightLowerArm", {}, {}}}, {"RightLowerArm", {"RightHand", {}, {}}},
            {"RightHand", {"RightMiddleProximal", "RightIndexProximal", "RightRingProximal"}},
            {"LeftUpperLeg", {"LeftLowerLeg", {}, {}}}, {"LeftLowerLeg", {"LeftFoot", {}, {}}}, {"LeftFoot", {"LeftToes", {}, {}}},
            {"RightUpperLeg", {"RightLowerLeg", {}, {}}}, {"RightLowerLeg", {"RightFoot", {}, {}}}, {"RightFoot", {"RightToes", {}, {}}},
            {"LeftThumbMetacarpal", {"LeftThumbProximal", {}, {}}}, {"LeftThumbProximal", {"LeftThumbDistal", {}, {}}},
            {"LeftIndexProximal", {"LeftIndexIntermediate", {}, {}}}, {"LeftIndexIntermediate", {"LeftIndexDistal", {}, {}}},
            {"LeftMiddleProximal", {"LeftMiddleIntermediate", {}, {}}}, {"LeftMiddleIntermediate", {"LeftMiddleDistal", {}, {}}},
            {"LeftRingProximal", {"LeftRingIntermediate", {}, {}}}, {"LeftRingIntermediate", {"LeftRingDistal", {}, {}}},
            {"LeftLittleProximal", {"LeftLittleIntermediate", {}, {}}}, {"LeftLittleIntermediate", {"LeftLittleDistal", {}, {}}},
            {"RightThumbMetacarpal", {"RightThumbProximal", {}, {}}}, {"RightThumbProximal", {"RightThumbDistal", {}, {}}},
            {"RightIndexProximal", {"RightIndexIntermediate", {}, {}}}, {"RightIndexIntermediate", {"RightIndexDistal", {}, {}}},
            {"RightMiddleProximal", {"RightMiddleIntermediate", {}, {}}}, {"RightMiddleIntermediate", {"RightMiddleDistal", {}, {}}},
            {"RightRingProximal", {"RightRingIntermediate", {}, {}}}, {"RightRingIntermediate", {"RightRingDistal", {}, {}}},
            {"RightLittleProximal", {"RightLittleIntermediate", {}, {}}}, {"RightLittleIntermediate", {"RightLittleDistal", {}, {}}},
        };
    }

    Bool BindRetarget(const ModelSkeleton& source, const Array<ModelBoneMapping>& sourceMap, const ModelSkeleton& target,
        const Array<ModelBoneMapping>& targetMap, const ModelAnimation& clip, RetargetBinding& binding)
    {
        binding.active = false;
        const std::size_t sourceCount = source.bones.Size();
        const std::size_t targetCount = target.bones.Size();
        if (sourceMap.IsEmpty() || targetMap.IsEmpty() || sourceCount == 0 || targetCount == 0)
        {
            return false;
        }
        binding.sourceOfTarget.Resize(targetCount);
        binding.translateTarget.Resize(targetCount);
        for (std::size_t bone = 0; bone < targetCount; ++bone)
        {
            binding.sourceOfTarget[bone] = -1;
            binding.translateTarget[bone] = false;
        }
        UInt32 linked = 0;
        for (UInt32 profile = 0; profile < HumanoidBoneCount; ++profile)
        {
            const std::string_view name = HumanoidBoneName(profile);
            const Int32 from = FindMappedBone(source, sourceMap, name);
            const Int32 to = FindMappedBone(target, targetMap, name);
            if (from < 0 || to < 0)
            {
                continue;
            }
            binding.sourceOfTarget[static_cast<std::size_t>(to.Get())] = from;
            binding.translateTarget[static_cast<std::size_t>(to.Get())] = name == "Root" || name == "Hips";
            ++linked;
        }
        if (linked == 0)
        {
            return false;
        }

        DecomposeTransformMatrix3D(source.rootParent, binding.sourceRootPosition, binding.sourceRootRotation, binding.sourceRootScale);
        DecomposeTransformMatrix3D(target.rootParent, binding.targetRootPosition, binding.targetRootRotation, binding.targetRootScale);
        binding.sourceParents.Resize(sourceCount);
        binding.sourceRest.Resize(sourceCount);
        for (std::size_t bone = 0; bone < sourceCount; ++bone)
        {
            binding.sourceParents[bone] = source.bones[bone].parent;
        }
        MakeRestPose(source, binding.sourceRest);
        binding.targetParents.Resize(targetCount);
        for (std::size_t bone = 0; bone < targetCount; ++bone)
        {
            binding.targetParents[bone] = target.bones[bone].parent;
        }
        ComputeRestModel(source, binding.sourceRootPosition, binding.sourceRootRotation, binding.sourceRootScale,
            binding.sourceRestPosition, binding.sourceRestRotation);
        ComputeRestModel(target, binding.targetRootPosition, binding.targetRootRotation, binding.targetRootScale,
            binding.targetRestPosition, binding.targetRestRotation);
        BindClipTracks(source, clip, binding.sourceTracks);

        // **쉬는 자세를 맞춘다.** 뼈마다 방향을 잡을 다음 뼈(대상·원본 번호)를 찾아 두고, 부모부터 내려가며 부모의 맞춘 회전 위에 제 쉬는 로컬 회전을 얹은 뒤
        // 다음 뼈로 향하는 방향을 원본의 방향으로 돌린다. 방향은 쉬는 자세의 모델 자리에서 잰다(크기는 고르다고 본다).
        Array<Int32> directionTarget;
        Array<Int32> directionSource;
        directionTarget.Resize(targetCount);
        directionSource.Resize(targetCount);
        for (std::size_t bone = 0; bone < targetCount; ++bone)
        {
            directionTarget[bone] = -1;
            directionSource[bone] = -1;
        }
        for (const DirectionRule& rule : DirectionRules)
        {
            const Int32 to = FindMappedBone(target, targetMap, rule.bone);
            const Int32 from = FindMappedBone(source, sourceMap, rule.bone);
            if (to < 0 || from < 0)
            {
                continue;
            }
            for (const std::string_view& next : rule.next)
            {
                const Int32 nextTarget = next.empty() ? Int32(-1) : FindMappedBone(target, targetMap, next);
                const Int32 nextSource = next.empty() ? Int32(-1) : FindMappedBone(source, sourceMap, next);
                if (nextTarget >= 0 && nextSource >= 0 && nextTarget != to && nextSource != from && IsAncestorBone(target, to, nextTarget)
                    && IsAncestorBone(source, from, nextSource))
                {
                    directionTarget[static_cast<std::size_t>(to.Get())] = nextTarget;
                    directionSource[static_cast<std::size_t>(to.Get())] = nextSource;
                    break;
                }
            }
        }
        Array<Quaternion> aligned;
        aligned.Resize(targetCount);
        for (std::size_t bone = 0; bone < targetCount; ++bone)
        {
            const Int32 parent = target.bones[bone].parent;
            const Bool hasParent = parent >= 0 && static_cast<std::size_t>(parent.Get()) < bone;
            const Quaternion above = hasParent ? aligned[static_cast<std::size_t>(parent.Get())] : binding.targetRootRotation;
            Quaternion world = Normalize(Multiply(above, target.bones[bone].rotation));
            const Int32 next = directionTarget[bone];
            const Int32 from = binding.sourceOfTarget[bone];
            if (next >= 0 && from >= 0)
            {
                // 다음 뼈의 자리를 이 뼈의 쉬는 틀로 옮겨 두고 맞춘 회전으로 다시 돌린다 - 사이의 뼈는 아직 쉬는 자세다.
                const std::size_t at = static_cast<std::size_t>(next.Get());
                const Vector3 offset = Rotate(Conjugate(binding.targetRestRotation[bone]), Subtract(binding.targetRestPosition[at], binding.targetRestPosition[bone]));
                const Vector3 now = Rotate(world, offset);
                const std::size_t source = static_cast<std::size_t>(from.Get());
                const std::size_t sourceNext = static_cast<std::size_t>(directionSource[bone].Get());
                const Vector3 wanted = Subtract(binding.sourceRestPosition[sourceNext], binding.sourceRestPosition[source]);
                world = Normalize(Multiply(RotationBetween(now, wanted), world));
            }
            aligned[bone] = world;
        }
        for (std::size_t bone = 0; bone < targetCount; ++bone)
        {
            binding.targetRestRotation[bone] = aligned[bone];
        }

        // 엉덩이 높이의 비다. 엉덩이가 어느 쪽에도 없거나 높이가 0 이면 1 이다.
        binding.heightRatio = 1.0f;
        const Int32 sourceHips = FindMappedBone(source, sourceMap, "Hips");
        const Int32 targetHips = FindMappedBone(target, targetMap, "Hips");
        if (sourceHips >= 0 && targetHips >= 0)
        {
            const Float from = binding.sourceRestPosition[static_cast<std::size_t>(sourceHips.Get())].y;
            const Float to = binding.targetRestPosition[static_cast<std::size_t>(targetHips.Get())].y;
            binding.heightRatio = from > 0.0001f && to > 0.0001f ? Float(to / from) : Float(1.0f);
        }

        binding.sourcePose.Resize(sourceCount);
        binding.sourcePosition.Resize(sourceCount);
        binding.sourceRotation.Resize(sourceCount);
        binding.sourceScale.Resize(sourceCount);
        binding.targetPosition.Resize(targetCount);
        binding.targetRotation.Resize(targetCount);
        binding.targetScale.Resize(targetCount);
        binding.active = true;
        return true;
    }

    void SampleRetargeted(const ModelAnimation& clip, RetargetBinding& binding, Float time, Array<BonePose>& pose)
    {
        if (false == binding.active)
        {
            return;
        }
        const std::size_t sourceCount = binding.sourceRest.Size();
        const std::size_t targetCount = binding.targetParents.Size() < pose.Size() ? binding.targetParents.Size() : pose.Size();
        // 원본 뼈대로 뽑아 모델 공간 자리를 짓는다.
        for (std::size_t bone = 0; bone < sourceCount; ++bone)
        {
            binding.sourcePose[bone] = binding.sourceRest[bone];
        }
        SampleClip(clip, binding.sourceTracks, time, binding.sourcePose);
        for (std::size_t bone = 0; bone < sourceCount; ++bone)
        {
            const Int32 parent = binding.sourceParents[bone];
            const Bool hasParent = parent >= 0 && static_cast<std::size_t>(parent.Get()) < bone;
            const std::size_t at = hasParent ? static_cast<std::size_t>(parent.Get()) : 0;
            const BonePose& local = binding.sourcePose[bone];
            ComposeTransform3D(hasParent ? binding.sourcePosition[at] : binding.sourceRootPosition,
                hasParent ? binding.sourceRotation[at] : binding.sourceRootRotation, hasParent ? binding.sourceScale[at] : binding.sourceRootScale,
                local.position, local.rotation, local.scale, binding.sourcePosition[bone], binding.sourceRotation[bone], binding.sourceScale[bone]);
        }
        // 대상은 부모부터 내려가며 이은 뼈를 바꾸고, 바꾼 자리로 아래 뼈의 부모를 짓는다.
        for (std::size_t bone = 0; bone < targetCount; ++bone)
        {
            const Int32 parent = binding.targetParents[bone];
            const Bool hasParent = parent >= 0 && static_cast<std::size_t>(parent.Get()) < bone;
            const std::size_t at = hasParent ? static_cast<std::size_t>(parent.Get()) : 0;
            const Vector3 parentPosition = hasParent ? binding.targetPosition[at] : binding.targetRootPosition;
            const Quaternion parentRotation = hasParent ? binding.targetRotation[at] : binding.targetRootRotation;
            const Vector3 parentScale = hasParent ? binding.targetScale[at] : binding.targetRootScale;
            const Int32 from = binding.sourceOfTarget[bone];
            if (from >= 0 && static_cast<std::size_t>(from.Get()) < sourceCount)
            {
                const std::size_t source = static_cast<std::size_t>(from.Get());
                // 원본이 쉬는 자세에서 모델 공간으로 돈 만큼을 대상의 쉬는 자세에 곱한다.
                const Quaternion change = Multiply(binding.sourceRotation[source], Conjugate(binding.sourceRestRotation[source]));
                const Quaternion world = Normalize(Multiply(change, binding.targetRestRotation[bone]));
                pose[bone].rotation = Normalize(Multiply(Conjugate(parentRotation), world));
                if (binding.translateTarget[bone])
                {
                    const Vector3 moved = Scale(Subtract(binding.sourcePosition[source], binding.sourceRestPosition[source]), binding.heightRatio);
                    const Vector3 place = Add(binding.targetRestPosition[bone], moved);
                    const Vector3 local = Rotate(Conjugate(parentRotation), Subtract(place, parentPosition));
                    pose[bone].position = Vector3{SafeDivide(local.x, parentScale.x), SafeDivide(local.y, parentScale.y), SafeDivide(local.z, parentScale.z)};
                }
            }
            ComposeTransform3D(parentPosition, parentRotation, parentScale, pose[bone].position, pose[bone].rotation, pose[bone].scale,
                binding.targetPosition[bone], binding.targetRotation[bone], binding.targetScale[bone]);
        }
    }
}
