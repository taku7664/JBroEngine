#pragma once

#include <JBro/AssetTypes/AssetTypes.h>
#include <JBro/Reflection/StringTypeDescriptor.h>
#include <JBro/Reflection/ContainerTypeDescriptors.h>
#include <JBro/Reflection/Math3DReflection.h>
#include <JBro/Reflection/CoreTypeDescriptors.h>
#include <JBro/Reflection/EnumDescriptor.h>
#include <JBro/Reflection/Field.h>

namespace JBro
{
    // `AssetId` 는 `Uuid` 의 별칭이라 설명서도 그것이다(`CoreTypeDescriptors.h` 의 `TypeDescriptorOf<Uuid>`).
    // 저장 파일에는 32 자리 16 진수 하나로 적힌다.

    JBRO_DEFINE_ENUM_TYPE(SpriteSliceType, "JBro.SpriteSliceType",
        { SpriteSliceType::None,      "None" },
        { SpriteSliceType::CellSize,  "CellSize" },
        { SpriteSliceType::CellCount, "CellCount" });

    // `.jmeta` 의 `Sprite.ImportOptions` 가 이 표로 읽히고 쓰인다. 필드 이름이 파일의 키다.
    template <>
    struct TypeDescriptorOf<SpriteImportOptions>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&SpriteImportOptions::sliceType>(),
                MakeFieldEntry<&SpriteImportOptions::rowCount>(),
                MakeFieldEntry<&SpriteImportOptions::columnCount>(),
                MakeFieldEntry<&SpriteImportOptions::cellWidth>(),
                MakeFieldEntry<&SpriteImportOptions::cellHeight>(),
                MakeFieldEntry<&SpriteImportOptions::marginX>(),
                MakeFieldEntry<&SpriteImportOptions::marginY>(),
                MakeFieldEntry<&SpriteImportOptions::gapX>(),
                MakeFieldEntry<&SpriteImportOptions::gapY>(),
                MakeFieldEntry<&SpriteImportOptions::pivotX>(Attribute::Range(0.0f, 1.0f)),
                MakeFieldEntry<&SpriteImportOptions::pivotY>(Attribute::Range(0.0f, 1.0f)),
                MakeFieldEntry<&SpriteImportOptions::pixelsPerUnit>(),
                MakeFieldEntry<&SpriteImportOptions::borderLeft>(),
                MakeFieldEntry<&SpriteImportOptions::borderTop>(),
                MakeFieldEntry<&SpriteImportOptions::borderRight>(),
                MakeFieldEntry<&SpriteImportOptions::borderBottom>(),
            };
            static const StaticPropertyTable<16> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<SpriteImportOptions>("JBro.SpriteImportOptions", fields.Get());
            return descriptor;
        }
    };

    JBRO_DEFINE_ENUM_TYPE(TextureFilter, "JBro.TextureFilter",
        { TextureFilter::Default, "Default" },
        { TextureFilter::Nearest, "Nearest" },
        { TextureFilter::Linear,  "Linear" });

    JBRO_DEFINE_ENUM_TYPE(TextureColorSpace, "JBro.TextureColorSpace",
        { TextureColorSpace::Auto,   "Auto" },
        { TextureColorSpace::Srgb,   "Srgb" },
        { TextureColorSpace::Linear, "Linear" });

    JBRO_DEFINE_ENUM_TYPE(ModelNormals, "JBro.ModelNormals",
        { ModelNormals::Import,    "Import" },
        { ModelNormals::Calculate, "Calculate" });

    JBRO_DEFINE_ENUM_TYPE(FontRenderMode, "JBro.FontRenderMode",
        { FontRenderMode::Bitmap, "Bitmap" },
        { FontRenderMode::Sdf,    "Sdf" });

    JBRO_DEFINE_ENUM_TYPE(FontPrewarm, "JBro.FontPrewarm",
        { FontPrewarm::None,    "None" },
        { FontPrewarm::Ascii,   "Ascii" },
        { FontPrewarm::Ksx1001, "Ksx1001" });

    // `.jmeta` 의 `Texture.ImportOptions` 가 이 표로 읽히고 쓰인다.
    template <>
    struct TypeDescriptorOf<TextureImportOptions>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&TextureImportOptions::filter>(),
                MakeFieldEntry<&TextureImportOptions::colorSpace>(),
                MakeFieldEntry<&TextureImportOptions::mipmaps>(),
            };
            static const StaticPropertyTable<3> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<TextureImportOptions>("JBro.TextureImportOptions", fields.Get());
            return descriptor;
        }
    };

    // `.jmeta` 의 `Model.ImportOptions` 가 이 표로 읽히고 쓰인다(D-392).
    template <>
    struct TypeDescriptorOf<ModelImportOptions>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&ModelImportOptions::scale>(Attribute::Range(0.0001f, 10000.0f)),
                MakeFieldEntry<&ModelImportOptions::convertUnits>(),
                MakeFieldEntry<&ModelImportOptions::normals>(),
                MakeFieldEntry<&ModelImportOptions::smoothingAngle>(Attribute::Range(0.0f, 180.0f)),
                MakeFieldEntry<&ModelImportOptions::importMaterials>(),
            };
            static const StaticPropertyTable<5> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<ModelImportOptions>("JBro.ModelImportOptions", fields.Get());
            return descriptor;
        }
    };

    // 모델 `.jmeta` 하위 항목의 `Sockets` 목록 원소다(D-460). 필드 이름이 파일의 키다.
    template <>
    struct TypeDescriptorOf<ModelSocket>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&ModelSocket::name>(),
                MakeFieldEntry<&ModelSocket::bone>(),
                MakeFieldEntry<&ModelSocket::position>(),
                MakeFieldEntry<&ModelSocket::rotation>(),
                MakeFieldEntry<&ModelSocket::scale>(),
            };
            static const StaticPropertyTable<5> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<ModelSocket>("JBro.ModelSocket", fields.Get());
            return descriptor;
        }
    };

    // 모델 `.jmeta` 의 뼈대 항목 `Masks` 원소와 그 `bones` 원소다(D-464). 필드 이름이 파일의 키다.
    template <>
    struct TypeDescriptorOf<ModelMaskBone>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&ModelMaskBone::bone>(),
                MakeFieldEntry<&ModelMaskBone::weight>(),
            };
            static const StaticPropertyTable<2> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<ModelMaskBone>("JBro.ModelMaskBone", fields.Get());
            return descriptor;
        }
    };

    template <>
    struct TypeDescriptorOf<ModelBoneMask>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&ModelBoneMask::name>(),
                MakeFieldEntry<&ModelBoneMask::bones>(),
            };
            static const StaticPropertyTable<2> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<ModelBoneMask>("JBro.ModelBoneMask", fields.Get());
            return descriptor;
        }
    };

    // 모델 `.jmeta` 의 뼈대 항목 `BoneMap` 원소다(D-468). 필드 이름이 파일의 키다.
    template <>
    struct TypeDescriptorOf<ModelBoneMapping>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&ModelBoneMapping::profile>(),
                MakeFieldEntry<&ModelBoneMapping::bone>(),
            };
            static const StaticPropertyTable<2> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<ModelBoneMapping>("JBro.ModelBoneMapping", fields.Get());
            return descriptor;
        }
    };

    // 모델 `.jmeta` 의 `Clip.Events` 원소와 `Clip` 블록이다(D-462). 필드 이름이 파일의 키다.
    template <>
    struct TypeDescriptorOf<ModelClipEvent>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&ModelClipEvent::name>(),
                MakeFieldEntry<&ModelClipEvent::time>(),
            };
            static const StaticPropertyTable<2> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<ModelClipEvent>("JBro.ModelClipEvent", fields.Get());
            return descriptor;
        }
    };

    template <>
    struct TypeDescriptorOf<ModelClipSettings>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&ModelClipSettings::source>(),
                MakeFieldEntry<&ModelClipSettings::start>(),
                MakeFieldEntry<&ModelClipSettings::end>(),
                MakeFieldEntry<&ModelClipSettings::loop>(),
                MakeFieldEntry<&ModelClipSettings::events>(),
            };
            static const StaticPropertyTable<5> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<ModelClipSettings>("JBro.ModelClipSettings", fields.Get());
            return descriptor;
        }
    };

    // 이펙트 편집 창의 종류 고르기와 `.jfx` 의 `Kind:` 가 이 이름을 쓴다(D-306).
    JBRO_DEFINE_ENUM_TYPE(AudioEffectKind, "JBro.AudioEffectKind",
        { AudioEffectKind::Reverb,     "Reverb" },
        { AudioEffectKind::LowPass,    "LowPass" },
        { AudioEffectKind::HighPass,   "HighPass" },
        { AudioEffectKind::Echo,       "Echo" },
        { AudioEffectKind::Distortion, "Distortion" },
        { AudioEffectKind::Compressor, "Compressor" },
        { AudioEffectKind::Limiter,    "Limiter" },
        { AudioEffectKind::Equalizer,  "Equalizer" },
        { AudioEffectKind::Chorus,     "Chorus" },
        { AudioEffectKind::PitchShift, "PitchShift" });

    JBRO_DEFINE_ENUM_TYPE(AudioImportMode, "JBro.AudioImportMode",
        { AudioImportMode::Decompressed, "Decompressed" },
        { AudioImportMode::Streaming,    "Streaming" },
        { AudioImportMode::StreamFromDisk, "StreamFromDisk" });

    // `.jmeta` 의 `Audio.ImportOptions` 가 이 표로 읽히고 쓰인다(D-197).
    template <>
    struct TypeDescriptorOf<AudioImportOptions>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&AudioImportOptions::mode>(),
                MakeFieldEntry<&AudioImportOptions::gain>(Attribute::Range(0.0f, 4.0f)),
                MakeFieldEntry<&AudioImportOptions::mono>(),
                MakeFieldEntry<&AudioImportOptions::maxInstances>(Attribute::Range(0.0f, 64.0f)),
                MakeFieldEntry<&AudioImportOptions::cooldown>(Attribute::Range(0.0f, 5.0f)),
            };
            static const StaticPropertyTable<5> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<AudioImportOptions>("JBro.AudioImportOptions", fields.Get());
            return descriptor;
        }
    };

    // `.jmeta` 의 `Font.ImportOptions` 가 이 표로 읽히고 쓰인다(D-200).
    template <>
    struct TypeDescriptorOf<FontImportOptions>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&FontImportOptions::pixelsPerUnit>(),
                MakeFieldEntry<&FontImportOptions::filter>(),
                MakeFieldEntry<&FontImportOptions::renderMode>(),
                MakeFieldEntry<&FontImportOptions::sdfSize>(Attribute::Range(8.0f, 256.0f)),
                MakeFieldEntry<&FontImportOptions::sdfSpread>(Attribute::Range(1.0f, 32.0f)),
                MakeFieldEntry<&FontImportOptions::prewarm>(),
                MakeFieldEntry<&FontImportOptions::prewarmSize>(Attribute::Range(1.0f, 512.0f)),
            };
            static const StaticPropertyTable<7> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<FontImportOptions>("JBro.FontImportOptions", fields.Get());
            return descriptor;
        }
    };

    // `.jmeta` 의 `StringTable.ImportOptions` 가 이 표로 읽히고 쓰인다(D-226).
    template <>
    struct TypeDescriptorOf<StringTableOptions>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&StringTableOptions::locale>(),
            };
            static const StaticPropertyTable<1> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<StringTableOptions>("JBro.StringTableOptions", fields.Get());
            return descriptor;
        }
    };

    // `.jmeta` 의 `FontFamily.ImportOptions` 가 이 표로 읽히고 쓰인다(D-225).
    template <>
    struct TypeDescriptorOf<FontFamilyOptions>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&FontFamilyOptions::regularFontId>(),
                MakeFieldEntry<&FontFamilyOptions::boldFontId>(),
                MakeFieldEntry<&FontFamilyOptions::italicFontId>(),
                MakeFieldEntry<&FontFamilyOptions::boldItalicFontId>(),
            };
            static const StaticPropertyTable<4> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<FontFamilyOptions>("JBro.FontFamilyOptions", fields.Get());
            return descriptor;
        }
    };

    // ⚠ **이것은 저장되는 값이 아니다.** `AssetTypes.h` 가 스스로 "이번 실행에서의 위치"
    // 라고 적어 둔 대로, index/generation 은 다음 실행에서 다른 것을 가리킨다.
    //
    // 설명서를 주는 것은 인스펙터가 "무엇이 붙어 있는지" 를 보여 줄 수 있게 하기 위해서이고,
    // 이것을 필드로 가지는 컴포넌트는 `NoSerialize()` 를 붙인다. 그러지 않으면 저장 파일에
    // 다음 실행에서 뜻이 없는 숫자가 들어간다.
    template <>
    struct TypeDescriptorOf<AssetHandle>
    {
        static const TypeDescriptor& Get()
        {
            static const FieldEntry entries[] =
            {
                MakeFieldEntry<&AssetHandle::index>(Attribute::ReadOnly()),
                MakeFieldEntry<&AssetHandle::generation>(Attribute::ReadOnly()),
            };
            static const StaticPropertyTable<2> fields { entries };
            static const TypeDescriptor descriptor =
                MakeStructTypeDescriptor<AssetHandle>("JBro.AssetHandle", fields.Get());
            return descriptor;
        }
    };
}
