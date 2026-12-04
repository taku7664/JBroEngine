#pragma once

#include <JBro/Asset/AssetRegistry.h>
#include <JBro/Asset/AssetMetaFile.h>
#include <JBro/Asset/AssetSource.h>
#include <JBro/Asset/ColorLutFile.h>
#include <JBro/Asset/RenderTextureFile.h>
#include <JBro/Asset/MaterialShader.h>
#include <JBro/AssetTypes/AssetTypes.h>
#include <JBro/Core/Core.h>
#include <JBro/Reflection/PropertyInfo.h>
#include <JBro/Types/Array.h>
#include <JBro/Types/ArrayView.h>
#include <JBro/Types/String.h>
#include <JBro/Types/Table.h>

#include <cstddef>
#include <string_view>
#include <JBro/Types/Bool.h>
#include <JBro/Types/Float.h>
#include <JBro/Types/UInt.h>

#include <JBro/Asset/MaterialFile.h>
#include <JBro/Asset/ModelDecoder.h>

namespace JBro
{
    class IPlatform;

    // 로드된 텍스처다. **CPU 자료만이다** - GPU 텍스처는 프레임워크 시스템의 라이브러리가 든다(asset-plan §2.5).
    // 픽셀은 RGBA8, 왼쪽 위가 원점이다. `pixelGeneration` 은 in-place 재로드마다 오른다 - GPU 쪽이 이것을 보고
    // 다시 올릴지 정한다.
    struct TextureData
    {
        UInt32 width = 0;
        UInt32 height = 0;
        Array<std::byte> pixels;
        UInt32 pixelGeneration = 1;
        // 메타에 적힌 그대로다.
        TextureImportOptions options;
        // 프로젝트 기본을 적용한 값이다(D-117). `Default` 는 여기 오지 않는다 - 그리는 쪽은 이것만 본다.
        TextureFilter filter = TextureFilter::Nearest;
        // 실을 때 레코드의 같은 그림 열쇠다(`AssetRecord::sharedImageKey`, 모델의 내장 그림만, 아니면 0). 같은 열쇠의 그림은 픽셀이 같아
        // 에셋 시스템은 한 번만 읽고(material-plan 5 단계) 재질 라이브러리는 GPU 텍스처 하나를 나눠 쓴다.
        UInt64 sharedImageKey = 0;
    };

    // 로드된 스프라이트다. 자기 텍스처를 참조 수로 잡고 있다.
    struct SpriteData
    {
        AssetHandle texture;
        SpriteImportOptions options;
        Array<SpriteFrame> frames;
    };

    // 로드된 오디오다(D-197). **CPU 자료만이다** - 재생은 엔진의 믹서가 한다. `Decompressed` 면 `pcm` 이 f32 인터리브
    // 전체이고, `Streaming` 이면 `encoded` 가 파일 바이트 그대로다(믹서가 보이스마다 풀어 재생한다). `StreamFromDisk` 면 둘 다
    // 비고 `streamPath`(UTF-8 절대경로)만 있다 - 믹서의 스트리머가 그 파일을 연다(D-203). 형식은 파일 그대로다.
    // `dataGeneration` 은 in-place 재로드마다 오른다.
    struct AudioData
    {
        AudioImportOptions options;
        UInt32 sampleRate = 0;
        UInt32 channels = 0;
        UInt64 frameCount = 0;
        Array<Float> pcm;
        Array<std::byte> encoded;
        String streamPath;
        UInt32 dataGeneration = 1;
    };

    // 오디오 자료가 풀리거나 바뀌기 **직전에** 불린다. 믹서가 그 자료를 빌려 재생하고 있을 수 있으므로, 받는 쪽은 여기서
    // 그 클립의 보이스를 멈추고 등록을 내린다. 그 뒤에 자료가 풀린다 - 오디오 스레드가 풀린 메모리를 읽지 않게 하는 순서다.
    using AudioReleaseCallback = void (*)(void* user, AssetHandle handle);

    // 로드된 폰트다(D-200). **파일 바이트 그대로다** - 글리프는 텍스트 시스템의 아틀라스가 필요할 때 뜬다(text-plan §4.4).
    // `options.filter` 는 로드 때 정해져 `Default` 가 오지 않는다(텍스처와 같은 규칙, D-119). `options.pixelsPerUnit` 도
    // 0 이하가 오지 않는다. `dataGeneration` 은 in-place 재로드마다 오른다 - 아틀라스는 그것을 보고 옛 글리프를 버린다.
    struct FontData
    {
        FontImportOptions options;
        Array<std::byte> bytes;
        // 게임 빌드가 미리 떠 둔 아틀라스다(D-232). 패키지로 연 게임에만 있고, 텍스트 라이브러리가 표지를 보고 되살린다.
        Array<std::byte> bakedAtlas;
        UInt32 dataGeneration = 1;
    };

    // 폰트 임포트 옵션을 쓰는 쪽이 보는 값으로 정리한다(D-119·D-215): `Default` 샘플러는 프로젝트 것, 0 이하 PPU 는 기본, SDF 는 Linear,
    // SDF 크기 8~256·퍼짐 1~32. 에셋 시스템이 로드 때 부르고, 게임 빌드가 아틀라스를 미리 뜰 때도 같은 값을 쓴다.
    void NormalizeFontOptions(FontImportOptions& options, TextureFilter projectDefault);

    // 로드된 폰트 패밀리다(D-225). 칸마다 Font 핸들을 참조 수로 잡고 있다(스프라이트가 텍스처를 잡는 것과 같다). 빈 칸이나
    // Font 가 아닌 아이디는 빈 핸들이다. 칸 순서는 `FontFamilySlot` 이다. `dataGeneration` 은 in-place 재로드마다 오른다.
    enum class FontFamilySlot : std::uint8_t
    {
        Regular,
        Bold,
        Italic,
        BoldItalic,
        Count
    };

    struct FontFamilyData
    {
        FontFamilyOptions options;
        AssetHandle fonts[static_cast<std::size_t>(FontFamilySlot::Count)];
        UInt32 dataGeneration = 1;
    };

    // 로드된 문자열 표다(D-226). 파일의 최상위 맵(`키: 값`)이 그대로 들고, 로케일은 메타의 것이다. 값이 글자가 아닌 줄(맵·시퀀스)은
    // 건너뛴다. `dataGeneration` 은 in-place 재로드마다 오른다 - 게임 로컬라이징이 그것을 보고 다시 모은다.
    struct StringTableData
    {
        StringTableOptions options;
        Table<String, String> entries;
        UInt32 dataGeneration = 1;
    };

    // 로드된 소리 이펙트(`.jfx`, D-306)다. `dataGeneration` 은 in-place 재로드마다 오른다 - 오디오 시스템이 그것을 보고 재생 중인
    // 사슬의 값만 바꾼다(다시 시작하지 않는다, 기존의 세대 비교).
    struct AudioEffectData
    {
        AudioEffectSettings settings;
        UInt32 dataGeneration = 1;
    };

    // 로드된 3D LUT(`.cube`, D-343)다. `dataGeneration` 은 in-place 재로드마다 오른다 - 후처리 라이브러리가 그것을 보고 텍스처를 다시 올린다.
    struct ColorLutData
    {
        ColorLut lut;
        UInt32 dataGeneration = 1;
    };

    // 로드된 하늘 맵(`.hdr`, D-447)이다. 선형 빛 rgb 가 `width * height * 3` 이고 행은 위에서 아래다. `dataGeneration` 은 in-place 재로드마다 오른다 -
    // 프레임워크의 `EnvironmentLibrary` 가 그것을 보고 다시 굽는다.
    struct EnvironmentMapData
    {
        UInt32 width = 0;
        UInt32 height = 0;
        Array<Float> rgb;
        UInt32 dataGeneration = 1;
    };

    // 로드된 렌더 텍스처(`.jrt`, D-362)의 크기와 샘플러다. `dataGeneration` 은 in-place 재로드마다 오른다 - 스프라이트 라이브러리가 그것을 보고 타깃을 다시 만든다.
    struct RenderTextureData
    {
        RenderTextureSettings settings;
        UInt32 dataGeneration = 1;
    };

    // 로드된 후처리 프로필(`.jpost`, D-344)의 본문 글자다. 풀어 쓰는 것은 그래픽 모듈의 `PostProcessLibrary` 다(효과 종류 표가 거기 있다).
    struct PostProcessProfileData
    {
        String text;
        UInt32 dataGeneration = 1;
    };

    // 로드된 셰이더(`.hlsl`, D-347)다. 느슨한 에셋 폴더면 본문 글자(`source`)를 들고 머티리얼 라이브러리가 자리마다 굽는다. 게임 패키지면
    // 빌드가 구운 묶음(`compiled`)만 든다 - 원본은 싣지 않는다. `dataGeneration` 은 in-place 재로드마다 오른다.
    struct ShaderAssetData
    {
        // 에셋 폴더 기준 경로다. 컴파일 오류가 이 이름으로 줄을 말한다.
        String path;
        String source;
        CompiledShaderSet compiled;
        Bool hasCompiled = false;
        UInt32 dataGeneration = 1;
    };

    // 로드된 메시다(D-391, model-import-plan 4 단계). 모델의 하위 `Mesh` 레코드 하나 - 모델 파일을 읽어 그 이름의 메시를 꺼낸 것이다.
    // **CPU 자료만이다** - GPU 메시는 `MeshLibrary`(Framework3DSystem)가 든다(스프라이트와 같은 자리, asset-plan §2.5). 정점은 엔진 좌표·엔진 감김이다
    // (`ModelDecoder`). `dataGeneration` 은 in-place 재로드마다 오른다 - 라이브러리가 이것을 보고 다시 올린다.
    struct MeshData
    {
        Array<ModelVertex> vertices;
        Array<UInt32> indices;
        Bool hasUvs = false;
        // 파일에 탄젠트가 있었는가. 없으면 노멀맵을 읽지 않는다(D-399 (5)).
        Bool hasTangents = false;
        // 이 메시가 파일에서 쓰는 재질(모델의 하위 Material)이다. 없으면 비어 있다. 컴포넌트의 `materialId` 가 비면 이것을 쓴다(D-399 (3)).
        AssetId material;
        // 스킨 메시면 정점마다 뼈 넷과 가중치이고(`vertices` 와 같은 수), `skeleton` 이 그 뼈대(모델의 하위 Skeleton)다(D-456). 아니면 비어 있다.
        Array<ModelSkinWeights> skin;
        AssetId skeleton;
        // 그 뼈대를 메시가 잡은 참조다(스프라이트가 제 텍스처를 잡는 것과 같다) - 애니메이터가 프레임 경로에서 싣지 않고 이것을 본다(D-457).
        // 메시가 내려가거나 다시 읽히면 놓는다.
        AssetHandle skeletonAsset;
        // 이 메시만의 소켓이다(모델 메타의 제 항목, D-460). 뼈 이름으로 적혀 있다.
        Array<ModelSocket> sockets;
        UInt32 dataGeneration = 1;
    };

    // 로드된 뼈대(모델의 하위 Skeleton, D-456)다. `dataGeneration` 은 in-place 재로드마다 오른다.
    struct SkeletonData
    {
        ModelSkeleton skeleton;
        // 이 뼈대를 쓰는 모든 메시의 소켓이다(모델 메타의 제 항목, D-460). 메타를 고치면 제자리 재로드로 바뀌고 `dataGeneration` 이 오른다.
        Array<ModelSocket> sockets;
        // 이 뼈대의 뼈 마스크다(모델 메타의 제 항목, D-464). 애니메이터의 레이어가 이름으로 고른다. 소켓과 같이 제자리 재로드로 바뀐다.
        Array<ModelBoneMask> masks;
        // 휴머노이드 대응표다(모델 메타의 제 항목, D-468). 비면 이 뼈대는 리타기팅에 끼지 않는다(이름이 같은 뼈만 클립을 받는다).
        Array<ModelBoneMapping> boneMap;
        UInt32 dataGeneration = 1;
    };

    // 로드된 애니메이션(모델의 하위 AnimationClip, D-456)이다. 트랙은 뼈 이름으로 가리킨다. `dataGeneration` 은 in-place 재로드마다 오른다.
    struct AnimationClipData
    {
        // 메타의 클립 설정(D-462)을 건 뒤다 - 자른 구간의 0 초부터이고 이름은 하위 에셋의 이름이다.
        ModelAnimation animation;
        // 반복은 클립이 정한다(D-462). 설정이 없으면 반복이다.
        Bool loop = true;
        // 시간 차례의 이벤트다. 클립 구간 밖의 것은 빠져 있다.
        Array<ModelClipEvent> events;
        // 자르기 전 원본 애니메이션의 길이다(모델 에디터가 구간을 고칠 때 본다).
        Float sourceDuration = 0.0f;
        // **클립이 만들어진 뼈대**(D-468)다. 같은 모델의 하위 Skeleton 가운데 트랙의 뼈 이름이 가장 많이 닿는 것이고, 모델에 뼈대가 없으면 비어 있다.
        // 리타기팅이 원본의 쉬는 자세와 대응표를 여기서 읽는다. 메시처럼 클립이 그 뼈대를 잡고(`skeletonAsset`) 내려가거나 다시 읽히면 놓는다.
        AssetId skeleton;
        AssetHandle skeletonAsset;
        UInt32 dataGeneration = 1;
    };

    // 로드된 머티리얼이다. `.jmat` 은 두 갈래다(2026-11-19 main 통합, `IsStandardMaterialText`): 표준 머티리얼(D-399 - `desc`, 모델의 하위 Material 도 이것이다)과
    // 셰이더 머티리얼(D-347 - 본문 글자 `text`, 그래픽 모듈의 `MaterialLibrary` 가 셰이더를 굽고 렌더러에 올린다). `standard` 가 어느 쪽인지 말한다.
    // **값만이다** - 그림 칸은 아이디이고 GPU 자원은 라이브러리가 든다. `dataGeneration` 은 in-place 재로드마다 오른다.
    struct MaterialData
    {
        Bool standard = false;
        MaterialDesc desc;
        String text;
        UInt32 dataGeneration = 1;
    };

    // 워커에서 디코드할 에셋 하나다(D-236). `AssetSystem::PrepareDecode`(메인)가 경로와 옵션을 채우고, `DecodeAssetFile`
    // (어느 스레드든)이 파일을 읽어 자료를 채우며, `AssetSystem::AdoptDecoded`(메인)가 풀에 넣는다. 텍스처와 오디오만 이 길로
    // 간다 - 스프라이트는 주인 텍스처가 무거운 몫이라 그 텍스처가 대신 가고, 폰트·문자열 표는 파일을 한 번 읽을 뿐이라 동기
    // `Load` 에 둔다. 워커는 로그를 남기지 않는다(`Log` 는 메인 스레드 전용) - 실패 사유는 `failure` 에 적고 메인이 남긴다.
    struct AssetDecodeJob
    {
        AssetId id;
        AssetType type = AssetType::Unknown;
        // 레코드는 값으로 든다. 로드가 도는 동안 메인이 레지스트리를 다시 스캔하면 포인터가 죽는다.
        AssetRecord record;
        // 디스크 스트리밍 오디오의 이름이다(`IAssetSource::MakeStreamPath`, 메인에서 떠 온다).
        String streamPath;
        TextureData texture;
        AudioData audio;
        // `Decompressed` 오디오를 풀 샘플 레이트다(0 이면 파일 그대로, D-231). 에셋 시스템의 값을 준비할 때 떠 온다 - 워커는 에셋 시스템을 보지 않는다.
        UInt32 audioSampleRate = 0;
        Bool decoded = false;
        String failure;

        // **미뤄 둔 로드의 자리들이다**(D-455). 비어 있으면 캔버스 로드의 옛 길(`PrepareDecode`)이고, 차 있으면 `TakeDeferredJobs` 가 만든 작업이다 -
        // 받는 쪽(`AdoptDecoded`)이 새 자리를 잡지 않고 이 자리들을 채운다. 번호는 자리를 다시 읽으라고 했을 때 옛 결과를 버리는 데 쓴다.
        struct Target
        {
            AssetHandle handle;
            UInt32 serial = 0;
            // 모델의 내장 그림이면 모델 안의 이름이다. 워커가 그 그림을 디코드해 `embedded` 의 같은 자리에 둔다.
            String embeddedName;
        };
        Array<Target> targets;
        // 이 작업을 만들 때의 묶음 번호다. 그사이 프로젝트를 닫았다 열었으면 결과를 버린다.
        UInt32 bindSerial = 0;
        // `EnvironmentMap` 이면 디코드한 하늘이다.
        EnvironmentMapData environment;
        // `Model` 이면 모델 전체와 옵션, 곁 파일(`.gltf` 의 `.bin`, OBJ 의 `.mtl`)을 읽을 플랫폼과 에셋 폴더다. 곁 파일은 에셋이 아니라 레지스트리에 없다.
        ModelData model;
        ModelImportOptions modelOptions;
        IPlatform* platform = nullptr;
        String assetRoot;
        // 자리마다 디코드한 내장 그림이다(`targets` 와 같은 순서, 내장 그림이 아닌 자리는 빈다).
        Array<TextureData> embedded;
    };

    // 소스의 `Read`·`OpenStream` 과 디코더만 쓰고 에셋 시스템을 보지 않는다. 워커에서 부를 때는 `source.CanReadOnWorkers()` 가 참이어야 한다 -
    // `PrepareDecode` 가 그런 소스에서만 작업을 만든다. `job.type`·`record`·옵션(`texture.options`·`audio.options`)과, 디스크 스트리밍이면
    // `streamPath` 가 채워져 있어야 한다. 실패하면 거짓이고 `failure` 가 채워진다.
    Bool DecodeAssetFile(const IAssetSource& source, AssetDecodeJob& job);

    // 프로젝트 수명 동안 에셋 로드와 캐시를 소유한다(D-50·D-111). 사용자 호출 표면은 값형 Service::AssetService 다.
    //
    // **타입별 풀과 index+generation 핸들이다.** `IAsset` 가상 기반이 없다. 핸들의 `index` 상위 4 비트가 타입이고
    // 나머지가 풀의 자리다. 타입이 다른 핸들로 물으면 `nullptr` 다. `Load` 는 동기이고 메인 스레드다(무거운 디코드만 워커로
    // 보내는 길은 `PrepareDecode`·`DecodeAssetFile`·`AdoptDecoded`, D-236). **프레임 경로에서
    // 부르지 않는다** - 해석 패스(`BindComponentAssets`)가 캔버스 로드 뒤와 편집 뒤에만 돈다(asset-plan §2.6).
    // 참조 수가 0 이 되어도 곧 내려가지 않는다. `CollectUnused` 가 프로젝트 닫기·캔버스 전환 뒤에 내린다.
    class AssetSystem final : public IModule
    {
    public:
        Bool Initialize(const JMemoryContext& memory) override;
        void Shutdown() override;

        // 프로젝트를 열 때 레지스트리·플랫폼·에셋 폴더(UTF-8 절대경로)를 잇는다. 닫을 때 `Unbind` 가 전부 내린다.
        void Bind(IPlatform& platform, const AssetRegistry& registry, const char* assetRoot);
        // 바이트를 `source` 에서 받는다(패키지로 여는 게임, D-232). `source` 는 `Unbind` 까지 살아야 한다. 에셋 폴더는 없다 - `GetAssetRoot` 가 빈다.
        void Bind(IPlatform& platform, const AssetRegistry& registry, const IAssetSource& source);
        // 지금 바이트를 주는 곳이다. 잇지 않았으면 null 이다. 스트리밍 오디오를 여는 쪽(믹서의 스트리머)이 `OpenStream` 을 부른다.
        const IAssetSource* GetSource() const;
        // 경로로 찾은 에셋의 원본 바이트다. 게임 호스트가 시작 캔버스를 읽는 길이다 - 패키지로 열어도 같다.
        Bool ReadSourceByPath(std::string_view relativePath, Array<std::byte>& out) const;
        void Unbind();
        Bool IsBound() const;

        // 프로젝트의 `TextureFilter` 다(D-117). 임포트 옵션이 `Default` 인 텍스처가 이것을 받는다. 로드·재로드 때
        // 적용되므로 프로젝트를 열 때(`Bind` 전에) 정한다. `Default` 를 주면 `Nearest` 로 본다.
        void SetDefaultTextureFilter(TextureFilter filter);
        TextureFilter GetDefaultTextureFilter() const;

        // 프로젝트의 폰트 목록이다(`Fonts`, D-200 (6)). 아이디만 든다 - 로드는 쓰는 쪽(텍스트 시스템)이 하고 핸들도 그쪽이 든다.
        // 목록이 바뀌면 판번호가 오른다. 쓰는 쪽은 판번호가 다를 때만 다시 로드한다.
        void SetProjectFonts(ArrayView<const AssetId> fonts);
        ArrayView<const AssetId> GetProjectFonts() const;
        UInt32 GetProjectFontsRevision() const;

        // 잇긴 에셋 폴더(UTF-8 절대경로)와 레지스트리의 레코드가 가리키는 메타 경로다. 에디터가 메타를 고쳐 쓸 때 쓴다(D-120).
        const String& GetAssetRoot() const;
        String GetMetaPath(const AssetRecord& record) const;
        // 레코드가 가리키는 원본 파일의 경로다. 에디터가 값을 본문에 든 에셋(`.jmat`)을 고쳐 쓸 때 쓴다(material-plan 4 단계).
        String GetSourcePath(const AssetRecord& record) const;

        // 로드돼 있으면 참조 수만 올리고 같은 핸들을 준다. 레지스트리에 없거나 이 판이 아직 싣지 못하는 타입
        // (Mesh·Material·Shader·Canvas·...)이거나 읽기·디코드가 실패하면 빈 핸들이다.
        AssetHandle Load(AssetId id);
        // 워커 디코드를 준비한다(D-236). 텍스처·오디오면 그것을, 스프라이트면 주인 텍스처를 `job` 에 채운다. 이미 실렸거나
        // 이 길로 가지 않는 타입·없는 레코드·읽히지 않는 메타·워커에서 읽을 수 없는 소스(패키지)·빌드가 디코드해 둔 텍스처면 거짓이다 -
        // 그런 것은 `Load` 가 동기로 다룬다(디코드해 둔 텍스처는 복사뿐이다). 메인 스레드다.
        Bool PrepareDecode(AssetId id, AssetDecodeJob& job);
        // 디코드한 자료를 풀에 넣고 참조 하나를 잡은 핸들을 준다. 그사이 누가 실었으면 자료는 버리고 그 핸들의 참조를 올린다.
        // 디코드가 실패했거나 묶이지 않았으면 빈 핸들이고, 실패 사유는 로그에 남는다. 메인 스레드다.
        AssetHandle AdoptDecoded(AssetDecodeJob& job);
        // **무거운 디코드를 미룬다**(D-455). 켜면 `Load` 가 그림 파일·모델의 내장 그림·모델의 메시와 재질·하늘 맵을 그 자리에서 디코드하지 않고
        // 빈 자리의 핸들을 곧바로 준다. 자리는 `IsPending` 이 참이고 `Get*` 은 null 이다. `TakeDeferredJobs` 가 작업을 내주고 워커가 디코드한 것을
        // `AdoptDecoded` 가 그 자리에 채우며 자료 세대를 올린다 - 그리는 쪽은 세대를 보고 다시 올린다. 에디터가 켠다(프레임이 디코드를 기다리지 않는다).
        // 워커에서 읽을 수 없는 소스(패키지)·빌드가 꺼내 둔 블롭·이미 실린 같은 그림·이미 디코드해 둔 모델은 그대로 동기다(복사뿐이다).
        void SetDeferredDecode(Bool deferred);
        Bool IsDeferredDecode() const;
        // 자리는 잡혔고 자료는 아직 디코드 중이다.
        Bool IsPending(AssetHandle handle) const;
        // 아직 내주지 않은 미룬 자리를 작업으로 묶어 `jobs` 에 더한다. 같은 모델의 메시·재질·내장 그림은 작업 하나다(모델을 한 번만 디코드한다).
        // 더한 수를 돌려준다. 메인 스레드다. 작업은 `DecodeAssetFile` 로 워커에서 디코드하고 `AdoptDecoded` 로 돌려준다.
        UInt32 TakeDeferredJobs(Array<AssetDecodeJob>& jobs);
        // 참조 수를 내린다. 0 이 되어도 자료는 `CollectUnused` 까지 산다.
        void Release(AssetHandle handle);
        // 로드돼 있으면 그 핸들, 아니면 빈 핸들. 참조 수를 건드리지 않는다.
        AssetHandle Find(AssetId id) const;
        Bool IsLoaded(AssetHandle handle) const;
        UInt32 GetReferenceCount(AssetHandle handle) const;

        const TextureData* GetTexture(AssetHandle handle) const;
        const SpriteData* GetSprite(AssetHandle handle) const;
        const AudioData* GetAudio(AssetHandle handle) const;
        const FontData* GetFont(AssetHandle handle) const;
        const FontFamilyData* GetFontFamily(AssetHandle handle) const;
        const StringTableData* GetStringTable(AssetHandle handle) const;
        const AudioEffectData* GetAudioEffect(AssetHandle handle) const;
        const ColorLutData* GetColorLut(AssetHandle handle) const;
        const EnvironmentMapData* GetEnvironmentMap(AssetHandle handle) const;
        const PostProcessProfileData* GetPostProcessProfile(AssetHandle handle) const;
        const RenderTextureData* GetRenderTexture(AssetHandle handle) const;
        const ShaderAssetData* GetShader(AssetHandle handle) const;
        const MeshData* GetMesh(AssetHandle handle) const;
        const MaterialData* GetMaterial(AssetHandle handle) const;
        const SkeletonData* GetSkeleton(AssetHandle handle) const;
        const AnimationClipData* GetAnimationClip(AssetHandle handle) const;
        // 오디오 자료를 풀기 전에 부를 곳이다(하나). 오디오 시스템이 프로젝트를 열 때 걸고 닫을 때 null 로 푼다.
        void SetAudioReleaseListener(AudioReleaseCallback callback, void* user);
        // `Decompressed` 오디오를 이 샘플 레이트로 풀어 둔다(0 이면 파일 그대로, D-231). 오디오 시스템이 믹서의 레이트를 건다.
        // 이미 로드된 자료는 바꾸지 않는다 - 다음 로드부터다.
        void SetAudioDecodeSampleRate(UInt32 sampleRate);
        // 파형 그림용 봉우리다(에디터의 미리 듣기). 세 디코드 방식을 다 다룬다 - 디스크 스트리밍이면 파일을 한 번 흘려 읽는다.
        Bool ComputeAudioPeaks(AssetHandle handle, UInt32 buckets, Array<Float>& peaks);

        // 디스크의 최신 상태로 자료만 바꾼다. 핸들과 세대는 그대로다(asset-plan §2.7). 로드돼 있지 않으면 false.
        Bool ReloadInPlace(AssetId id);
        // 로드된 것 전부를 in-place 재로드한다. 감시가 넘쳐 무엇이 바뀌었는지 모를 때 쓴다. 성공한 개수다.
        UInt32 ReloadAllInPlace();
        // 참조 수 0 인 것을 내린다. 내린 개수다. 스프라이트가 먼저 내려가고 그것이 놓은 텍스처가 따라 내려간다.
        UInt32 CollectUnused();
        UInt32 GetLoadedCount() const;

        // **해석 패스.** 컴포넌트의 `xxxId`(`AssetId`) 필드마다 로드해 짝 `xxx`(`AssetHandle`) 필드를 채운다.
        // 빈 아이디와 실패는 핸들을 비운다. 얻은 핸들은 `acquired` 에 쌓인다 - 캔버스를 닫을 때 `ReleaseAll` 로 놓는다.
        // 채운 핸들 수를 돌려준다.
        UInt32 BindComponentAssets(const PropertyTable& table, void* component, Array<AssetHandle>& acquired);
        // 해석 패스가 볼 아이디만 모은다(D-236). 싣지 않고 핸들도 건드리지 않는다. 빈 아이디는 빼고, 이미 `ids` 에 있는 것은 더하지 않는다.
        // 워커 로드가 캔버스를 열기 전에 무엇을 읽을지 알려고 쓴다.
        static void CollectComponentAssetIds(const PropertyTable& table, const void* component, Array<AssetId>& ids);
        void ReleaseAll(Array<AssetHandle>& acquired);

        static AssetType GetHandleType(AssetHandle handle);

    private:
        template <typename TData>
        struct Slot
        {
            TData data;
            AssetId id;
            UInt32 generation = 1;
            UInt32 referenceCount = 0;
            Bool occupied = false;
            // 미룬 로드(D-455): 자료가 아직 없다, 작업으로 내줬다, 몇 번째 요청이다.
            Bool pending = false;
            Bool queued = false;
            UInt32 requestSerial = 0;
        };

        template <typename TData>
        struct Pool
        {
            Array<Slot<TData>> slots;
            Array<UInt32> freeList;
        };

        // 위 8 비트가 타입(256 종류), 아래 24 비트가 슬롯(타입마다 1,600 만)이다(D-322 (2)). 4 비트일 때는 타입이 열여섯에서 찼다.
        static constexpr UInt32 TypeShift = 24;
        static constexpr UInt32 SlotMask = (1u << TypeShift) - 1;

        template <typename TData>
        Slot<TData>* FindSlot(Pool<TData>& pool, AssetHandle handle, AssetType type);
        template <typename TData>
        const Slot<TData>* FindSlot(const Pool<TData>& pool, AssetHandle handle, AssetType type) const;
        template <typename TData>
        AssetHandle Occupy(Pool<TData>& pool, AssetType type, AssetId id, TData&& data);
        template <typename TData>
        void Vacate(Pool<TData>& pool, UInt32 slotIndex);

        Bool ReadTexture(const AssetRecord& record, TextureData& data);
        Bool ReadSpriteOptions(const AssetRecord& record, SpriteImportOptions& options);
        Bool ReadTextureOptions(const AssetRecord& record, TextureImportOptions& options);
        Bool ReadAudio(const AssetRecord& record, AudioData& data);
        Bool ReadFont(const AssetRecord& record, FontData& data);
        // 메타의 네 칸을 읽고 칸마다 Font 를 싣는다. 실패한 칸은 비운다(패밀리는 선다).
        Bool ReadFontFamily(const AssetRecord& record, FontFamilyData& data);
        void ReleaseFamilyFonts(FontFamilyData& data);
        Bool ReadStringTable(const AssetRecord& record, StringTableData& data);
        Bool ReadAudioEffect(const AssetRecord& record, AudioEffectData& data);
        Bool ReadColorLut(const AssetRecord& record, ColorLutData& data);
        Bool ReadEnvironmentMap(const AssetRecord& record, EnvironmentMapData& data);
        Bool ReadPostProcessProfile(const AssetRecord& record, PostProcessProfileData& data);
        Bool ReadRenderTexture(const AssetRecord& record, RenderTextureData& data);
        Bool ReadShader(const AssetRecord& record, ShaderAssetData& data);
        // 모델의 하위 메시 하나를 읽는다. 같은 모델의 메시를 연달아 읽는 일이 흔해 마지막으로 읽은 모델 하나를 들고 있는다.
        Bool ReadMesh(const AssetRecord& record, MeshData& data);
        // 재질 하나를 읽는다: 빌드가 옮겨 둔 것(`CookedMaterial`), 모델의 하위 Material(모델을 읽어 옮김), `.jmat` 파일 차례다.
        Bool ReadMaterial(const AssetRecord& record, MaterialData& data);
        // 모델의 하위 뼈대·애니메이션을 읽는다(D-456). 주인 모델을 읽어 옮긴다.
        Bool ReadSkeleton(const AssetRecord& record, SkeletonData& data);
        Bool ReadAnimationClip(const AssetRecord& record, AnimationClipData& data);
        // 모델의 내장 그림 하나를 읽는다(model-import-plan 5 단계). 바이트는 모델 안에 있고 디코드는 그림 파일과 같은 이미지 디코더다.
        Bool ReadEmbeddedTexture(const AssetRecord& record, const AssetRecord& model, TextureData& data);
        // **같은 그림이 이미 실렸으면 그 픽셀을 옮겨 쓴다**(material-plan 5 단계). 모델을 다시 읽거나 블롭을 풀지 않는다. 열쇠가 0 이거나 없으면 false.
        Bool CopySharedImage(const AssetRecord& record, TextureData& data) const;
        // 빌드가 구운 픽셀을 든 레코드다 - 제 것이 없으면 같은 그림 열쇠의 다른 레코드(빌드는 같은 그림을 한 번만 굽는다). 없으면 nullptr.
        const AssetRecord* CookedImageOf(const AssetRecord& record) const;
        // 하위 에셋의 주인 모델을 읽어 들고 있는다(메시·내장 그림이 함께 쓴다). 실패하면 nullptr.
        const ModelData* DecodeOwnerModel(const AssetRecord& model);
        // 하위 에셋 레코드의 주인이 모델이면 그 레코드, 아니면 nullptr.
        const AssetRecord* OwnerModelOf(const AssetRecord& record) const;
        // 곁 파일(`.gltf` 의 `.bin`, OBJ 의 `.mtl`)은 에셋이 아니라 레지스트리에 없다 - 에셋 폴더에서 바로 읽는다. 패키지에는 곁 파일이 없다 - 빌드가 메시를 꺼내 두므로(`CookedMesh`) 게임은 여기에 오지 않는다.
        Bool ReadLooseFile(std::string_view relativePath, Array<std::byte>& out) const;
        AssetId m_decodedModelId;
        ModelData m_decodedModel;
        void NotifyAudioRelease(UInt32 slotIndex);
        // 메타를 한 번만 파싱한다. 이미지의 Texture 와 Sprite 는 같은 파일이라 주인(Texture) 아이디로 캐시한다.
        // `ReloadInPlace` 가 그 자리를 비워 다음 읽기가 디스크를 본다 - 로드되지 않은 에셋의 옵션을 고쳐도 다음 로드가
        // 새 옵션으로 시작한다.
        Bool ReadMeta(const AssetRecord& record, AssetMetaFile& meta);
        // 모델 메타에서 그 하위 에셋 항목의 소켓(D-460)과, `masks` 가 있으면 뼈 마스크(D-464)를 읽는다. 메타가 읽히지 않거나 항목이 없으면 비운다.
        void ReadSubAssetSockets(const AssetRecord& record, Array<ModelSocket>& sockets, Array<ModelBoneMask>* masks = nullptr,
            Array<ModelBoneMapping>* boneMap = nullptr);
        // 클립의 트랙이 가장 많이 닿는 같은 모델의 뼈대다(D-468). 하나도 닿지 않으면 빈 아이디다. `decoded` 가 있으면 그 뼈대를, 없으면 패키지의 쿡된 뼈대를 본다.
        AssetId FindClipSkeleton(const AssetRecord& clip, const AssetMetaFile& meta, const ModelData* decoded, const ModelAnimation& animation);
        void ForgetMeta(AssetId id);
        Table<AssetId, AssetMetaFile> m_metaCache;
        Bool BuildSprite(const AssetRecord& record, SpriteData& data);
        // 미룰 수 있으면 빈 자리를 잡아 `handle` 에 준다(D-455).
        Bool TryDeferLoad(const AssetRecord& record, AssetHandle& handle);
        // 미룬 텍스처 자리를 그 자리에서 채운다 - 스프라이트가 크기를 알아야 프레임을 짓는다.
        void FinishPendingTextureNow(AssetHandle handle);
        // 미룬 자리들에 디코드한 것을 채운다.
        void AdoptDeferred(AssetDecodeJob& job);
        template <typename TData>
        Slot<TData>* FindPendingTarget(Pool<TData>& pool, AssetType type, const AssetDecodeJob::Target& target);
        Bool m_deferDecode = false;
        UInt32 m_bindSerial = 1;
        String MetaPathOf(const AssetRecord& record) const;
        String SourcePathOf(const AssetRecord& record) const;

        IPlatform* m_platform = nullptr;
        LooseAssetSource m_looseSource;
        const IAssetSource* m_source = nullptr;
        TextureFilter m_defaultTextureFilter = TextureFilter::Nearest;
        Array<AssetId> m_projectFonts;
        UInt32 m_projectFontsRevision = 0;
        const AssetRegistry* m_registry = nullptr;
        String m_assetRoot;
        Pool<TextureData> m_textures;
        Pool<SpriteData> m_sprites;
        Pool<AudioData> m_audio;
        Pool<FontData> m_fonts;
        Pool<FontFamilyData> m_fontFamilies;
        Pool<StringTableData> m_stringTables;
        Pool<AudioEffectData> m_audioEffects;
        Pool<ColorLutData> m_colorLuts;
        Pool<EnvironmentMapData> m_environmentMaps;
        Pool<PostProcessProfileData> m_postProcessProfiles;
        Pool<RenderTextureData> m_renderTextures;
        Pool<ShaderAssetData> m_shaders;
        Pool<MeshData> m_meshes;
        Pool<MaterialData> m_materials;
        Pool<SkeletonData> m_skeletons;
        Pool<AnimationClipData> m_animationClips;
        AudioReleaseCallback m_audioRelease = nullptr;
        UInt32 m_audioDecodeSampleRate = 0;
        void* m_audioReleaseUser = nullptr;
        Table<AssetId, AssetHandle> m_loaded;
    };
}
