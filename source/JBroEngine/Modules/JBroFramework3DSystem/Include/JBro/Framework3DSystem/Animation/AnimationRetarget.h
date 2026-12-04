#pragma once

#include <JBro/Asset/ModelDecoder.h>
#include <JBro/AssetTypes/AssetTypes.h>
#include <JBro/Framework3DSystem/Animation/AnimationPose.h>
#include <JBro/Types/Array.h>
#include <JBro/Types/Bool.h>
#include <JBro/Types/Float.h>
#include <JBro/Types/Int.h>
#include <JBro/Types/Math3D.h>
#include <JBro/Types/UInt.h>

namespace JBro
{
    // **리타기팅 묶음**(D-468, skeletal-plan §3.2 의 둘째 단계 앞 - 쉬는 자세 차이 보정)이다. 다른 뼈대에서 만든 클립을 이 뼈대에 옮긴다.
    // 두 뼈대 모두 휴머노이드 대응표(`BoneMap`)가 있을 때만 서고, 같은 프로필 뼈끼리 잇는다.
    //
    // **먼저 쉬는 자세를 맞춘다**(Unreal 리타기터의 자동 맞춤 자세 자리): 묶을 때 대상의 이은 뼈를 부모부터 내려가며, 다음 뼈(팔 → 아래팔, 허벅지 → 정강이처럼
    // 프로필이 정한 사슬의 다음)로 향하는 방향이 원본 쉬는 자세의 방향과 같아지게 최소 회전으로 돌려 둔다. 그래서 원본이 T 자세이고 대상이 A 자세여도 원본이 쉬면 대상도 T 자세다.
    // **회전은 모델 공간의 변화를 옮긴다**: 원본 뼈가 제 쉬는 자세에서 모델 공간으로 얼마나 돌았는지(`애니 x 쉬는 자세의 역`)를 대상 뼈의 맞춘 쉬는 자세에 곱하고
    // 대상의 부모(이미 옮긴 것)로 나눠 로컬로 되돌린다. 그래서 뼈의 축 방향(뼈 롤)이 다른 뼈대끼리도 같은 몸짓이 된다.
    // **위치는 `Root`·`Hips` 만**이다: 원본의 모델 공간 이동을 엉덩이 높이의 비(대상/원본)로 줄이거나 늘려 대상 쉬는 자리에 더한다. 다른 뼈는 대상의 뼈 길이를 지킨다.
    // 두 모델이 모델 공간에서 같은 쪽을 본다고 가정한다(가져오기가 둘 다 Y 위로 맞춘다 - 앞쪽은 맞추지 않는다).
    //
    // 배열은 묶을 때(`BindRetarget`) 한 번 잡는다. 뽑기(`SampleRetargeted`)는 프레임 경로라 할당하지 않는다.
    struct RetargetBinding
    {
        Bool active = false;
        // 원본 뼈대.
        Array<Int32> sourceParents;
        Array<BonePose> sourceRest;
        Vector3 sourceRootPosition;
        Quaternion sourceRootRotation;
        Vector3 sourceRootScale{1.0f, 1.0f, 1.0f};
        Array<Quaternion> sourceRestRotation;
        Array<Vector3> sourceRestPosition;
        // 트랙 → 원본 뼈 번호.
        Array<Int32> sourceTracks;
        // 대상 뼈대.
        Array<Int32> targetParents;
        Vector3 targetRootPosition;
        Quaternion targetRootRotation;
        Vector3 targetRootScale{1.0f, 1.0f, 1.0f};
        // 맞춘 쉬는 자세의 모델 공간 회전이다(위의 맞추기를 건 뒤). 위치는 맞추기 전의 쉬는 자리다(엉덩이 이동의 기준).
        Array<Quaternion> targetRestRotation;
        Array<Vector3> targetRestPosition;
        // 대상 뼈 → 원본 뼈 번호(-1 이면 잇지 않는다 - 그 뼈는 아래 자세 그대로).
        Array<Int32> sourceOfTarget;
        // 대상 뼈가 위치도 받는가(`Root`·`Hips`).
        Array<Bool> translateTarget;
        Float heightRatio = 1.0f;
        // 셈 칸.
        Array<BonePose> sourcePose;
        Array<Vector3> sourcePosition;
        Array<Quaternion> sourceRotation;
        Array<Vector3> sourceScale;
        Array<Vector3> targetPosition;
        Array<Quaternion> targetRotation;
        Array<Vector3> targetScale;
    };

    // 두 뼈대와 대응표로 묶는다. 대응표가 비었거나 이은 뼈가 하나도 없으면 `active` 가 거짓이고 거짓을 돌려준다(그때는 이름으로 묶는다).
    Bool BindRetarget(const ModelSkeleton& source, const Array<ModelBoneMapping>& sourceMap, const ModelSkeleton& target,
        const Array<ModelBoneMapping>& targetMap, const ModelAnimation& clip, RetargetBinding& binding);

    // 클립을 `time` 에서 원본 뼈대로 뽑아 대상 자세 `pose` 의 이은 뼈를 덮어쓴다. 잇지 않은 뼈는 그대로다(`SampleClip` 과 같은 약속).
    // `pose` 는 대상 뼈 수여야 한다.
    void SampleRetargeted(const ModelAnimation& clip, RetargetBinding& binding, Float time, Array<BonePose>& pose);
}
