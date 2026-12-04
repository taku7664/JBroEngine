#pragma once

#include <JBro/Asset/ModelDecoder.h>
#include <JBro/AssetTypes/AssetTypes.h>
#include <JBro/Types/Array.h>
#include <JBro/Types/Int.h>
#include <JBro/Types/UInt.h>

#include <cstdint>
#include <string_view>

namespace JBro
{
    // **엔진의 휴머노이드 프로필**(D-468, skeletal-plan §3.2)이다. 뼈 이름은 Godot `SkeletonProfileHumanoid` 의 56 개와 같다 -
    // 뼈대 메타의 `BoneMap`(`ModelBoneMapping`)이 이 이름을 그 뼈대의 뼈에 잇고, 대응표가 있는 두 뼈대 사이에서 클립을 옮긴다(리타기팅).
    inline constexpr UInt32 HumanoidBoneCount = 56;

    // 에디터가 대응표를 묶어 보일 때의 갈래다.
    enum class HumanoidGroup : std::uint8_t
    {
        Body,
        LeftArm,
        LeftHand,
        RightArm,
        RightHand,
        LeftLeg,
        RightLeg
    };

    // 번호의 프로필 뼈 이름이다. 넘치면 빈 글자다.
    std::string_view HumanoidBoneName(UInt32 index);
    HumanoidGroup HumanoidBoneGroup(UInt32 index);
    // 이름의 프로필 번호다. 없으면 -1.
    Int32 FindHumanoidBone(std::string_view profileName);

    // 대응표에서 그 프로필 뼈가 가리키는 이 뼈대의 뼈 번호다. 적혀 있지 않거나 뼈대에 없는 뼈면 -1. 묶을 때 쓴다(프레임 경로에서 문자열을 견주지 않는다).
    Int32 FindMappedBone(const ModelSkeleton& skeleton, const Array<ModelBoneMapping>& map, std::string_view profileName);
    // 이 뼈대의 뼈가 대응표에서 어느 프로필 뼈인가. 없으면 빈 글자다.
    std::string_view FindMappedProfile(const Array<ModelBoneMapping>& map, std::string_view boneName);

    // **이름과 계층으로 대응표를 짐작한다**(Godot 의 BoneMapper 자동 맞추기 자리). 흔한 이름(Mixamo `mixamorig:LeftUpLeg`, 언리얼 마네킹 `thigh_l`,
    // `Bip001 L Thigh`, `upper_arm.L`)의 옆(왼쪽·오른쪽)과 부위 낱말을 보고, 척추는 엉덩이와 목 사이의 사슬을 위로 Spine·Chest·UpperChest 에 나누며,
    // 손가락은 손가락마다 뿌리 쪽부터 세 마디다. 비틀림·IK·끝 뼈(`twist`·`ik`·`end`·`nub`)는 고르지 않는다. 고르지 못한 프로필 뼈는 적지 않는다.
    // 결과는 프로필 차례다. 할당한다 - 에디터의 단추가 부른다.
    void AutoMapHumanoid(const ModelSkeleton& skeleton, Array<ModelBoneMapping>& map);
}
