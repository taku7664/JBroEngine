#include <JBro/Framework3DSystem/Animation/HumanoidProfile.h>

#include <JBro/Types/Bool.h>
#include <JBro/Types/String.h>

#include <initializer_list>

namespace JBro
{
    namespace
    {
        struct ProfileBone
        {
            std::string_view name;
            HumanoidGroup group;
        };

        // Godot `SkeletonProfileHumanoid` 의 차례와 이름이다.
        constexpr ProfileBone Profile[] =
        {
            {"Root", HumanoidGroup::Body}, {"Hips", HumanoidGroup::Body}, {"Spine", HumanoidGroup::Body}, {"Chest", HumanoidGroup::Body},
            {"UpperChest", HumanoidGroup::Body}, {"Neck", HumanoidGroup::Body}, {"Head", HumanoidGroup::Body}, {"LeftEye", HumanoidGroup::Body},
            {"RightEye", HumanoidGroup::Body}, {"Jaw", HumanoidGroup::Body},
            {"LeftShoulder", HumanoidGroup::LeftArm}, {"LeftUpperArm", HumanoidGroup::LeftArm}, {"LeftLowerArm", HumanoidGroup::LeftArm}, {"LeftHand", HumanoidGroup::LeftArm},
            {"LeftThumbMetacarpal", HumanoidGroup::LeftHand}, {"LeftThumbProximal", HumanoidGroup::LeftHand}, {"LeftThumbDistal", HumanoidGroup::LeftHand},
            {"LeftIndexProximal", HumanoidGroup::LeftHand}, {"LeftIndexIntermediate", HumanoidGroup::LeftHand}, {"LeftIndexDistal", HumanoidGroup::LeftHand},
            {"LeftMiddleProximal", HumanoidGroup::LeftHand}, {"LeftMiddleIntermediate", HumanoidGroup::LeftHand}, {"LeftMiddleDistal", HumanoidGroup::LeftHand},
            {"LeftRingProximal", HumanoidGroup::LeftHand}, {"LeftRingIntermediate", HumanoidGroup::LeftHand}, {"LeftRingDistal", HumanoidGroup::LeftHand},
            {"LeftLittleProximal", HumanoidGroup::LeftHand}, {"LeftLittleIntermediate", HumanoidGroup::LeftHand}, {"LeftLittleDistal", HumanoidGroup::LeftHand},
            {"RightShoulder", HumanoidGroup::RightArm}, {"RightUpperArm", HumanoidGroup::RightArm}, {"RightLowerArm", HumanoidGroup::RightArm}, {"RightHand", HumanoidGroup::RightArm},
            {"RightThumbMetacarpal", HumanoidGroup::RightHand}, {"RightThumbProximal", HumanoidGroup::RightHand}, {"RightThumbDistal", HumanoidGroup::RightHand},
            {"RightIndexProximal", HumanoidGroup::RightHand}, {"RightIndexIntermediate", HumanoidGroup::RightHand}, {"RightIndexDistal", HumanoidGroup::RightHand},
            {"RightMiddleProximal", HumanoidGroup::RightHand}, {"RightMiddleIntermediate", HumanoidGroup::RightHand}, {"RightMiddleDistal", HumanoidGroup::RightHand},
            {"RightRingProximal", HumanoidGroup::RightHand}, {"RightRingIntermediate", HumanoidGroup::RightHand}, {"RightRingDistal", HumanoidGroup::RightHand},
            {"RightLittleProximal", HumanoidGroup::RightHand}, {"RightLittleIntermediate", HumanoidGroup::RightHand}, {"RightLittleDistal", HumanoidGroup::RightHand},
            {"LeftUpperLeg", HumanoidGroup::LeftLeg}, {"LeftLowerLeg", HumanoidGroup::LeftLeg}, {"LeftFoot", HumanoidGroup::LeftLeg}, {"LeftToes", HumanoidGroup::LeftLeg},
            {"RightUpperLeg", HumanoidGroup::RightLeg}, {"RightLowerLeg", HumanoidGroup::RightLeg}, {"RightFoot", HumanoidGroup::RightLeg}, {"RightToes", HumanoidGroup::RightLeg},
        };
        static_assert(sizeof(Profile) / sizeof(Profile[0]) == 56, "the humanoid profile has 56 bones");

        // 자동 맞추기가 보는 부위다. 옆이 있는 부위는 왼쪽·오른쪽 이름이 따로 있다.
        enum class Part : std::uint8_t
        {
            None,
            Root,
            Hips,
            Spine,
            Neck,
            Head,
            Jaw,
            Eye,
            Shoulder,
            UpperArm,
            LowerArm,
            Hand,
            Thumb,
            Index,
            Middle,
            Ring,
            Little,
            UpperLeg,
            LowerLeg,
            Foot,
            Toes
        };

        enum class Side : std::uint8_t
        {
            Center,
            Left,
            Right
        };

        struct Guess
        {
            Part part = Part::None;
            Side side = Side::Center;
        };

        char Lower(char c)
        {
            return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
        }

        Bool IsLetter(char c)
        {
            return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        }

        Bool IsDigit(char c)
        {
            return c >= '0' && c <= '9';
        }

        // 뼈 이름을 소문자 낱말로 나눈다. 글자가 아닌 것에서 끊고, 소문자 뒤의 대문자(`LeftUpLeg`)와 글자·숫자 사이에서도 끊는다.
        // 이름공간(`mixamorig:`)은 버린다.
        void SplitWords(std::string_view name, Array<String>& words)
        {
            words.Clear();
            const std::size_t colon = name.find_last_of(':');
            if (colon != std::string_view::npos)
            {
                name = name.substr(colon + 1);
            }
            String word;
            for (std::size_t at = 0; at < name.size(); ++at)
            {
                const char c = name[at];
                const Bool letter = IsLetter(c);
                const Bool digit = IsDigit(c);
                if (false == letter && false == digit)
                {
                    if (false == word.empty())
                    {
                        words.Add(word);
                        word.clear();
                    }
                    continue;
                }
                if (false == word.empty())
                {
                    const char previous = name[at - 1];
                    const Bool camel = c >= 'A' && c <= 'Z' && previous >= 'a' && previous <= 'z';
                    const Bool kind = IsDigit(previous) != digit;
                    if (camel || kind)
                    {
                        words.Add(word);
                        word.clear();
                    }
                }
                word.push_back(Lower(c));
            }
            if (false == word.empty())
            {
                words.Add(word);
            }
        }

        Bool Has(const Array<String>& words, std::string_view word)
        {
            for (const String& each : words)
            {
                if (std::string_view(each.data(), each.size()) == word)
                {
                    return true;
                }
            }
            return false;
        }

        Bool HasAny(const Array<String>& words, std::initializer_list<std::string_view> list)
        {
            for (const std::string_view& word : list)
            {
                if (Has(words, word))
                {
                    return true;
                }
            }
            return false;
        }

        Guess GuessBone(std::string_view name)
        {
            Array<String> words;
            SplitWords(name, words);
            Guess guess;
            // 보조 뼈는 고르지 않는다.
            if (HasAny(words, {"twist", "roll", "ik", "fk", "pole", "target", "end", "nub", "tip", "top", "helper", "corrective", "ctrl", "mch", "null",
                    "metacarpal", "meta", "prop", "weapon", "socket"}))
            {
                return guess;
            }
            // 옆. 낱말이 `left`·`l` 이거나 `left` 로 시작하면(`lefthand`) 왼쪽이다.
            for (String& word : words)
            {
                if (word == "l" || word == "left")
                {
                    guess.side = Side::Left;
                    word.clear();
                }
                else if (word == "r" || word == "right")
                {
                    guess.side = Side::Right;
                    word.clear();
                }
                else if (word.size() > 4 && word.compare(0, 4, "left") == 0)
                {
                    guess.side = Side::Left;
                    word.erase(0, 4);
                }
                else if (word.size() > 5 && word.compare(0, 5, "right") == 0)
                {
                    guess.side = Side::Right;
                    word.erase(0, 5);
                }
            }
            // 손가락이 손보다 먼저다(`LeftHandIndex1`).
            if (HasAny(words, {"thumb"}))
            {
                guess.part = Part::Thumb;
            }
            else if (HasAny(words, {"index", "pointer"}))
            {
                guess.part = Part::Index;
            }
            else if (HasAny(words, {"middle"}))
            {
                guess.part = Part::Middle;
            }
            else if (HasAny(words, {"ring"}))
            {
                guess.part = Part::Ring;
            }
            else if (HasAny(words, {"pinky", "little", "small"}))
            {
                guess.part = Part::Little;
            }
            else if (HasAny(words, {"shoulder", "clavicle", "collar", "collarbone"}))
            {
                guess.part = Part::Shoulder;
            }
            else if (HasAny(words, {"forearm", "lowerarm", "elbow"}) || (Has(words, "arm") && HasAny(words, {"fore", "lower", "low"})))
            {
                guess.part = Part::LowerArm;
            }
            else if (HasAny(words, {"upperarm", "uparm", "arm"}))
            {
                guess.part = Part::UpperArm;
            }
            else if (HasAny(words, {"hand", "wrist"}))
            {
                guess.part = Part::Hand;
            }
            else if (HasAny(words, {"upleg", "thigh", "upperleg"}) || (Has(words, "leg") && HasAny(words, {"up", "upper"})))
            {
                guess.part = Part::UpperLeg;
            }
            else if (HasAny(words, {"calf", "shin", "knee", "lowerleg", "leg"}))
            {
                guess.part = Part::LowerLeg;
            }
            else if (HasAny(words, {"toe", "toes", "toebase", "ball"}))
            {
                guess.part = Part::Toes;
            }
            else if (HasAny(words, {"foot", "ankle"}))
            {
                guess.part = Part::Foot;
            }
            else if (HasAny(words, {"eye"}))
            {
                guess.part = Part::Eye;
            }
            else if (HasAny(words, {"jaw"}))
            {
                guess.part = Part::Jaw;
            }
            else if (HasAny(words, {"head"}))
            {
                guess.part = Part::Head;
            }
            else if (HasAny(words, {"neck"}))
            {
                guess.part = Part::Neck;
            }
            else if (HasAny(words, {"hips", "hip", "pelvis"}))
            {
                guess.part = Part::Hips;
            }
            else if (HasAny(words, {"spine", "chest", "torso", "abdomen"}))
            {
                guess.part = Part::Spine;
            }
            else if (HasAny(words, {"root"}))
            {
                guess.part = Part::Root;
            }
            // 옆이 있어야 하는 부위인데 옆이 없거나, 가운데 부위인데 옆이 있으면 고르지 않는다.
            const Bool sided = guess.part >= Part::Eye && guess.part <= Part::Toes;
            if (sided != (guess.side != Side::Center))
            {
                guess.part = Part::None;
            }
            return guess;
        }

        UInt32 DepthOf(const ModelSkeleton& skeleton, Int32 bone)
        {
            UInt32 depth = 0;
            Int32 at = bone;
            while (at >= 0 && static_cast<std::size_t>(at.Get()) < skeleton.bones.Size() && depth < 1024)
            {
                at = skeleton.bones[static_cast<std::size_t>(at.Get())].parent;
                ++depth;
            }
            return depth;
        }

        // 그 부위·옆의 뼈 가운데 뿌리에 가까운 차례로 `limit` 개다.
        void Collect(const ModelSkeleton& skeleton, const Array<Guess>& guesses, Part part, Side side, UInt32 limit, Array<Int32>& found)
        {
            found.Clear();
            for (std::size_t bone = 0; bone < guesses.Size(); ++bone)
            {
                if (guesses[bone].part == part && guesses[bone].side == side)
                {
                    found.Add(static_cast<Int32>(bone));
                }
            }
            // 깊이로 고르게 늘어놓는다(뼈가 많지 않다).
            for (std::size_t i = 1; i < found.Size(); ++i)
            {
                for (std::size_t j = i; j > 0 && DepthOf(skeleton, found[j]) < DepthOf(skeleton, found[j - 1]); --j)
                {
                    const Int32 swap = found[j];
                    found[j] = found[j - 1];
                    found[j - 1] = swap;
                }
            }
            while (found.Size() > limit.Get())
            {
                found.Pop();
            }
        }

        void Put(const ModelSkeleton& skeleton, Array<String>& slots, std::string_view profile, Int32 bone)
        {
            const Int32 index = FindHumanoidBone(profile);
            if (index >= 0 && bone >= 0 && static_cast<std::size_t>(bone.Get()) < skeleton.bones.Size())
            {
                slots[static_cast<std::size_t>(index.Get())] = skeleton.bones[static_cast<std::size_t>(bone.Get())].name;
            }
        }

        Bool IsAncestor(const ModelSkeleton& skeleton, Int32 ancestor, Int32 bone)
        {
            UInt32 guard = 0;
            for (Int32 at = bone; at >= 0 && guard < 1024; ++guard)
            {
                if (at == ancestor)
                {
                    return true;
                }
                at = skeleton.bones[static_cast<std::size_t>(at.Get())].parent;
            }
            return false;
        }
    }

    std::string_view HumanoidBoneName(UInt32 index)
    {
        return index < HumanoidBoneCount ? Profile[index.Get()].name : std::string_view();
    }

    HumanoidGroup HumanoidBoneGroup(UInt32 index)
    {
        return index < HumanoidBoneCount ? Profile[index.Get()].group : HumanoidGroup::Body;
    }

    Int32 FindHumanoidBone(std::string_view profileName)
    {
        for (UInt32 index = 0; index < HumanoidBoneCount; ++index)
        {
            if (Profile[index.Get()].name == profileName)
            {
                return static_cast<Int32>(index.Get());
            }
        }
        return -1;
    }

    Int32 FindMappedBone(const ModelSkeleton& skeleton, const Array<ModelBoneMapping>& map, std::string_view profileName)
    {
        for (const ModelBoneMapping& entry : map)
        {
            if (std::string_view(entry.profile.data(), entry.profile.size()) == profileName && false == entry.bone.empty())
            {
                for (std::size_t bone = 0; bone < skeleton.bones.Size(); ++bone)
                {
                    if (skeleton.bones[bone].name == entry.bone)
                    {
                        return static_cast<Int32>(bone);
                    }
                }
                return -1;
            }
        }
        return -1;
    }

    std::string_view FindMappedProfile(const Array<ModelBoneMapping>& map, std::string_view boneName)
    {
        for (const ModelBoneMapping& entry : map)
        {
            if (std::string_view(entry.bone.data(), entry.bone.size()) == boneName)
            {
                return std::string_view(entry.profile.data(), entry.profile.size());
            }
        }
        return {};
    }

    void AutoMapHumanoid(const ModelSkeleton& skeleton, Array<ModelBoneMapping>& map)
    {
        map.Clear();
        Array<Guess> guesses;
        guesses.Resize(skeleton.bones.Size());
        for (std::size_t bone = 0; bone < skeleton.bones.Size(); ++bone)
        {
            const String& name = skeleton.bones[bone].name;
            guesses[bone] = GuessBone(std::string_view(name.data(), name.size()));
        }
        Array<String> slots;
        slots.Resize(HumanoidBoneCount.Get());
        Array<Int32> found;
        const auto first = [&](Part part, Side side)
        {
            Collect(skeleton, guesses, part, side, 1, found);
            return found.IsEmpty() ? Int32(-1) : found[0];
        };

        // 가운데.
        const Int32 hips = first(Part::Hips, Side::Center);
        const Int32 neck = first(Part::Neck, Side::Center);
        Put(skeleton, slots, "Hips", hips);
        Put(skeleton, slots, "Neck", neck);
        Put(skeleton, slots, "Head", first(Part::Head, Side::Center));
        Put(skeleton, slots, "Jaw", first(Part::Jaw, Side::Center));
        // 뿌리는 엉덩이 위의 `root` 뼈일 때만이다.
        const Int32 root = first(Part::Root, Side::Center);
        if (root >= 0 && hips >= 0 && root != hips && IsAncestor(skeleton, root, hips))
        {
            Put(skeleton, slots, "Root", root);
        }

        // 옆이 있는 부위.
        struct Limb
        {
            Part part;
            std::string_view left;
            std::string_view right;
        };
        constexpr Limb limbs[] =
        {
            {Part::Eye, "LeftEye", "RightEye"},
            {Part::Shoulder, "LeftShoulder", "RightShoulder"},
            {Part::UpperArm, "LeftUpperArm", "RightUpperArm"},
            {Part::LowerArm, "LeftLowerArm", "RightLowerArm"},
            {Part::Hand, "LeftHand", "RightHand"},
            {Part::UpperLeg, "LeftUpperLeg", "RightUpperLeg"},
            {Part::LowerLeg, "LeftLowerLeg", "RightLowerLeg"},
            {Part::Foot, "LeftFoot", "RightFoot"},
            {Part::Toes, "LeftToes", "RightToes"},
        };
        for (const Limb& limb : limbs)
        {
            Put(skeleton, slots, limb.left, first(limb.part, Side::Left));
            Put(skeleton, slots, limb.right, first(limb.part, Side::Right));
        }

        // 손가락은 뿌리 쪽부터 세 마디다.
        struct Finger
        {
            Part part;
            std::string_view name;
            std::string_view joints[3];
        };
        constexpr Finger fingers[] =
        {
            {Part::Thumb, "Thumb", {"Metacarpal", "Proximal", "Distal"}},
            {Part::Index, "Index", {"Proximal", "Intermediate", "Distal"}},
            {Part::Middle, "Middle", {"Proximal", "Intermediate", "Distal"}},
            {Part::Ring, "Ring", {"Proximal", "Intermediate", "Distal"}},
            {Part::Little, "Little", {"Proximal", "Intermediate", "Distal"}},
        };
        for (const Finger& finger : fingers)
        {
            for (UInt32 sideIndex = 0; sideIndex < 2; ++sideIndex)
            {
                const Side side = sideIndex == 0 ? Side::Left : Side::Right;
                Collect(skeleton, guesses, finger.part, side, 3, found);
                for (std::size_t joint = 0; joint < found.Size(); ++joint)
                {
                    String profile = side == Side::Left ? String("Left") : String("Right");
                    profile.append(finger.name.data(), finger.name.size());
                    profile.append(finger.joints[joint].data(), finger.joints[joint].size());
                    Put(skeleton, slots, std::string_view(profile.data(), profile.size()), found[joint]);
                }
            }
        }

        // 척추: 엉덩이와 목(없으면 어깨의 부모) 사이의 사슬을 아래에서 위로 Spine·Chest·UpperChest 에 나눈다.
        Int32 top = -1;
        if (neck >= 0)
        {
            top = skeleton.bones[static_cast<std::size_t>(neck.Get())].parent;
        }
        else
        {
            const Int32 shoulder = first(Part::Shoulder, Side::Left);
            const Int32 arm = shoulder >= 0 ? shoulder : first(Part::UpperArm, Side::Left);
            top = arm >= 0 ? skeleton.bones[static_cast<std::size_t>(arm.Get())].parent : Int32(-1);
        }
        if (hips >= 0 && top >= 0 && top != hips && IsAncestor(skeleton, hips, top))
        {
            Array<Int32> chain;
            UInt32 guard = 0;
            for (Int32 at = top; at >= 0 && at != hips && guard < 1024; ++guard)
            {
                chain.Insert(0, at);
                at = skeleton.bones[static_cast<std::size_t>(at.Get())].parent;
            }
            const std::size_t count = chain.Size();
            if (count >= 1)
            {
                Put(skeleton, slots, "Spine", chain[0]);
            }
            if (count == 2)
            {
                Put(skeleton, slots, "Chest", chain[1]);
            }
            if (count >= 3)
            {
                Put(skeleton, slots, "Chest", chain[(count - 1) / 2]);
                Put(skeleton, slots, "UpperChest", chain[count - 1]);
            }
        }

        for (UInt32 index = 0; index < HumanoidBoneCount; ++index)
        {
            if (false == slots[index.Get()].empty())
            {
                ModelBoneMapping entry;
                entry.profile = String(Profile[index.Get()].name);
                entry.bone = slots[index.Get()];
                map.Add(std::move(entry));
            }
        }
    }
}
