# 신규 리포를 기존 엔진 구조에 맞추기 — TODO

폐기된 World/ECS 단계 기록은 [canvas-world-foundation.md](./canvas-world-foundation.md)에 남아 있다.
이 문서는 현재 설계나 작업 지시가 아니다.
현재 계약은 [docs/ProjectRule.md](../docs/ProjectRule.md), 변경 근거는 아래 Decisions다.

**현재 작업은 `main` 단일 브랜치·단일 워크트리에서 순차 진행한다.** 아래 문서는 과거 워크트리
분할 당시의 담당 범위와 설계 근거를 보존한 기록이며, 현재 브랜치·병합 지시로 사용하지 않는다:

- [worktree-plan.md](./worktree-plan.md) — 5개 워크트리의 분기·병합 규칙
- [worktree-build.md](./worktree-build.md) — **W-build** · 빌드 구성과 2D/3D 배타 (Stage E)
- [worktree-platform.md](./worktree-platform.md) — **W-platform** · Platform/RHI/Graphics/Asset (D2·D3·C6·H4 API)
- [worktree-framework.md](./worktree-framework.md) — **W-framework** · Framework2D/3D + 시스템 (B5·B11·C4·C5-system·D1·D5)
- [worktree-ref.md](./worktree-ref.md) — **W-ref** · SafePtr 이식 + `Ref<T>` + `GameObjectHandle` + Canvas 구현 (F·G)
- [worktree-host.md](./worktree-host.md) — **W-host** · 컨텍스트 + 스크립트 로더 + 프렐류드 (D4·H)

이 파일의 Decisions는 결정 이력이고, 체크리스트와 진행 상태는 현재 코드·테스트와 대조해야 한다.
과거 작업 문서의 본문과 Decisions가 충돌하면 Decisions를 따르되, `ProjectRule.md`도 같은 변경에서
동기화한다.

**현재 진행 중인 작업 계획은 [structural-refactor-plan.md](./structural-refactor-plan.md)다.**
2026-09-12 전체 구조 검토에서 확정한 방향(D-42~D-55)의 근거·성능 계약·단계 순서·완료 조건이 거기 있다.

## 남은 일 - 공용

> 차원별 남은 일은 [todo-2d.md](./todo-2d.md) 와 [todo-3d.md](./todo-3d.md) 에 있다(D-116). 여기는 두 차원이 함께 쓰는
> 엔진·에디터·빌드의 것만 적는다.
>
> **구현을 마친 항목은 지우지 않고 취소선으로 긋는다**(D-204). 끝에 언제(날짜·커밋)와 어디서(파일·함수) 고쳤는지 붙인다.
> 예: `- ~~[진행 예정] 툴팁 딜레이. ...~~ → 완료 2026-09-27 · abc1234 · Widget/Common.cpp HoveredTooltip`
> 세 문서(`todo.md`·`todo-2d.md`·`todo-3d.md`)가 모두 이렇게 한다.

- `[수정·독립 재검증 완료]` **ImGui 내장 코드 편집기 독립 시험.** 삭제 충돌 수정 패치의 10개 회귀·실제 키보드 삭제/Undo/Redo와 한국어 IME·탭/도킹·JBroScript 진단 위치 3항목이 통과했다. [독립 검증 기록](./imgui-code-editor-spike.md). 후속 엔진 통합은 아래 별도 항목이다.

- ~~`[구현·검증 중]` **엔진 내장 코드 편집기 전용 도크·파일 탭·기존 JBroScript LSP를 연결한다.**~~ → 요청 기능 구현·Runtime 검증 완료 2026-10-15 · `fc592bd6` (D-335).
  `CodeEditorPanel::{Open,Save,OnDraw}`, `Widget::CodeEditor::{SetAnalysis,Undo,Redo}`, `Code::LanguageClient::{Start,Poll}`, `EditorApplication::OpenInScriptEditor`.
  실제 탭·한국어 진단/해제·IME·저장/재불러오기·단일 Undo/Redo·전체 삭제/복구·재연결, 최종 vendor 패치와 관련 10개·긴 회귀 5개를 확인했다. 최종 Debug/Release 전체 빌드와 CodeEditor 시험도 종료 코드 0이다. [통합 기록·검증 범위](./imgui-code-editor-integration.md).

- `[구현·해당 검증·기록 완료]` **코드 편집 보조와 기존 공용 UI 규칙 준수를 확인한다.** (2026-10-15 후속; Updates D-336)
  줄 번호 전체 강조/줄 선택·드래그, 타입 툴팁, 요약 이름만 선택·동일 문서 실제 사용 위치 강조, 공통 6개 편집 행동과 키 재매핑·입력란 보호, 호출 UI 스타일/공통 팝업 수명을 연결했다. 실제 속성 Enter/이탈/단일 Undo와 디버그 설치·중단·줄 해석·계속/종료 화면도 추가 확인했다.
  감사 전 22개 회귀·화면 확인과 별도로, 기존 §11 감사 결함 5건과 첫 분석 소실·진단 범위·빠른 문서 전환 포커스·빈 초기값 검증을 수정했다. 최신 양 구성 전체 빌드와 `ScriptSummaryIntegration`·`SourceDebugger`·`EditorWidget`·`EditorGuideFocus`를 포함한 각 24개 회귀, 장기 `EditorApplication` 1개(Debug 410.2초·Release 394.1초), 구성별 25개는 종료 코드 0·skip/시험 실패 표시 없음이다. Release는 마지막 CLI 번역 키 시험 변경 뒤 시험 대상만 추가 빌드했다(Debug 전체 빌드에는 포함). 요청 기능·감사 수정의 해당 검증을 마쳤고 `c9554f9d` 뒤 후속 코드는 `af60d387`로 로컬 커밋했으며 검증 기록을 함께 갱신했다. 실제 Claude CLI 검토는 사용량 제한으로 최종 판정이 없으며 추가 호출은 사용자 금지 사항이다. 전체 공통 UI 무결함이나 감사 수정 뒤 새 화면 확인을 주장하지 않으며 메인 소스 수정·병합·원격 푸시·기존 에디터 교체 없이 기존 창과 별도 작업을 보존했다. [후속 범위·증거](./script-summary-debugger.md#2026-10-15-후속-편집-보조와-공통-ui).

- ~~`[구현·검증 중]` **스크립트 요약 패널·속성/초기값 편집과 기본 중단점을 내장 코드 편집기에 연결한다.**~~ → 최초 범위 구현·검증 완료 2026-10-15 · 언어 `34711c84`·에디터 `095e5bf9` · `ScriptSummaryPanel`·`SourceDebugger` (D-336).
  Debug/Release 전체 솔루션 빌드·관련 21개 suite가 양 구성에서 종료 코드 0·skip 없이 통과했다. 마지막 입력란 이탈/선택 위치 수정 뒤 전체 빌드·UI 관련 5개 suite도 양 구성에서 통과했다. 실제 첫 콜백 중단·불일치/재빌드·끊김/충돌 정리와 중첩 DLL 결과 30을 확인했고 독립 의도/후속 구성 검토는 PASS다.
  목록·선택 상세·소스 편집 UI를 확인했다. 설치 완료·현재 중단 줄 화면의 당시 미확인 상태는 후속의 실제 화면/로그 교차 확인으로 갱신했다. 이 21개/추가 5개 결과를 현행 후속 검증으로 확대하지 않는다. [계약·검증 기록](./script-summary-debugger.md).

- `[구현 중]` **JBroScript 단일 `ref`·엔진 로그 연동·C++ 이미터를 두 단계로 완수한다.** (D-317)
  단계마다 사용자 시나리오 적대적 테스트와 아키텍처 코드 검토를 마친다.
  현재 문법·분석·편집기 예시를 전환 중이며 로그 전달·이미터·실제 콜백 검사는 남아 있다.
  [두 단계 계획](./jbroscript-ref-log-plan.md)의 확인 상태를 따른다.

- ~~`[구현·검증 중]` **JBroScript 독립 언어 서버와 공용·2D 언어 기능.**~~ → 완료 2026-10-14 · `a574fe64` · `db25f8ae` (D-316)
  파서·의미 분석·API 카탈로그·`JBroc --lsp`의 구현과 정식 시험은 추가했다. 최종 Debug/Release 검증은
  [jbroscript-language-server-plan.md](./jbroscript-language-server-plan.md) §7에 기록한다.
  첫 독립 검토의 세 결함과 후속 break/continue·여러 반복과 while 조건 재평가의 null 흐름 검사·
  클래스/생성자·override 연결 이름 변경을 고쳤다. 최신 재빌드·주요 7개 suite·실제 LSP 34개 시험은
  Debug/Release 모두 통과했다. 활성 파서·편집기 문법 시험의 옛 저장형 `ref` 예시도 nullable `?`로 교체하고 재검증했다.
  독립 검토가 승인 범위와 산출물의 일치를 확인했다. 검토자가 직접 문법 단언 154개·스냅숏과
  Debug/Release의 실제 LSP 시험 각 34개·관련 C++ 시험 각 7개 suite를 다시 통과시켰다.
  C++ 이미터·게임 실행·에디터/엔진 LSP 클라이언트·3D Framework는 이 항목에 포함하지 않는다.

- ~~`[연결 예정]` **JBro Script Editor의 `.jscript` 파일을 `JBroc --lsp`에 연결해 진단을 표시한다.**~~
  → 개발 편집기 연결 완료 2026-10-14 · `b35d370e` · `6b21b5c5`.
  `jbro-languages`가 프로젝트별 서버를 시작하고 저장하지 않은 파일의 문법·의미 분석 진단을 Problems에 전달한다.
  Code-OSS 확장 호스트에서 `JBC2001`·`JBC3007` 표시와 수정 후 해제·자동완성을 확인했다.
  격리 프로필의 실제 개발 창에서도 두 오류의 밑줄과 Problems 목록을 화면으로 확인했다.
  Debug/Release의 실제 서버 프로세스 시험 각 35개와 관련 C++ 7개 suite가 통과했다.
  [연결·검증 기록](./jbroscript-language-server-plan.md#8-2026-10-14-편집기-연결)과
  [실행 방법](../source/JBroScriptEditor/README.md#jbroscript-편집-진단)을 따른다.
  C++ 이미터·C++ 빌드 로그·게임 실행, 엔진 ImGui 패널의 LSP 클라이언트, 설치본은 남아 있다.

- `[열림]` **C++ 스크립트의 Release 호스트/Debug DLL 구성과 공유 NameTable 항목 배치를 맞춘다.** (2026-10-14 발견)
  `EditorApplication.cpp:2846`은 호스트 구성과 무관하게 스크립트를 Debug로 빌드하고,
  `ScriptBuildTests.cpp:397,476`도 Debug DLL을 요구한다. Release의 기존 `ScriptBuild` 시험은
  `the first build has only its speed`에서 실패했다. 새 언어서버 모듈을 링크하지 않는 LoaderProbe에서도
  Release 호스트/Debug DLL은 `Speed` 이름을 찾지 못하고, Release DLL로 바꾸면 찾고 종료 0이었다.
  `String`의 실측 크기는 Debug 40/Release 32바이트, Key+String 항목은 48/40바이트다(`NameTable` 본체는 양쪽 48바이트).
  근거는 [언어 서버 검증 기록](./jbroscript-language-server-plan.md#7-검증과-남은-범위)과
  `F:/AI/builds/jbroscript-language-server/inspect-release-regression/{LoaderProbe.cpp,loader-Debug.log,loader-Release.log,layout-results.log}`.
  기준 커밋의 TestMain·Compiler와 새 분석/포맷/server/catalog를 제외한 별도 binary에서도 같은 검사 실패를 확인했다
  (`baseline-link-inputs.txt`·`out/JBroTestsBaseline.map`·`full-baseline-scriptbuild.log`). 전체 엔진 시험 결과는 아니다.
  구성 선택과 공유 이름 표의 수정은 별도 엔진 작업에서 정한다. 이번 서버 범위에서 제품 소스를 고치지 않았으며
  Release `ScriptBuild`·`ScriptHotReload` 회귀 완료 여부도 후속으로 확인한다.

- `[일부 구현]` **C++ 스크립트 편집기의 JBroEngine 확장·개발 도구 연동·Code-OSS 레이아웃.** (2026-10-13, D-310)
  사용자가 코사원에게 맡긴 범위다. 현재 상태·남은 일·작업 순서는 [script-editor-integration-plan.md](./script-editor-integration-plan.md)에 둔다.
  C++ 언어 서비스·디버거의 선택은 이 범위 확인만으로 확정되지 않았다. 기본 화면 항목의 후속 결정은 D-311이다.
  - **2026-10-14: GitHub 로그인 연동 코드 구현.** `extensions/jbro-engine`의 로그인·계정 관리 명령, 계정 상태,
    `scripts/upstream-launch.cmd`의 두 JBro 확장 자동 로딩·격리 프로필 지정. Node 검사 9개·번역·실제 확장 호스트 검사 통과(종료 0).
    실제 계정 인증은 사용자 요청으로 유보했고, Git 원격 인증·Git/도구 실제 조작은 열려 있다. 이 시점의 GUI 검증과 후속 화면 검증은 계획 §9·§10.6에서 구분한다.
    A·E 전체 완료가 아니며 후속 상태·실행 중 문제는 [계획 §9](./script-editor-integration-plan.md#9-2026-10-14-후속-진행--github-로그인-연동-코드)에 있다. JBro 설치본은 아직 없다.
  - ~~**2026-10-14: 기본 화면 변경.** Activity Bar·File/Edit/... 메뉴를 치우고 `프로젝트·Git·빌드·실행·오류/로그`를 기본으로 드러낸다(D-311).~~
    → 이번 화면 범위 구현·검증 완료 2026-10-14 · 미커밋 · `source/JBroScriptEditor/patches/0004-jbro-layout.patch`·`source/JBroScriptEditor/extensions/jbro-engine`.
    본체 변환·최종 타입 검사·실제 확장 호스트·격리 프로필의 renderer 검사 종료 0, 같은 패널 상태의 화면 비교·700px 창 확인.
    한국어 도구막대 표시·번역 검사도 통과했다(D-312). [계획 §10·§11](./script-editor-integration-plan.md#10-2026-10-14-후속-계획--기본-화면-변경)에 실패 이력·검증 범위를 기록했다.
    엔진 태스크 실행·미신뢰 폴더 실기·패널 드래그 실기·전체 엔진 빌드·설치본·전체 한국어는 미확인이다. F 전체나 B/C/D 완료로 세지 않는다.
    **후속 교정(D-313): 위 완료는 직접 버튼 구현의 이력이다.** 하위 메뉴 지원이 없던 결과를 메뉴 완료로 사용하지 않는다.
  - ~~**메뉴 우선·ScriptEditorNativeUI 공통 기반.** (2026-10-14, D-313)~~
    상단을 실제 하위 메뉴로 교정하고 Titlebar는 공통 메뉴바를 사용한다. 제품 메뉴·명령·번역은 내장 확장이 기여한다.
    엔진 ImGui `JBroWidget`과 별도 계층이며 자유 도킹·드래그드롭 위젯·로딩 UI는 후속이다.
    → 이번 메뉴 범위 구현·확인 2026-10-14 · 미커밋 · 공통 `jbroUi/menuBar.ts`·`ui.ts`, 내장 확장 `contributes.submenus`·`menus['jbro/title']`.
    본체 타입·NLS 28+2·테마 생성·계정 검사 9개·최종 확장 호스트·실제 다섯 한국어 메뉴/키보드/show*/700px 검사 통과. [계획 §12.5](./script-editor-integration-plan.md#125-최종-메뉴-확인-2026-10-14)에 실패 이력·범위를 둔다.
  - `[일부 확인]` **왼쪽 워크스페이스·JBroEngine 테마 추가.** (2026-10-14, D-314)
    처음 사이드바에는 워크스페이스만 표시한다. Code-OSS TreeView로 읽기 전용 탐색·파일 열기를 제공하고,
    `EditorTheme.h`의 실제 상수에서 생성한 native 테마를 메뉴·트리·코드 영역에 공유한다. 엔진 C++ 팔레트는 수정하지 않는다.
    실제 fixture 작업 폴더의 트리·파일 열기·C++ 구문·배경 `#11151a`·Outline 없음과 새 프로필의 오른쪽 Chat 숨김을 확인했다.
    확장 로딩 전 Explorer가 잠시 보이는 전환은 남는다. [계획 §13.4](./script-editor-integration-plan.md#134-최종-워크스페이스테마-확인과-한계-2026-10-14)에 최종 화면 검증과 초기 전환 한계를 기록한다.
    실제 인증·빌드/실행 태스크·전체 엔진 빌드·설치본·자유 도킹·공통 드래그드롭/로딩 UI·전체 UI 한국어는 미확인/후속이다.
  - ~~**본체 한국어·폴더 아이콘 후속 교정.** (2026-10-14, D-315)~~
    → 이번 확인 범위 구현·검증 2026-10-14 · `jbro-korean`·`0005-korean-dev-localization.patch`·`workspace.cjs`.
    고정 MIT 한국어 팩 95개·개발 대응 22,422개, 본체 변환/타입·팩 JSON/필수 한글 키·실행 출력 일치 검사 통과.
    실제 격리 창의 한국어 패널·문제 없음·제한 모드와 루트/하위 폴더 SVG를 확인했다. [계획 §14](./script-editor-integration-plan.md#14-2026-10-14-후속--본체-한국어폴더-아이콘)에 이전 영어 표시 이력의 후속 결과를 둔다.
    설치본·전 화면 완전 한국어·실제 Git 인증은 미확인이다. 초기 전환·태스크 실기·도킹/드래그드롭/로딩 후속 범위는 유지한다.
- `[일부 구현]` **Visual Studio 없이 스크립트를 개발한다 - 컴파일러는 MSVC 빌드 도구, 디버거는 JBro Script Editor 안에서.** (2026-10-14, D-318)
  사용자가 바란 것: "이 엔진 쓰려고 Visual Studio 까지 깔아야 해?" 가 나오지 않는 것. 마이크로소프트 도구를 뒤에서 쓰는 것은 괜찮다.
  - ~~**빌드 도구 감지와 안내.** MSBuild 만 있으면 빌드 도구로 보던 것을 스크립트 툴셋의 컴파일러까지 보게 하고, 없으면 무엇을 깔지 말한다~~
    → 완료 2026-10-14 · 35e87f37 · `ScriptBuild::FindMSBuildWithToolset`·`LocateMSBuild`, `EditorApplication::BuildScripts`·`PollScriptBuild`(`MSB8036`).
    실제 에디터에서 `vswhere` 를 못 찾게 띄워 알림 글을 화면으로 봤다. 알림을 눌러 브라우저가 열리는 것, SDK 알림, 빌드 도구만 깐 기계의 빌드는 재지 않았다.
  - `[일부 구현]` **에디터 안의 스크립트 디버깅(D-330).** 중단점은 엔진이 받아 그 자리에서 에디터 화면만 그리고, 스크립트 예외는 실행을 멈추고 되돌린다. 실측과 단계는 [script-debug-plan.md](./script-debug-plan.md), 1 단계(스크립트 예외 보호)가 섰다 - 엔진이 스크립트 훅을 부르는 자리는 모두 `ScriptCallGuard::Call` 을 거치고, 에디터가 실행을 멈추고 되돌리며 로그와 알림으로 그 줄을 알린다. 적대적 시나리오 `ScriptFault` 가 지난다. 2 단계(중단점 루프)도 섰다 - 스크립트가 int 3(엔진이 넣은 중단점이나 `__debugbreak`)에 서면 엔진의 VEH 가 받아 그 자리에서 에디터 화면만 그리고, 게임 갱신·소리는 서며 편집은 잠긴다. 일시정지를 풀면 이어 가고 정지하면 그 훅을 끝낸 뒤 되돌린다(§4.2, `ScriptBreak`). 다음은 3 단계(어댑터를 파이프로 잇기).
  - ~~**사용자 시나리오: 에디터를 켜서 스크립트를 쓰고 돌리기까지(D-333).**~~ → 완료 2026-10-15. 처음 쓰는 사용자(A)와 일부러 잘못 쓰는 사용자(B)를 시험 묶음 `UserScenario` 로 세웠고 둘 다 지난다.
    걸은 과정·본 것·고친 것·남은 의문은 [script-user-scenario.md](./script-user-scenario.md). 고친 것: 콘솔 창 없이 뜨는 에디터, 새 프로젝트의 주 카메라, 새 스크립트·빌드 성공·실패 알림, 빌드 중 안내,
    읽기 전용 분류 접기, 이름 칸의 치는 동안 검사와 포커스, 엔진 컴포넌트와 같은 스크립트 이름 막기, Esc 로 팝업 닫기, 모르는 스크립트 경고, `실행` 으로 맞춘 문구, 처음 배치의 앞 탭(아래 칸은 `에셋 브라우저`), 빌드 실패 때 앞에 서는 `빌드 결과` 와 오류가 먼저인 줄 차례.
    main 의 고장도 고쳤다 - `TextLibrary`·`SpriteLibrary` 가 D-322 (2) 뒤에도 슬롯을 28 비트로 잘라 폰트 하나에 1.2 GB 를 잡았다(`TextRender` 437 초 → 11.8 초).
  - ~~**스크립트 SDK 헤더 사본(D-334).**~~ → 완료 2026-10-15. 사용자 스크립트 프로젝트는 `Build/ScriptSdk/<차원>/Include` 의 주석 없는 사본을 include 하고, JBroScript 의 정의로 가기도 그 사본을 연다.
  - `[일부 구현]` **디버그 어댑터가 섰다(D-319). 확장에 붙이는 일은 넘긴다** - 연결 방법·요청·남은 것은 [debug-adapter.md](./debug-adapter.md).
    `source/JBroDebugAdapter`(DAP·DbgEng·데이터 모델·natvis), 스크립트 PDB 를 빌드마다 다른 이름으로(`JBro.GameScript.targets`), `JBroTests` 의 `DebugAdapter` 묶음.
    실제 에디터에서 중단점·스택·natvis 값·한 줄 가기·나가기·일시정지·붙은 채 다시 빌드한 복사본의 중단점·떼기 뒤 에디터 생존을 확인했다.
  - ~~`[진행 예정]` **디버거 - DbgEng 이 스크립트 DLL 을 디버깅할 수 있다는 것까지 쟀다. 다음은 어댑터(DAP)다.**~~ → 위 D-319 로 섰다. 아래는 그 실측 기록이다. VS Code 의 C++ 디버거(`vsdbg`)는 라이선스상
    마이크로소프트 제품 전용이라 싣지 못한다. 2026-10-14 실측(스크래치 프로브, 커밋하지 않았다):
    - **재배포용 DbgEng 은 된다.** NuGet `Microsoft.Debugging.Platform.DbgEng` 20260319.1511.0(Microsoft·WinDbg 소유, 21 MB, `dbgeng`·`dbghelp`·`dbgmodel`·`msdia140`·
      헤더·lib, 엔진 10.0.29547)으로 떠 있는 에디터에 붙어 `NewScript.cpp:19` 소스 줄 중단점에서 멈췄다. 호출 스택이 스크립트 DLL 에서 엔진(`ScriptSystem::OnUpdate`
      → `EngineInstance::TickFrame`)까지 파일·줄과 함께 나오고, 지역 변수(`position`·`this`)와 필드(`follow`)가 보인다. 떼면 에디터는 그대로 돈다.
      라이선스는 Windows SDK 라이선스 링크만 있다 - 함께 실어 배포해도 되는지는 원문을 읽지 않았다.
    - `System32\dbgeng.dll`(10.0.19041)은 확장 DLL 과 `dbghelp.dll` 을 거절했다(`SECURE: File not allowed to be loaded`). 싣는 쪽은 재배포용으로 한다.
    - **라이브러리로 쓰면 `DEBUG_ENGOPT_INITIAL_BREAK` 를 켜야 한다.** 처음에 이것을 빠뜨려 붙어도 띄워도 멈추지 않았고, 환경 문제로 잘못 봤다
      (Win32 `WaitForDebugEvent` 는 같은 기계에서 이벤트를 받았다). 위 "첫 실측" 의 멈춤도 이 때문이었을 가능성이 크다.
    - 스크립트 모듈의 심볼은 지연(deferred)이라 `ld` 로 먼저 불러야 소스 줄 중단점이 풀린다. 에디터가 싣는 이름은 복사본(`GameScript_dll_jbro_<pid>_<세대>`)이다.
    - **붙은 채로 다시 빌드하면 `LNK1201`(PDB 를 못 씀)로 실패하고, 링커가 `GameScript.dll` 까지 지운다.** 디버거가 `GameScript.pdb` 를 쥐고 있기 때문이다.
      `.reload /u <모듈>` 로 심볼을 놓으면 빌드·핫 리로드가 되고, 다음 세대 모듈을 적은 소스 줄 중단점(`` bu `GameScript_dll_jbro_<pid>_2!NewScript.cpp:19` ``)이
      실릴 때 풀려 새 복사본에서 멈췄다. 어댑터가 빌드 시작을 알거나, 엔진이 빌드마다 다른 PDB 이름을 쓰게 해야 한다 - 고르지 않았다. Visual Studio 디버거로는 재지 않았다.
    - `JBro::Float` 같은 값 타입은 숫자가 아니라 구조체로 보인다. `.natvis` 가 있어야 한다(Visual Studio 에도 같다).
    - 실행 중 `SetInterrupt` 로 끼어들기는 10 초 안에 멈추지 않았다(일시정지 버튼에 필요하다). `WaitForEvent` 밖에서 부른 것이 까닭인지 가르지 못했다.
    - 따로 본 것: 끝난 에디터의 DLL 복사본(`GameScript.dll.jbro.<pid>.<n>.dll`)이 `x64/Debug` 에 쌓인다(이번에 11 개). 디버거와는 무관하다.
  - `[열림]` 설치 관리자를 필요한 구성 요소가 골라진 채로 띄우기. 지금은 받는 곳을 연다 - 부트스트래퍼를 받아 `--add` 로 띄우는 길은 깨끗한 기계에서 재야 한다.

- ~~`[진행 예정]` **시간·난수·디버그 드로.** 스크립트 훅이 델타를 인자로 받던 것(§7 위반)을 서비스로 옮기고, 기존 엔진의 `CTime`·`CRandomService`·
  `CDebugDraw2D` 를 다시 설계해 이식한다~~ → 완료 2026-09-27 · 0773d6d·9723b70·e1c3600·d61a086 과 에디터 커밋 · D-242·D-243,
  [time-plan.md](./time-plan.md). 남은 것은 계획서 §4(3D 선의 맨 위 그리기·렌더 보간·디버그 글자·`InputTouchTests` 의 순서 의존). 위키는 D-431 로 없어졌다.

### 에디터 공용 기반 (2026-09-26 요청)

패널과 툴 창(`Tool/SpriteViewerWindow` 등), 앞으로 붙을 외부 에디터가 **각자 만들지 않고 같은 API 를 부르게** 하는 것들이다.
방향은 사용자가 정했고, 새 서비스를 세우기 전에 아래 "정할 것" 을 확인받는다(ProjectRule: 새 서비스는 사용자 확인 뒤).

- ~~`[진행 예정]` **1. 우측 하단 알림(토스트) API.** 에디터 창 우측 하단에 알림을 쌓아 띄우고, 패널·툴·외부 에디터가 한 함수로
  부른다. 지금은 없다 - 사용자에게 알리는 길은 `MessagePopup`·`ConfirmPopup`(막는 팝업)과 `LogPanel`(D-133, 열어야 보임)뿐이다.~~
  → 완료 2026-09-26 · 17d9276·21e7ecf · `EditorNotifications`(`Include/JBro/Editor/EditorNotifications.h`, 큐·시간·애니메이션·끌어서 밀기),
  `Widget::NotificationStack`(`Source/Widget/Notification.cpp`, 그리기), `EditorApplication::GetNotifications`·`BuildEditorUi`(팝업 뒤에 그리고
  누른 것의 할 일을 부름). 정한 값과 실측은 D-219. **아직 부르는 곳이 없다** - 첫 사용처는 4 번 로딩의 실패·취소 알림이다.
- ~~`[진행]` **2. 단축키를 공용 API 로 - 이름 붙은 Action 과 사용자 재매핑.** (D-228)~~ → 완료 2026-09-27 · 아래 두 줄의 커밋.
  - ~~키매핑 설정 화면: `설정` → `에디터 설정` 의 `단축키` 항목, 조합 칸을 누르면 다음 키가 그 조합(Esc 취소·비우기), 잡는 동안 단축키 멈춤,
    줄마다 기본값·모두 기본값으로(묻고), 겹침 표시와 까닭, 이름·무리·저장 이름·조합 글자 검색~~ → 완료 2026-09-27 · 96e6dd0·583761f·11dc8d4 ·
    `Source/Panel/EditorSettingsPanel.cpp`, `EditorShortcutManager::SetSuspended`·`MatchesSearch`, `Widget::SelectableRow`. 정한 것과 실측은 D-230.
    도움말 창(`ShortcutPanel`)은 보기 전용으로 둔다 - 고치는 곳은 에디터 설정 한 곳이다.
  - ~~관리자·에디터별 이름 등록·전역/패널 범위·포커스 우선과 막기·재매핑·기본값 되돌리기·겹침 목록·키 이름 글자·키 잡기·환경설정 파일 저장·
    W/E/R 을 캔버스 뷰 범위로 옮기기·도움말 창이 등록 표를 무리별로 보이기~~ → 완료 2026-09-27 · fbc1a4f·792a006·392595b·f820799 ·
    `EditorShortcutManager`(`Include/JBro/Editor/EditorShortcutManager.h`), `EditorShortcuts::RegisterBuiltins`, `EditorApplication::LoadPreferences`·
    `SavePreferences`·`BuildEditorUi`, `CanvasViewPanel::OnCreate`(`GizmoModeShortcut`), `ShortcutPanel::OnDraw`. 정한 값과 실측은 D-228.
  (아래는 처음 적은 요청과 그때의 상태다.) 각 에디터는 단축키를 **Action 이름으로 등록**하고,
  관리자 하나가 Action → 키 조합 매퍼를 들고 있는다. 사용자는 그 매핑을 고칠 수 있어야 한다: 바꿀 칸에서 키를 누르면 그 키를
  인식해 매핑을 바꾸고, 키 코드의 이름을 보여 준다(Space 를 누르면 `Space`).
  지금 상태(D-132): `EditorShortcuts` 가 고정 `enum class EditorShortcut` 아홉 개와 코드에 박힌 기본 조합을 표 하나로 들고, `ShortcutPanel`
  은 보기만 한다. 등록 API·재매핑·저장이 없다. `Describe` 가 이미 키 이름을 ImGui 에게 물으므로 이름 표시는 그 길을 잇는다.
  정할 것: Action 이름 형식(`editor.save_canvas` 같은 점 구분 문자열인지, 등록 때 한 번만 해시해 매 프레임 문자열 비교를 피하는지),
  사용자 매핑의 저장 위치(에디터 설정 파일, YAML), 충돌한 조합의 처리, 기본값으로 되돌리기, 외부 에디터가 등록한 Action 이 빠졌을 때
  남은 사용자 매핑을 어떻게 둘지.
  **2026-09-26 사용자가 더한 것 - 에디터 전용 단축키 관리자(가칭 `EditorShortcutManager`, 게임 입력 `InputService` 와 별개):**
  - **에디터별 등록**: 에디터(패널·툴·외부 에디터)마다 제 Action 을 등록한다. Action 은 어느 에디터 것인지를 든다.
  - **범위(scope)**: 전역 단축키(어디서든 도는 것 - 저장·실행 취소·재생)와 **그 에디터에 포커스가 있을 때만** 도는 단축키(캔버스 뷰의
    W/E/R 기즈모 같은 것)를 나눈다. 같은 조합이 전역과 포커스 범위에 둘 다 있으면 어느 쪽이 이기는지·막을지(블로킹)를 Action 이나 범위 단위로
    정할 수 있고, **충돌 목록을 볼 수 있다**(설정 화면에서 겹치는 조합을 표시).
  - **도움말**: 에디터 도움말 란(지금의 `ShortcutPanel` 자리)이 등록된 Action 을 에디터별로 보여 준다 - 손으로 적은 목록이 아니라 등록 표에서 나온다.
  - **전체 키매핑 설정**: 한 화면에서 모든 에디터의 Action 을 보고 바꾼다(위의 키 누르기 재매핑·키 이름 표시).
  - 지금 흩어진 자리(2026-09-26 확인): 표 밖에서 키를 직접 읽는 곳이 있다 - `Widget/Gizmo.cpp` 의 W/E/R(`ImGui::IsKeyPressed`)은 표에 없어 도움말에도
    안 나오고 바꿀 수도 없다. 이 항목이 서면 표로 옮긴다. `Widget/FilterCombo.cpp` 의 Enter 는 칸 안의 편집 키라 단축키가 아니다(옮기지 않음).
  - 정할 것: 포커스 범위의 단위(패널 창 하나인지, 에디터 묶음인지), 중첩 창(팝업·도킹된 창)에서 포커스를 누구로 볼지, 기본 우선순위(포커스 > 전역이
    일반적 - VSCode·언리얼이 이렇다), 블로킹 기본값, 재생 중 시뮬레이션 뷰 포커스(D-214 는 재생 제어만 통과시킨다)와의 관계.
- ~~`[진행 예정]` **3. 모든 툴팁 호버에 딜레이.** 지금 `Widget::HoveredTooltip`(`Widget/Common.cpp`)은 `ImGui::IsItemHovered(flags)` 뒤에
  곧바로 `SetTooltip` 이라 마우스가 지나가기만 해도 뜬다. 공용 위젯 한 곳에서 딜레이를 걸고(ImGui 의 `ImGuiHoveredFlags_DelayNormal`
  같은 플래그 또는 자체 값), `FieldLabel`·`IconButton`·`StatusBadge`·`ActionButton`·`FilterCombo::DisabledTooltip`·메뉴 항목의 잠긴 까닭
  (D-181)까지 **툴팁을 띄우는 모든 길이 그 한 곳을 거치는지** 확인한다. 패널이 `ImGui::SetTooltip` 을 직접 부르는 자리가 없어야 한다.~~
  → 완료 2026-10-06 · D-281 · `Widget::HoveredTooltip`(`Widget/Common.cpp`)·`EditorTheme::ApplyLayout`, 테스트 `Tests/EditorWidgetTests.cpp`
  (`TestATooltipWaitsForTheMouseToRest`).
- ~~`[진행 예정]` **4. 로딩은 비동기 - 로딩 관리자가 스레드를 들고 로드 태스크를 등록받는다**(D-208). 툴마다 로딩 연출을 따로 만들지 않는다.~~
  → 완료 2026-09-27 · 044238d·e05f526·df69f52 · 에셋 `AssetSystem::PrepareDecode`·`DecodeAssetFile`·`AdoptDecoded`(`JBroAsset/Source/Asset.cpp`),
  로드 묶음 `SubmitAssetLoad`(`JBroHost/Source/AssetLoad.cpp`), 에디터 `LoadCanvasAsync`·`CompleteCanvasLoad`·`CancelCanvasLoad`(`EditorApplication.cpp`),
  위젯 `Widget::TaskProgress`·`SummarizeTaskGroup`(`Widget/TaskProgress.cpp`), 테스트 `Tests/EditorLoadingTests.cpp`·`AssetSystemTests.cpp`. 정한 것과 실측은 D-236.
  아래는 착수 전의 기록이다.
  - **로딩은 무조건 비동기다.** 로딩 관리자(이름 미정) 하나가 워커 스레드를 소유하고, 패널·툴·외부 에디터는 **로드 태스크를 등록**만 한다.
    메인 스레드에서 디스크를 읽거나 디코드하며 멈추는 로딩을 새로 만들지 않는다.
  - **워커는 여러 개다.** 관리자가 워커 풀을 소유하고 수는 설정으로 정한다(기존 엔진 `TaskManagerDesc::WorkerCount` 처럼 0 이면 코어 수에서 정함).
  - **진행률은 하위 작업 수로 센다.** 태스크를 만들 때 `numSubTasks`(기본 1)를 받는다 - 기본은 `0/1`, 리소스 40 개를 읽는 태스크는 40 을 넣어 `0/40`
    에서 시작한다. **등록하는 쪽이 몇 개인지 미리 알아야 한다.** 워커는 하위 작업 하나를 끝낼 때마다 태스크의 원자 `uint32` 카운터
    `succeededSubTasks` 를 올린다. 메인 스레드는 그 값을 읽기만 해 현황표를 그린다.
    이 설계는 기존 엔진이 겪은 문제를 피한다: `CTaskGroup::AllCompletedCallback` 은 큐에 넣는 도중 빠른 태스크가 먼저 끝나면 일찍 불려서,
    `ProjectManager.cpp` 가 총 개수를 미리 세고 자기 카운터로 마지막을 판정해야 했다. 총 개수를 등록 때 받으면 그 우회가 필요 없다.
  - **결과와 콜백.** 태스크는 끝나면 결과 값을 돌려주고, 등록한 쪽의 콜백이 **메인 스레드에서** 그 결과를 받는다(기존 엔진 `EndCallback` 도
    `PostMainThreadTask` 로 메인에서 불렸다). 결과는 열거형 하나가 아니라 구조체로 한다: 상태(`Succeeded`·`Failed`·`Canceled`)와 상세 실패 사유
    (어느 하위 작업이 왜 실패했는지 - 예: 어느 파일을 못 읽었는지). 하위 작업 일부만 실패하는 경우를 위해 원자 `failedSubTasks` 도 둔다.
  - **이름**(기존 엔진 `Core/Task` 를 따르고 접두사 `C`·`E` 만 뗀다): `TaskManager`(관리자)·`TaskGroup`(패널이 등록하는 묶음, 앞서 "로드 컨텍스트"
    라 부른 것)·`Task`·`TaskState`(`Pending`·`Running`·`Completed`·`Failed`·`Canceled`)·`TaskManagerDesc`. 기존에 없던 것은 제안이다:
    결과 구조체 `TaskResult`, 묶음의 순서 모드 `TaskGroupOrder`(`Parallel`·`Sequential`), 공용 그리기 `Widget::TaskGroupProgress(group)`·
    `Widget::TaskTable()`. 기존 엔진은 프로젝트 로딩(`RenderProjectLoadingPopup`)과 빌드 진행(`RenderBuildProgressPopup`)을 **화면마다 따로**
    그렸다 - 이 항목이 없애려는 바로 그 모양이라 이름을 잇지 않는다.
  - **실패 알림**(2026-09-26 확정): 실패와 취소는 1 번 알림으로 우측 하단에 띄우고 같은 내용을 로그에도 남긴다. 성공은 기본으로 띄우지 않고,
    태스크가 원할 때만 띄운다 - 캔버스를 열 때마다 "완료" 가 쌓이면 알림이 소음이 된다. 알림을 누르면 현황표나 로그의 그 줄로 간다.
  - **순서**(2026-09-26 확정: **묶음 단위만**). 한 `TaskGroup` 안의 태스크를 **순서대로**(앞 태스크가 끝나야 다음) 돌릴지 **병렬로** 돌릴지 묶음을
    만들 때 고른다. 태스크 사이의 개별 의존은 두지 않는다 - 그것은 개발자가 묶음을 나누거나 콜백에서 다음 묶음을 등록해 조정한다.
    기존 엔진 `Core/Task` 에는 이 설정이 없었다 - `CTaskManager` 는 큐 하나를 워커들이 꺼내 가는 병렬뿐이고, `ProjectManager` 는 에셋 로드와
    스크립트 빌드를 병렬로 넣은 뒤 자기 카운터로 끝을 기다렸다. 새 엔진에는 태스크 관리자가 아직 없다.
  - **`TaskGroup` 과 현황표.** 패널·툴이 태스크 묶음을 `TaskGroup` 으로 등록하고, 관리자는 등록된 묶음을 모두 안다.
    현황표는 공용 그리기 하나로 그린다(`Widget::TaskGroupProgress(group)` 은 한 묶음, `Widget::TaskTable()` 은 모든 묶음). 태스크마다 이름·상태(대기·진행·
    완료·실패·취소)·`succeeded/num` 을 보인다. 툴 안의 로딩도 이 그리기를 불러 모양이 같아진다.
    자리 나누기(제안): 태스크를 돌리는 관리자는 UI 를 모르는 엔진 쪽에 두고(게임의 캔버스 비동기 로드도 쓸 수 있게), 그리기는 에디터
    위젯 계층(`JBro::Widget`)에 둔다 - 패널이 ImGui 를 직접 부르지 않는다는 규칙과 맞는다.
    기존 엔진 `RootDockWindow.cpp` 가 태스크 목록 앞에 스피너를 그렸다(완료는 초록, 미완료는 빨강) - 구현 전에 그 화면을 먼저 읽는다.
    지금 새 엔진에는 `Widget::LoadingSpinner` 그리기 함수만 있다.
  - **스레드 계약.** 워커 본문은 `SafePtr`·`OwnerPtr` 를 만들지도 복사하지도 파괴하지도 않는다. 사용자가 잠금을 걸어 쓰는 방식이 아니다:
    `SafePtr.h` 머리 주석과 ProjectRule 이 "메인 스레드 전용" 이라 하고, 제어 블록 카운트가 일부러 비원자라 람다 캡처가 워커에서 소멸하기만 해도
    카운트가 경쟁한다 - 잠금으로 감쌀 자리가 없다. 워커에는 값·raw 포인터를 넘기고, 대상 수명은 등록한 쪽이 태스크가 끝날 때까지 보장한다.
    풀에 넣거나 `Ref<T>` 를 만지는 마무리는 메인 스레드의 콜백이 한다. 구현자가 이것만 지키면 된다.
    아래 `[열림]` 캔버스 비동기 로드와 같은 풀을 쓴다 - 따로 세우지 않는다.
  - 태스크를 돌리는 쪽은 엔진과 에디터가 함께 쓰는 `TaskManager` 다 - 아래 "그 밖의 공용" 의 `JBroTask` 항목(D-209). 이 항목(4 번)은
    그 위에 서는 에디터 쪽(현황표 그리기·알림 연결)이다. `JBroTask` 는 2026-09-26 에 섰다(D-212) - 에디터는
    `EngineInstance::GetTaskManager()` 로 받는다. 결과의 상태는 따로 `Succeeded` 를 두지 않고 `TaskState::Completed` 를 쓴다.
  - **2026-09-27 확정**(D-217):
    - **순서: 1 번 알림을 먼저 세우고** 4 번이 그것을 부른다. 실패·취소 알림이 1 번 없이 서지 않는다.
    - **첫 사용처: 프로젝트 열기의 에셋 로드**(기존 엔진 `ProjectManager` 의 `ProjectLoad` 자리). 지금 에디터 로드는 모두 메인 스레드 동기다.
      D-212 가 열어 둔 "프로젝트를 닫을 때 묶음을 거둘지" 도 이때 정한다 - 닫기 전에 그 묶음을 `RequestCancel` 하고 `Wait` 한다.
    - **이름은 로컬라이징 키로 받는다.** `TaskGroup`·`Task` 이름에 키를 넘기고 그리는 쪽이 번역한다. 엔진 쪽 묶음(텍스트 미리 채우기)도 키를 넘긴다.
    - **현황은 로딩 바 아래에 태스크 목록으로 보인다**(별도 패널을 먼저 두지 않는다).
  - **그리기 모양**(제안 - 사용자가 `RenderProgressBar`·`RenderProgressCircle` + `useStatusBoard` 를 물었고 권장안으로 적는다):
    그리기는 `TaskManager` 가 아니라 **에디터 위젯 계층**에 둔다. `JBroTask` 는 Tier E 커널이라 ImGui 를 모르고, 게임 빌드에는 ImGui 가 없다.
    위젯 계층의 빌더 관례(`IconButton(...).Tooltip().Size()`)를 따라 하나의 위젯이 모양과 목록을 고른다:
    `Widget::TaskProgress(groupId).Bar()`(기본) / `.Circle()`, `.TaskList()`(말씀하신 `useStatusBoard` - 바나 원 아래에 태스크마다 이름·상태·
    `succeeded/num` 을 늘어놓음), `.Size(...)`. 받는 것은 `TaskGroupId` 이고 그릴 때마다 `FindGroup` 으로 찾는다(D-212: 포인터는 다음 `Update` 전까지만 유효).
    끝나 지워진 묶음이면 아무것도 그리지 않는다. 기존 엔진의 스피너(완료 초록·미완료 빨강)는 목록 줄 머리 표시로 잇는다.
  - ~~정할 것: 취소(10 번)를 하위 작업 사이에서 확인하는 방식.~~ → 2026-09-27 사용자 확정: **사람이 누르는 취소는 두지 않는다.**
    에디터에서 로드를 멈춰야 할 까닭이 없다. 취소는 코드만 한다 - 프로젝트를 닫거나 다른 프로젝트를 열기 전에 그 로드 묶음을 `RequestCancel` 하고
    `Wait` 한다(워커가 이미 내린 에셋을 읽지 않게). 로드 태스크는 하위 작업(파일 하나) 사이마다 `IsCancelRequested` 를 본다.
  - 진행 중인 로드는 13 번 상태 표시줄에 접혀 내려앉는다(아래 13 번).

아래 5~14 는 2026-09-26 에 네 항목을 두고 더 필요한 것을 제안했고 사용자가 모두 넣기로 한 것이다.

- ~~`[진행]` **5. 외부 에디터 등록 API.**~~ → 완료 2026-10-06 · cd8d090c·1c02f74b·82a5cc77 · 에디터 리플렉션(D-284, [editor-reflection-plan.md](./editor-reflection-plan.md))으로 바뀌었다:
  패널 종류 표와 행동 표가 시작할 때 모든 것을 들고, 패널은 고유·비고유로 나뉜다. 1 단계(패널 종류 표)와 2 단계(행동 표, 8 번의 남은 것 포함)가 섰다.
  아래는 처음 적은 것이다.
  외부 에디터가 창·메뉴 항목·단축키 Action(2 번)·설정 항목(6 번)을 한 입구로 등록한다. 1~4 번의
  "외부 에디터가 부른다" 가 이 입구를 전제로 한다. 지금 툴 창은 `Tool/SpriteViewerWindow` 하나이고 `EditorApplication` 이 직접 만든다.
  정할 것: 등록 시점(에디터 시작 때 한 번인지, 나중에 붙고 떨어질 수 있는지), 외부 에디터가 DLL 인지 정적 링크인지(DLL 경계 규칙).
- `[진행 예정]` **6. 에디터 환경설정 저장소.** 단축키 사용자 매핑(2 번)·툴팁 딜레이 값(3 번)·언어·테마·알림 표시 시간(1 번)을 한곳에 둔다.
  지금은 없고, 도킹 레이아웃만 `EditorApplication.cpp` 가 따로 읽고 쓴다(`LoadIniSettingsFromDisk`·`SaveIniSettingsToDisk`).
  정할 것: 저장 위치(사용자별인지 프로젝트별인지, 둘 다인지), 형식(YAML), 외부 에디터가 자기 항목을 더하는 방식.
  `[진행]` 2026-09-27: **사용자별 YAML 파일이 섰고 지금은 단축키만 든다**(D-228) - `%LOCALAPPDATA%/JBroEngine/Editor/EditorPreferences.yaml`,
  `Version: 1` + `Shortcuts:`. 에디터 호스트만 켜고(`EditorApplicationConfig::userPreferences`) 테스트는 제 임시 경로를 준다. 툴팁 딜레이·언어·테마·
  알림 시간은 그 항목이 설 때 같은 파일에 더한다. 외부 에디터가 제 항목을 더하는 길은 5 번과 함께 정한다.
- `[진행 예정]` **7. 드래그 앤 드롭 공용 페이로드.** 에셋은 `Widget/AssetDrag` 가 있지만 `HierarchyPanel.cpp` 는 `ImGui::BeginDragDropSource`·
  `AcceptDragDropPayload` 를 직접 부르고 오브젝트·레이어 페이로드도 패널 안에서 정한다. 외부 에디터가 오브젝트·에셋을 끌어다 놓으려면
  공용 형식이 필요하다. 패널이 ImGui 를 직접 부르지 않는다는 규칙에도 어긋나 보인다 - 허용된 예외인지 먼저 확인한다.
- ~~`[진행 예정]` **8. 우클릭 메뉴 확장점.**~~ → 완료 2026-10-06 · 58d85067·1c02f74b(D-284). 빈자리 메뉴는 `EditorActions` 한 벌이지만 외부 에디터가 항목을 끼워 넣을 길이 없다.
  메뉴 항목도 2 번 Action 을 가리키게 하면 이름·단축키 글자·잠긴 까닭(D-181)이 한 벌로 따라온다.
  - ~~**우클릭 메뉴의 조합키 글자를 단축키 표에서 읽는다.**~~ → 완료 2026-10-06 · `EditorActions.cpp` 의 오브젝트 메뉴·빈자리 메뉴가 `"Ctrl+C"`·`"Ctrl+V"`·
    `"Ctrl+Shift+V"`·`"Del"` 을 박아 두어, 설정에서 키를 바꾸면 편집 메뉴만 바뀌고 우클릭 메뉴는 옛 글자로 남았다(코드로 확인). 이제 `EditorShortcuts::Describe` 에서
    읽는다. `복사`·`붙여넣기` 는 편집 메뉴와 같은 일이라 할 수 있는지·까닭·하기도 표의 것이고, `자식으로 붙여넣기`·`삭제` 는 우클릭한 줄이 대상이라 그 자리의
    판정을 남기고 글자만 표에서 온다(`ProjectRule.md` D-228 절). 시험 `TestContextMenusShowRemappedShortcuts`(`Tests/EditorApplicationTests.cpp`)가 메뉴에 그려진
    글자를 ImGui 로그로 받아 기본 키·바꾼 키·비운 키를 본다. 네 자리를 각각 글자로 되돌린 변이가 모두 잡혔다.
    ~~남은 것: 외부 에디터가 오브젝트·빈자리 메뉴에 항목을 끼워 넣는 길(5 번의 등록 시점과 함께).~~ → 완료 2026-10-06 · D-284 의 2 단계(행동 표의
    `EditorActionMenu::Object`·`Background`, `EditorActionUi::DrawExtensions`). 메뉴 항목이 Action 을 가리키는 것도 같이 섰다.
  - ~~`[진행 예정]` **컴포넌트별 우클릭 훅**(2026-09-26 요청, 모양은 D-220 확정). 오브젝트가 가진 컴포넌트에 따라 우클릭 메뉴에 항목이 더해진다
    (첫 사용처: 폴리곤 `Collider2D` 의 "포인트 편집").~~
    → 완료 2026-09-26 · a91cf86·e306aec·7c6db5a·d2ddd11·1fb11c6 (브랜치 `compmenu`) · `ComponentMenuTable`(`Include/JBro/Editor/ComponentMenuTable.h`),
    `EditorActions.cpp` `DrawComponentSubmenus`, `InspectorPanel.cpp` 컴포넌트 머리 메뉴, `CanvasViewPanel.cpp` `DrawEditPointsItem`·`FindPolygonTarget`.
    실측과 바뀐 것은 D-220 끝의 "구현" 절. 남은 것: ~~위키 에디터 쪽~~(D-431 로 위키가 없어졌다), Action 연결(2 번 뒤), 외부 에디터의 등록 시점(5 번).
    아래는 착수 전의 설계와 계획이다. **컴포넌트는 에디터를 모른다** - 훅은 에디터 쪽 표에 등록한다.
    기존 엔진 `Application/Editor` 에는 이런 확장점이 없었다: `LayerTool.cpp` 의 오브젝트 메뉴는 부모 해제·컴포넌트 추가·복사·붙여넣기·삭제로 고정이었다(2026-09-26 확인).
    - **등록은 타입으로, 부르기는 인스턴스마다.** 같은 타입을 둘 붙일 수 있으므로(`InspectorPanel` 슬롯 주석) 훅은 인스턴스 하나를 두고 불리고
      `ComponentAddress`(오브젝트 번호·타입·같은 타입 중 몇째)를 받는다. "같은 타입이면 한 번만" 은 버렸다 - 그러면 둘째 콜라이더에 훅이 닿지 않는다.
      캔버스 뷰 폴리곤 편집이 이미 "여럿이면 첫째" 한계를 겪었다(`CanvasViewPanel::FindPolygonTarget`).
    - **표는 실행 중에 등록받고 한 타입에 여럿을 쌓는다.** `FindFieldExtra` 는 컴파일 때 고정되는 정적 배열이고 키 하나에 함수 하나라서
      같은 모양으로는 외부 에디터(5 번)가 등록할 수 없고 두 등록자 중 하나가 사라진다. 표는 `EditorApplication` 이 소유하고, 항목은
      (타입, 그리기 함수, 등록자 문맥 `user`, 등록자 표지 `owner`)다. 등록자는 `owner` 로 한 번에 뗀다(DLL 을 내리기 전에 떼야 함수 포인터가 매달리지 않는다).
      메뉴를 그리는 동안 표를 바꾸지 않는다.
    - **두 자리가 같은 표를 쓴다.** (1) 오브젝트 메뉴(`EditorActions::DrawObjectMenu`, 계층·캔버스 뷰): 공통 항목 뒤, `삭제` 위 구분선 사이에 **인스턴스마다 타입 이름의
      하위 메뉴**(`Collider2D ▶`, `▶` 는 `Widget::BeginMenu` 가 그린다)를 오브젝트의 슬롯 순서로 세운다. 같은 타입이 둘 이상일 때만 둘째부터
      `Collider2D (2)` 처럼 번호를 붙인다. (2) 인스펙터 컴포넌트 머리 메뉴: 이미 그 인스턴스의 메뉴이므로 하위 메뉴 없이 `컴포넌트 제거` 위 구분선 앞에 바로 늘어놓는다.
      두 자리 모두 **훅이 하나라도 있는 타입만** 줄을 만들고, 줄 이름은 번역하지 않는 타입 이름이다. 한 타입의 훅이 여럿이면 등록 순서로, 등록자가 바뀌는 곳에 구분선.
    - **단일 선택일 때만** 오브젝트 메뉴에 훅 줄이 선다. 여럿을 고른 채 우클릭하면 공통 항목만 보인다.
    - **훅의 모양**: `bool (*)(const ComponentMenuContext&)` - 문맥은 에디터, `ComponentAddress`, 그리는 동안만 유효한 컴포넌트 포인터, 우클릭한 자리
      (`ObjectPlacement`, 인스펙터에서는 비어 있음), 등록자 `user`. **거짓이면 그 오브젝트나 컴포넌트가 없을 수 있다** - `DrawObjectMenu` 계약을 잇고,
      인스펙터는 떼기·옮기기처럼 그 프레임에 슬롯을 더 그리지 않는다. 편집은 커맨드로만 하고 대상은 번호로 가리킨다. 항목 글자는 로컬라이징 키다.
      메뉴가 열린 동안 매 프레임 불리므로 힙 할당·문자열 생성을 하지 않는다(`(2)` 는 스택 버퍼).
    - **Action(2 번) 연결은 2 번이 선 뒤에** 붙인다. 훅이 먼저 선다.
    - **계획**(각 단계는 빌드·테스트·뮤테이션 뒤 커밋):
      1. 표: `Include/JBro/Editor/ComponentMenuTable.h`(이름 제안) - 등록·`owner` 로 떼기·타입별 순회, 그리는 중 변경 막기.
         완료 조건: 더미 테스트로 여러 등록자 쌓기·등록 순서·떼기·없는 타입. `EditorApplication::GetComponentMenus()` 로 받는다.
      2. 오브젝트 메뉴: `DrawObjectMenu` 가 단일 선택일 때 슬롯을 돌며 하위 메뉴를 세운다. 완료 조건: 렌더러 없는 ImGui 테스트로 훅 없는 타입은 줄 없음·
         같은 타입 둘이면 `(2)`·여럿 선택이면 줄 없음·훅이 거짓을 돌려주면 메뉴도 거짓. 계층과 캔버스 뷰 둘 다 확인.
      3. 인스펙터 머리 메뉴: 같은 표를 늘어놓고, 거짓이면 그 프레임을 끝낸다. 완료 조건: 둘째 인스턴스의 훅이 둘째 주소를 받는 테스트.
      4. 첫 사용처 "포인트 편집": `CanvasViewPanel` 이 `user` 에 자신을 넣어 `Collider2D` 에 등록한다(폴리곤일 때만 켬, 아니면 까닭 툴팁). 누르면 콜라이더 편집을
         켜고 그 `ComponentAddress` 를 대상으로 삼아 `FindPolygonTarget` 의 "첫째" 를 대신한다(대상이 사라지면 첫째로). 완료 조건: 폴리곤 둘인 오브젝트에서 둘째를
         고르면 둘째가 편집되는 테스트, 실제 `JBroEditorHost` 에서 계층·캔버스 뷰·인스펙터 세 자리 확인.
      5. 문서: `ProjectRule.md` 에디터 절에 "컴포넌트별 메뉴 항목은 이 표로만, 패널이 타입을 알고 메뉴를 고정하지 않는다"(MUST)를 넣고, 도면 6 장을 맞춘다(위키는 D-431 로 없어졌다).
      뒤로 미룬 것: Action 연결(2 번 뒤), 외부 에디터의 등록 시점(5 번에서), "이 카메라로 보기"(기능이 먼저 필요하다).
- ~~`[진행 예정]` **9. 명령 팔레트.** 2 번 Action 목록을 이름으로 검색해 실행하고, 옆에 단축키 글자를 보인다. 잠긴 Action 은 까닭을 보인다.~~
  → 완료 2026-10-06 · D-285 · `CommandPalettePopup`(`Include/JBro/Editor/CommandPalette.h`), 행동 `editor.command_palette`(Ctrl+Shift+P), 시험 `TestTheCommandPaletteFindsAndRunsActions`.
- ~~`[진행 예정]` **10. 진행 중인 일의 취소.** 4 번 로드 태스크를 현황표에서 취소한다. 워커 조각은 취소 표시를 보고 멈추고, 메인 마무리는 부르지 않는다.~~
  → 2026-09-27 뺐다(사용자: 에디터에서 사람이 로드를 취소할 까닭이 없다). 코드가 하는 취소(닫기 전에 취소하고 기다림)는 4 번에 들어갔다.
- `[진행 예정]` **11. 파일·폴더 선택 대화상자.** 지금 없다. 툴마다 경로 칸을 따로 만들기 전에 공용으로 둔다. 파일 시스템은 `IPlatform` 뒤다(D-112).
- `[진행 예정]` **12. 선택 공유.** 한 에디터에서 고른 것을 다른 에디터가 알고 반응한다(예: 스프라이트 뷰어에서 고른 프레임을 인스펙터가 보임).
  지금은 캔버스 오브젝트 선택만 공유한다. 선택 대상은 포인터가 아니라 번호로 가리킨다(편집 커맨드 규칙과 같은 까닭).
- ~~`[진행 예정]` **13. 상태 표시줄.** 진행 중인 로드 태스크 수(4 번)와 마지막 알림(1 번)이 내려앉는 공용 자리. 누르면 현황표·로그를 연다.~~
  → 완료 2026-09-27 · df69f52 · `EditorApplication::DrawStatusBar`, 위젯 `Widget::TaskStatusItem`·`StatusMessage`·`TaskGroupSection`, 알림 더미의
  `NotificationStackStyle::bottomInset`. 실측과 바뀐 것은 D-236.
  2026-09-27: 4 번과 함께 세운다. 로드가 돌면 짧은 로딩 바와 `n/N` 을 보이고, 누르면 그 로드의 태스크 목록(`Widget::TaskProgress(...).TaskList()`)을 펼친다.
- `[진행 예정]` **14. 빈 상태·오류 표시 공용 위젯.** `선택한 오브젝트가 없습니다` 같은 안내를 패널마다 직접 그리지 않고 한 위젯으로 그린다.

### 그 밖의 공용

- `[진행 중]` **손으로 적은 스무딩을 `SpringDamper` 로 옮긴다**(D-259). 타입과 시험은 섰다 - `Modules/JBroCore/Include/JBro/Types/Easing.h`·`SpringDamper.h`, `Tests/InterpolationTests.cpp`(시험 스물, 뮤테이션 16/16).
  옮길 자리는 아래 셋이고, **모두 다른 작업이 손대는 중이라 이번에는 건드리지 않았다.**
  - `JBroEditor/Source/Panel/ProfilerPanel.cpp` 의 표 - **여기가 가장 급하다.** 델타를 안 써서 프레임률이 높은 기계에서 더 빨리 수렴한다(같은 화면이 다르게 보인다)
  - `JBroEditor/Source/Panel/CanvasViewPanel.cpp` 의 편집 카메라(D-252) - 속도를 들고 있지 않아 목표가 바뀔 때 이어지지 않는다
  - `JBroEditor/Include/JBro/Editor/EditorNotifications.h` 의 쌓인 알림
  - `[열림]` 에디터에서 곡선을 고르는 칸(`EaseKind` 드롭다운)은 쓰는 컴포넌트가 생길 때 함께 만든다

- `[진행 중]` **경계를 넘는 콜백을 `Delegate<Sig>` 로 옮긴다**(D-246). 타입과 시험은 섰다 - `Modules/JBroCore/Include/JBro/Types/Delegate.h`, `Tests/DelegateTests.cpp`(아홉 시험).
  **기존 코드는 아직 두 칸 그대로다.** 새로 쓰는 자리부터 적용하고, 아래를 한 자리씩 옮긴다.
  - `AudioMixerDesc::openStream`·`openStreamUser`(`JBroAudio/Include/JBro/Audio/AudioMixer.h`)
  - `AudioMixer::SetBusProcessor` 의 `processor`·`processorUser` - **여기는 `AtomicDelegate` 가 먼저 필요하다.** 16 바이트 무잠금 교체가 보장되지 않아 지금의 스핀 차례(D-206)를 그대로 둬야 하고, 그 차례를 타입 한 자리로 모으는 일이 남았다
  - `IPlatform::AudioRenderCallback`(`JBroPlatform/Include/JBro/Platform/Platform.h`)
  - `Asset::AudioReleaseCallback`(`JBroAsset/Include/JBro/Asset/Asset.h`)
  - `JAllocator::AllocateThunk`(`JBroCore/Include/JBro/Types/Allocator.h`) - 할당자는 경로가 가장 뜨거우니 마지막에 본다
  - `[열림]` 멀티캐스트(여럿 걸기)는 필요해질 때 더한다. 지금 쓰는 자리가 모두 하나만 건다

- ~~`[진행 예정]` **`TaskManager` - 엔진과 에디터가 함께 쓰는 Tier E 커널 모듈 `JBroTask`**(D-209, 2026-09-26 사용자 확인).~~
  → 완료 2026-09-26 · 9b333e6·9afb9b1 · `Modules/JBroTask`(`TaskManager.cpp`·`TaskGroup.cpp`·`Task.cpp`), `EngineInstance::TickFrame` 첫머리의 `Update`·
  `ReleaseResources` 의 `Shutdown`, 테스트 `Tests/TaskManagerTests.cpp`, 뮤테이션 `tools/mutations-task1.txt`(27/27). 정한 것과 실측은 D-212.
  아래는 착수 전의 기록이다. 새 엔진에는 태스크 관리자가 없다. 스레드는 `AudioMixer` 의 스트리머·`WindowsAudio`·`WindowsFileWatcher` 가 각자 `std::thread` 로 든다.
  기존 엔진은 엔진 쪽 `CTaskManager`(`Engine/Core/Task`) 하나를 에디터(`ProjectManager` 프로젝트 로딩)와 엔진(`InputSystem` 진동 타이머)이 함께 썼다.
  - **자리**: 캔버스를 모르는 Tier E 커널 모듈이다(`JBroPhysics2D` 와 같은 자리 잡기). 쓰는 곳은 아래 `[열림]` 캔버스 비동기 로드,
    에디터 로딩(에디터 공용 기반 4 번)이다. Tier S 가 아닌 까닭: 워커가 `SafePtr` 를 못 만지는 계약을 스크립트 작성자에게까지 넘기면 지키기 어렵다 -
    스크립트용 비동기가 필요해지면 그때 핸들로 감싼 표면을 따로 낸다.
  - **모양**(에디터 공용 기반 4 번에 적은 것): `TaskManager` 가 워커 풀(수는 `TaskManagerDesc`, 0 이면 코어 수에서)을 소유한다. `TaskGroup` 은
    `TaskGroupOrder`(`Parallel`·`Sequential`)를 묶음 단위로 고르고, 태스크 사이 의존은 두지 않는다. `Task` 는 `numSubTasks`(기본 1)를 받고 워커가
    원자 `succeededSubTasks`·`failedSubTasks` 를 올린다. 끝나면 `TaskResult`(상태 + 상세 실패 사유)를 **메인 스레드 콜백**으로 넘긴다
    (기존 `PostMainThreadTask`·`DrainMainThreadCallbacks` 자리). 상태는 `TaskState`(`Pending`·`Running`·`Completed`·`Failed`·`Canceled`).
  - **스레드 계약**: 워커 본문은 `SafePtr`·`OwnerPtr` 를 만들거나 복사하거나 파괴하지 않는다(값·raw 포인터만, 수명은 등록한 쪽이 보장).
    관리자 자신도 JBro 컨테이너를 워커와 공유할 때 잠금 아래에서만 만진다.
  - **웹**: 스레드가 없으므로 기존 엔진처럼(`JBRO_PLATFORM_WEB` 이면 `m_useWorkers = false`) 메인 스레드에서 프레임마다 차례로 도는 대체 경로를 둔다.
  - **옮기지 않는 스레드**: 오디오 스트리머(실시간 마감)와 파일 감시(OS 대기에서 막혀 풀의 워커를 붙잡는다)는 그대로 둔다.
  - **기존 엔진에서 고칠 것**: 그룹 완료 콜백이 큐에 넣는 도중 일찍 불리던 문제(`ProjectManager.cpp` 가 자기 카운터로 우회했다) - 총 개수를 등록 때
    받고 묶음을 "닫은" 뒤에만 완료를 판정한다. 순서 모드가 없던 것.
  - 완료 조건: 병렬 묶음이 여러 워커에서 실제로 동시에 돌고, 순서 묶음은 앞 태스크가 끝나기 전에 다음이 시작하지 않는다. 진행률이 `0/N` 에서 `N/N`
    까지 오르고 실패 수가 따로 센다. 콜백이 메인 스레드에서만 불린다(스레드 아이디로 검사). 워커 0 개(웹 경로)에서도 같은 결과가 나온다.
    종료 때 도는 태스크를 기다리고 남은 콜백을 비운다. 취소 표시를 본 태스크가 `Canceled` 로 끝난다. Tier S 모듈이 `JBroTask` 헤더를 include 하면
    컴파일이 실패한다(음성 테스트). 테스트마다 뮤테이션으로 실제로 잡는지 확인한다.
  - ~~정할 것: 콜백을 비우는 시점(프레임 시작 한 번인지), 메인 스레드 대체 경로가 프레임마다 쓸 시간 예산, 워커 이름(디버거에 보일 스레드 이름).~~
    → 2026-09-26 사용자 확정(D-212): `EngineInstance::Tick` 첫머리 한 번, 기본 4ms(넘겨도 하나는 돈다), `_WIN32` 에서 `JBro Task Worker N`.
  - ~~`[열림]` 프로젝트를 닫아도 태스크는 멈추지 않는다. 프로젝트 수명의 대상을 쓰는 태스크는 등록한 쪽이 닫기 전에 취소하고 `Wait` 한다 -
    첫 사용처(에디터 공용 기반 4 번)를 세울 때 닫기에서 묶음을 거둘지 정한다(D-212).~~ → 2026-09-27 정함(D-236): 관리자가 거두지 않고 등록한 쪽이
    거둔다. 에디터의 캔버스 로드는 `CloseProject` 첫머리에서 취소하고 기다린다. 텍스트 라이브러리는 전부터 `Shutdown` 에서 기다렸다.

- ~~`[진행]`~~ `[완료]` **RHI 에 상수·구조화 버퍼 바인딩과 컴퓨트 파이프라인**(D-322, [postprocess-plan.md](./postprocess-plan.md) §2.1). 재질(3D todo)과 후처리가 이것 없이 서지 않는다.
  1 단계(바인딩 레이아웃·상수 버퍼·업로드 링·비인덱스 그리기·포맷)가 섰다(D-325). Vulkan 의 그리기 시험은 SPIR-V 시험 셰이더를 구운 뒤다(계획 §3.1). → D-340 으로 구웠고 세 백엔드가 그린다. 원격 main 도 같은 시험을 따로 세우며 Vulkan RHI 결함 둘을 고쳤다(D-405, 계획 §3.17).)
  2 단계의 서브리소스(mip 에 그리기·mip 하나 읽기)·mip 마다의 상태·깊이 읽기가 섰다(D-326).
  2 단계의 끝인 3D 텍스처와 샘플러의 W 축도 섰다(D-327). 3 단계의 컴퓨트·UAV 텍스처·구조화 버퍼·자동 배리어도 섰다(D-328).
  4 단계의 셰이더 매니페스트와 셰이더 자료형 `ShaderData` 도 섰다(D-329).
  ~~남은 것은 명시 `Barrier` API(5 단계로 옮김)와 Vulkan 의 그리기·디스패치 시험이다.~~ → 닫음(2026-11-20 문서 대조) · 명시 배리어는 렌더 그래프와 함께 D-339,
  Vulkan 그리기 시험은 D-340, 디스패치 시험은 D-405 로 섰다(postprocess-plan §3 의 1·3·5 단계).
- ~~`[진행]`~~ `[완료]` **렌더 패스 그래프**(D-322, [postprocess-plan.md](./postprocess-plan.md) §2.2). `Renderer::RecordViews` 의 고정 패스를
  읽기·쓰기를 선언하는 DAG 로 바꾸고 지금 패스(라이트맵·그림자·레이어 합성·외곽선)도 옮긴다. ~~선형 구조, 완전한 DAG 는 이 단계에서 과하다~~ → D-322.
  섰다 2026-10-26 · D-339 · `JBroGraphics` 의 `RenderGraph`, 지금 패스가 모두 그래프 패스다(postprocess-plan §3.6). 그래프 창은 D-340(§3.7).
- ~~`[진행]`~~ `[완료]` **`.jpak` 패키지와 게임 익스포트의 에셋**(D-232, [package-plan.md](./package-plan.md)). 네 단계(형식·패키지에서 싣기·게임 빌드·미리 뜬
  아틀라스)가 섰다. 남은 것은 계획서 §4(압축·웹과 안드로이드의 패키지 자리·아이디로만 싣는 에셋·추가 콘텐츠)다. 아래는 처음 적은 것이다: 기존 엔진의 레코드 모양(아이디·타입·페이로드 종류·오프셋·크기·
  해시, 참조 기반 포함 집합)을 잇는다. 게임 실행은 디코드된 픽셀을 패키지에서 읽어 런타임에 디코더가 필요 없게 한다.
  `IPlatform` 의 파일 시스템(D-112) 뒤에 패키지 읽기가 들어간다.
- `[열림]` **네트워크의 남은 것**(D-122·D-365, [network-plan.md](./network-plan.md)). 여섯 단계(뼈대 → WS → Reliable UDP →
  복제 → 부착 → WebRTC)는 2026-09-20 에 섰고, 소유 위임과 스크립트 예시는 2026-11-03 에 섰다(D-365).
  남은 것은 계획서 §3-11 이다: **예측·되감기**(소유 위임은 섰고 재시뮬레이션이 남았다), wss·POSIX 소켓·네이티브 WebRTC 스택·
  DTLS·TURN·워커 I/O·시그널링 서버를 게임 호스트 옵션으로 켜는 일, 그리고 웹 빌드가 서는 날 브라우저 접착(§3-6)의 검증이다.
  **프리팹 스폰은 막혀 있다**(§3-10) - 엔진에 프리팹 구현이 없어(`PrefabSpawner` 는 선언만) 2D 프레임워크 쪽이 서야 한다.
- ~~`[진행]`~~ `[완료]` **오디오**(D-197·D-198·D-201·D-202·D-203·D-305·D-306·D-309, [audio-plan.md](./audio-plan.md)). 계획서 §3 의 열여섯 단계가 모두 섰다. 일곱 단계(믹서·출력·에셋·2D/3D 소스·
  스크립트 서비스·에디터·버스 이펙트·버스 중첩과 센드·솔로·미터·스펙트럼·보이스 필터·디스크 스트리밍·장치 고르기·핫 언플러그·
  포커스 정책·웹 자동 재생 알림)와 8 단계(버스 페이드·클릭 없는 음소거·더킹·트림, D-205), 9 단계(다시 꽂힌 장치로 되돌아가기·버스 사용자 처리기·웹 자동
  재생 실측, D-206), 10 단계(EQ·디스토션·코러스·피치 시프트·컴프레서·출력 리미터, D-210), 11 단계(클립의 동시 수·쿨다운·들리지 않는
  시작 거르기·임포트의 레이트 맞추기와 모노, D-231), 12 단계(가상 보이스, D-235)가 섰고, 13 단계 전체 점검(D-240)에서 찾은 결함을 고쳤다.
  2026-10-07 에 14 단계(기존 엔진과 맞추기 - 에디터의 오디오 가져오기·미리 듣기 스펙트럼과 탐색 막대 등, D-305), 15 단계(소스마다 이펙트 사슬과
  `.jfx` 이펙트 에셋·사운드 이펙트 창, D-306 - 버스 이펙트 D-202 는 그대로), 16 단계(`AudioSource` 인스펙터 정리 - `spatial` 일 때만 서는 거리·감쇠 칸,
  좁으면 번호를 빼는 목록 - 와 사운드 이펙트 창 다듬기, D-309)가 섰다.
  남은 것은 계획서 §5 의 `[열림]` 이다.
- ~~`[진행]`~~ `[완료]` **입력**(D-214, [input-plan.md](./input-plan.md)). 1~6 단계(프레임 상태·폴링 서비스와 호스트·레이어 체인과 블로킹·에디터 시뮬레이션 뷰·액션·게임패드)가
  main 에 합쳤다. 7 의 터치와 액션 세트·선입력 도구·런타임 리바인딩(D-218)도 섰다. 남은 것은 실기기 실측과 계획서 §4 의 7 의 `[열림]` 이다.
- `[완료]` **세이브 저장소**(D-218 (4), [save-plan.md](./save-plan.md)). 스크립트의 `SaveService`, 호스트의 `SaveStorage`. 남은 것(웹·Android 뿌리,
  슬롯 목록, 비동기 쓰기)은 계획서 §4 의 `[열림]` 이다.
- `[완료]` **캔버스 뷰포트 목록**(D-438, [viewport-plan.md](./viewport-plan.md)). 카메라의 `primary`·화면 배치를 캔버스 목록으로 옮겼다(2D·3D, 3D 여러 뷰, 레이어 필터, 캔버스 인스펙터, `ViewportService`).
  후속(D-439, 계획서 §7)으로 픽셀 칸·뷰포트별 HUD·3D 렌더 텍스처와 재질 칸·스크립트의 레이어 필터와 렌더 텍스처·API 표·레이어 정리를 닫았다. 남은 것은 계획서 §6 의 `[열림]` 넷이다.
- `[열림]` **캔버스 비동기 로드.** 캔버스를 열 때 그 캔버스의 에셋을 워커가 디스크에서 읽고 디코드하는 동안 화면은 멈추지 않고
  진행률을 보이며, 끝나면 메인 스레드가 풀에 넣고 캔버스를 연다. 무엇을 열지는 여는 순간 정해지므로 추측할 것이 없다 - 전에 이 자리에
  적었던 "다음 캔버스를 미리 읽어 두기(prefetch)" 는 다음을 알 길이 없어 지웠다(2026-09-27, 사용자 지적: 버튼이 다섯이면 다섯을 다 읽을 수 없다).
  다음이 정해진 게임이 쓰는 미리 로드는 필요해지면 이 경로 위에 얹는다. 에디터의 프로젝트 열기 로드(에디터 공용 기반 4 번, D-217)가 같은 일이므로
  로드 경로는 엔진 쪽에 두어 게임과 에디터가 함께 쓴다. 게임 쪽은 스크립트가 캔버스를 바꾸는 API 가 아직 없어(게임 호스트는 시작 캔버스 하나만
  연다) 그것과 함께 선다. **2026-09-27 에디터 쪽이 섰다**(D-236): 로드 경로(`SubmitAssetLoad`)는 호스트에 있어 게임이 그대로 부를 수 있다 -
  남은 것은 게임의 캔버스 전환 API 와 그 자리의 진행 표시다. 아래는 착수 전의 기록이다. 지금은 로드가 동기·메인 스레드라 캔버스를 열 때
  그 캔버스의 에셋만큼 멈춘다(작은 2D 게임에서는 문제가 아니고, 큰 시트가 많아지면 보인다). 기존 엔진의 P4·P6 이 이 자리의
  실패담이다(워커가 매 프레임 조회와 경쟁, 전부 선로드). 넣는다면 워커는 `TextureData` 같은 POD 자료만 만들고 풀에 넣는 것은
  메인 스레드가 한다(`SafePtr` 는 메인 스레드 전용). 워커는 따로 세우지 않고 위 `JBroTask` 의 풀을 쓴다(D-209).
- `[열림]` RHI 를 DLL 로 승격한다는 규칙(ProjectRule §3, SHOULD)이 아직 실행되지 않았다. 백엔드 선택이 명령줄·프로젝트
  파일이 아니라 `EngineConfig::graphicsApi` 코드 설정이다.
- `[열림]` Vulkan: 버퍼가 전부 호스트 가시 메모리, 잡힌 제시 모드를 관측할 길 없음, 미룬 파기가 테스트로 관측되지 않음,
  리뷰에서 남긴 항목(스왑체인 파기 시 제시 엔진 세마포어, 디스크립터 풀 4096 상한, 세 RHI 모듈의 `new`/`delete`).
  framework3d-plan §3.
- `[열림]` 파일 IO 예외 둘(`EditorTheme` 아이콘 글꼴 - 런처 인자가 ANSI, 컴파일러 도구의 진단 파일)과 Web·Android 플랫폼의
  파일 시스템(거짓만 돌려주는 자리). D-112.
- `[열림]` **두 번째 컴파일러로도 서게 한다**(D-195). 지금 막는 것은 `Reflection/Field.h` 의 `__FUNCSIG__` 하나다 -
  그 하나 때문에 리플렉션을 쓰는 모든 번역 단위가 MSVC 밖에서 서지 못한다. 비-MSVC 갈래는 서명 형식이 달라
  (`__PRETTY_FUNCTION__` 은 `>(` 가 아니라 `]` 로 끝난다) `DeriveFieldName` 을 갈래마다 따로 써야 한다.
  값어치는 실측되어 있다: 이 훑기가 `SafePtr.h` 의 빠진 `<utility>` 를 잡았고, MSVC 하나로 재던 자기포함 검사
  174 개는 그것을 못 봤다. Web·Android 플랫폼(D-112)이 설 때 어차피 필요해진다.
- `[열림]` 이전부터 열려 있던 것: 스크립트 DLL 없는 프로젝트가 열리지 않는 문제, 엔진 설치가 자기 버전을 말하는 방법,
  컴포넌트 이름·카테고리의 한국어 표시(B2), 픽셀 테스트가 반투명을 그리지 않는 항목 - 아래 절들의 `[열림]` 표시.

### 메인 스레드를 막는 일 - 워커로 옮길 목록 (2026-11-23)

사용자: "에디터는 블로킹이 되면 절대 안됨"(D-449 에서 하늘 굽기를 워커로 옮긴 뒤 "워커로 옮길 목록들 리스트업 해두고"). 코드를 훑어 모은 목록이고 **아직 손대지 않았다**.
차례는 제안이다 - 자주 부딪히고 큰 것부터. 시간은 실측한 것만 적었고 나머지는 재지 않았다. 경로는 `source/JBroEngine/Modules/` 아래다.
이미 워커인 것: 캔버스를 열 때의 그림·오디오 디코드(`SubmitAssetLoad`, `JBroHost/Source/AssetLoad.cpp`), 하늘 맵 굽기(D-449), 글리프 미리 뜨기(D-216), 마크다운 패널의 글·그림.
스크립트 빌드는 자식 프로세스라 기다리지 않는다.

**1 순위 - 에디터를 쓰다 자주 멈춘다**

- `[부분]` **동기 `AssetSystem::Load` 의 디코드 전부.** → 에디터는 그림 파일·내장 그림·모델의 메시와 재질·하늘 맵을 워커로 미룬다(D-455). 남은 것: CPU 밉 짓기(렌더러),
  스프라이트의 제 텍스처(2D), `.cube` LUT·폰트. 아래는 옮기기 전의 글이다. 그림 디코드(`Asset.cpp` 의 `ReadTexture` → `DecodeImage`)와 렌더러의 CPU 밉 짓기(`Renderer::WriteTextureLevels` - sRGB 는 텍셀마다 `pow`)가
  3D 재질의 텍스처(`MeshMaterialLibrary.cpp`), 썸네일, 인스펙터, 편집 뒤 다시 묶기(`BindCanvasAssets`)에서 프레임 안에 돈다. 캔버스를 열 때만 워커다(그것도 모델 내장·쿡된 그림은 빼고).
  방향: `Load` 를 "요청하고 다음 프레임들에 받는" 비동기 길로 바꾸고 그동안은 자리 그림(회색·체커)을 그린다. 밉은 워커에서 짓고 올리기만 메인이다.
- `[완료]` **모델 디코드와 MikkTSpace 탄젠트** → D-455(모델 하나에 작업 하나, 디코드한 모델을 들고 있는다). 아래는 옮기기 전의 글이다.(`DecodeOwnerModel` → `DecodeModel`, `ModelDecoder.cpp`). 메시·내장 그림을 처음 읽을 때, 썸네일, 모델 옵션 편집(`RefreshModelSubAssets`), 재스캔의 새 모델에서 돈다.
  디코드한 모델은 하나만 들고 있어 두 모델을 오가면 매번 다시 푼다. **model-import-plan(D-391)은 "모델을 읽어야 나와 워커로 보내지 않는다" 로 정했다 - 옮기려면 그 결정을 바꾼다(사용자 확인).**
- `[열림]` **썸네일**(`EditorThumbnails::Build`): 에셋 하나를 다 읽고(디코드) 줄인다. 프레임마다 새 썸네일 넷까지다 - 큰 그림 넷이면 그 프레임이 멈춘다. 내장 그림의 썸네일은 모델 전체를 푼다.
  마크다운 패널의 워커 그림 읽기가 본보기다.
- `[열림]` **파일 감시와 재스캔**(`EngineInstance.cpp` 의 `ScanAssets`·`ReloadInPlace`·`ReloadAllInPlace`, `AssetRegistry::Scan`): 파일이 하나 생기거나 이름이 바뀌어도 모든 `.jmeta` 를 다시 읽고 파싱하며,
  바뀐 에셋은 제자리에서 다시 디코드한다. 가져오기·새 에셋·셰이더 그래프 저장·메뉴의 다시 훑기도 같은 길이다.
- `[완료]` **`.hdr` 디코드** → D-455(굽기 앞의 원본 사본은 아직 메인이다). 아래는 옮기기 전의 글이다.(`ReadEnvironmentMap`): 2048 x 1024 에 0.26 초, 4096 x 2048 에 1.05 초(D-448 실측, 디버그). 굽기 앞의 원본 사본(4096 이면 약 100 MB)도 메인이다(D-449).
- `[열림]` **머티리얼 셰이더 컴파일**(`MaterialLibrary::Compile` → `ShaderCompiler::Compile`): 셰이더 하나에 fxc O3 와 dxc 두 번. 셰이더·셰이더 그래프를 저장하거나 인스펙터에서 고칠 때 돈다.
  에디터를 켤 때 시험 컴파일 한 번도 있다(`ShaderCompiler::Initialize`).
- `[열림]` **게임 빌드**(`BuildGame` - 스캔·모델과 그림 디코드·폰트 아틀라스·셰이더 컴파일·`.jpak` 짓기·쓰기): package-plan §3 이 "편집기 스레드에서 돈다(에셋이 많으면 멈춘다)" 로 남겼다.
  워커로 돌리고 진행률을 태스크 목록에 보인다.

**2 순위 - 드물거나 짧다고 보이지만 멈춘다**

- `[열림]` 오디오: 인스펙터의 파형(`ComputeAudioPeaks`)이 스트리밍 클립을 통째로 디코드한다. 인스펙터·사운드 이펙트 창의 시험 재생이 읽히지 않은 클립을 디코드한다.
- `[열림]` 에셋 옵션 편집(`SetAssetFileCommand`·`SetAssetSourceCommand`)이 고칠 때마다·되돌릴 때마다 그림을 다시 디코드한다. 모델의 하위 재질을 고르면 모델 디코드가 날 수 있다(`ReloadSelectedMaterial`).
- `[열림]` 프로젝트 열기(`OpenProjectFile` - 엔진 열기·전체 스캔·세션 되살리기), 캔버스 글 파싱(`ReadCanvasFile`)과 저장, 재생 시작의 스냅숏 쓰기.
- `[열림]` 첫 스크립트 빌드의 `vswhere` 찾기가 메인에서 10 ms 씩 자며 10 초까지 기다린다(`ScriptBuild.cpp`, `LocateVisualStudio` 도 같다). 핫 리로드(`ReloadScripts` - DLL 복사·`LoadLibraryW`·되살리기)는 재지 않았다.
- `[열림]` 메인이 워커를 기다리는 자리: 폰트를 다시 읽거나 옵션을 바꾸면 미리 뜨기가 끝날 때까지 돈다(`TextLibrary::WaitForPrewarm` - KS X 1001 이면 글리프 수천 개), 캔버스 읽기 취소(`CancelCanvasLoad`),
  하늘 굽기의 내리기(D-449, 실측 53 ms).
- `[열림]` 파이프라인 짓기: 머티리얼마다 PSO 2~4 개(`CreateMaterialPipelines`), 후처리 파이프라인은 처음 쓰는 프레임에 짓는다. **3D 캔버스의 셋째 프레임이 하늘 없이도 0.43 초**(D-449 임시 계측)인데
  이것이 원인인지는 보지 않았다 - 먼저 잰다.

**재지 않아 모르는 것**: `.cube` LUT 파싱(64³ 이면 글 26 만 줄), 편집 뒤 `BindCanvasAssets`(다 읽혀 있으면 싸지만 새 메시·하늘이면 위의 디코드가 난다).

## Goal

`source/JBroEngine` 신규 트리를 **기존 엔진(`source/repos/JBroEngine/Engine`)의
오브젝트-컴포넌트 모델**에 맞추고, 스크립트 노출 표면만 핸들로 바꾼다.

## Editor Snapshot — 2026-09-15

이 절은 에디터 작업의 현재 상태다. **바로 아래의 2026-09-12 스냅샷은 그 시점 기록이고
에디터를 담지 않는다** - 아래가 더 오래된 것이니 순서를 읽는 방향으로 착각하지 않는다.
근거는 D-60, D-63~D-86, D-88, D-89.

**화면이 뜬다.** `Modules/JBroEditorHost` 가 실행 파일이다 — 인자로 프레임 수를 주면 그만큼
돌고 끝난다(사람 없이 띄워 캡처하는 용도). 1280x720 창에 패널 넷이 도킹되어 나오고,
창 크기를 바꾸면 따라가며 시뮬레이션 뷰는 비율을 지킨다.

```
EditorApplication::Tick
  ├ BuildEditorUi      입력 펌프 → PushInput → BeginFrame → 메뉴바 → dockspace → 패널들 → EndFrame
  │                    (텍스처·정점 버퍼 업로드가 RHI 프레임 밖이어야 한다)
  └ engine->Tick
      └ Renderer::EndFrame
          ├ RecordViews   게임 → 시뮬레이션 뷰 텍스처(FrameTarget)
          └ overlay       EditorUI::Draw(commands, frameSlot) → 백버퍼
```

서 있는 것:

- **ImGui 백엔드**가 JBroRHI 위에 있다(`imgui_impl_dx12` 를 쓰지 않는다, D-60).
  정점·인덱스 버퍼는 프레임 슬롯마다 나뉜다(D-66).
- **입력**은 플랫폼이 이벤트로 모으고(D-62) 에디터가 ImGui 로 넘긴다.
- **시뮬레이션 뷰**는 렌더 타깃 하나 차이다(D-63). 카메라는 창이 아니라 `GetFrameExtent()` 를 본다.
- **패널 넷**: Game / Hierarchy / Inspector / Stats. 레지스트리에 등록하고 스스로 자리를
  말한다(D-70).
- **인스펙터**는 컴포넌트 타입을 하나도 모른다. 리플렉션(D-56)을 타고 내려가 잎사귀에서
  코덱을 만난다. `ReadOnly` / `Range` / `Tooltip` 을 존중한다.
- **되돌리기**(D-71): 드래그 하나가 되돌리기 하나. 커맨드는 일곱 - `SetProperty`,
  `CreateObject`, `DeleteObject`, `AddComponent`, `RemoveComponent`,
  `MoveInHierarchy`(D-84), 그리고 여럿을 묶는 `Compound`(D-83).
  오브젝트는 포인터가 아니라 에디터 번호로 가리키고(D-72), 컴포넌트는
  (오브젝트 번호, 타입, 같은 타입 중 몇 번째)로 가리킨다 - 프로퍼티 편집도 그렇다(D-85).
  되돌리기는 자리까지 되살린다: 떼었다 되돌린 컴포넌트는 원래 슬롯으로 간다(D-85).
- **고르기**는 여럿이다. 주된 하나를 따로 들고, 조상이 함께 골라진 것은 대상에서
  뺀다. 편집은 고른 전부에 미치며 숫자는 델타로 간다(D-83).
- **UI 계층**: 공용 위젯(`JBro::Widget`, D-79), 로컬라이징(D-80), 2열 줄 배치와
  한 값 한 줄(D-81). 규칙은 `ProjectRule.md` §11.
- **컨테이너**: `ArrayOps`/`TableOps` 가 서 있고 배열은 목록 위젯으로 그린다(D-82).
  원소 값·추가·삭제·옮기기는 고른 전부에 미치는 한 되돌리기이고, 되돌리기 값은
  컨테이너 전체의 글자다(D-86). 배열과 표는 스냅샷과 캔버스 파일에 들어가며, 셋이
  값을 쓰고 읽는 걸음은 `ReflectedYaml` 하나다.
- **생김새**는 뜻으로 쓰는 색 팔레트와 밝기 계층이 정한다(D-245, D-73 을 대체).
  좁은 리터럴은 UTF-8(D-74).
- **검증**: D3D12 디버그 레이어 + GPU 기반 검증이 테스트 프로세스에서 켜져 있고,
  테스트가 "조용했는가" 를 묻는다(D-64). 단언은 대화상자 대신 중단된다(D-69).

**뮤테이션을 돌렸다(2026-09-15).** 71개 중 67개를 잡는다. 1회차 36개에서 13개만
잡혀서, 그 자리를 메우며 진짜 버그 둘이 나왔다 - 지우면 안 돌아오는 자식(D-76)과
글자 하나 늘 때 죽는 디바이스(D-75). 남은 넷은 동치 뮤턴트이고 근거는 D-77 에 있다.
메운 테스트는 `EditorObjectCommandTests`(새 파일)와 `EditorApplicationTests` 의
패널·인스펙터·글꼴 아틀라스 절이다.

**UI 계층을 이식했다(2026-09-15).** 공용 위젯·로컬라이징·줄 배치가 서 있다
(D-79~D-82, 규칙은 `ProjectRule.md` §11). 여럿 고르기와 컴포넌트 붙이기·떼기,
**고른 전부에 미치는 편집**(D-83), **계층 끌어 옮기기**(D-84)가 들어갔다.

**뮤테이션으로 잰다.** 도구는 `tools/mutate.py`(저장소 안에 있다). 에디터 구간에 지금까지 150개 남짓 돌렸고, 살아남은 것은
테스트를 채우거나(대부분) 동치라고 판단해 근거를 적었다(D-77). 잴 수 없는 줄은 동치로
적기보다 지운다(D-85·D-86). 진짜 결함 넷이 그 과정에서 나왔다 - 지우면 안 돌아오는
자식(D-76), 글자 하나 늘 때 죽는 디바이스(D-75), 빈 로케일 표를 성공이라 깔던 것(D-80),
읽기 전용 목록의 단언. 컨테이너 작업에서 결함 일곱이 더 나왔다(D-85 에 둘, D-86 에 다섯).
테스트가 `JBRO_EDITOR_SHOT` 을 주면 화면을 파일로 찍는다 - 사람이 창을 띄워 보는 것은
반복되지 않기 때문이다(§11.4).

다음에 할 만한 것 — 한 일에서 곧바로 이어지는 것들이다:
- 커맨드가 일곱이다. 기존에는 서른 개 가까이 있다 — 컴포넌트 순서, 레이어,
  복사/붙여넣기, 폴리곤 버텍스. 묶는 쪽(`CompoundCommand`)이 생겼으므로
  "한 동작이 여러 값을 바꾼다" 는 자리는 이제 새 커맨드 없이 선다.
- **뿌리끼리의 차례**를 못 바꾼다(D-84). 캔버스에 오브젝트 순서가 없다 —
  데이터 모델을 건드리는 일이라 확인이 필요하다.
- **구조체 원소의 목록**이 섰다(D-89 ①~⑤): 접기 마디, 원소 안 필드 편집이 고른 전부에 한
  되돌리기, 표를 끊고 줄 전체. 끌어 옮기기와 bool·int·enum 원소 목록도 마우스로 재었다.
  잔여 결함 둘도 고쳤다 - 펼침 상태가 원소를 따라가고, 행 배경이 그린 만큼 덮는다(D-89 끝).
  남은 것은 인스펙터의 `ImGui::` 직접 호출(§11.1)이다.
- `Vector2`·`Color` 필드 편집이 커맨드를 거치지 않던 결함을 고쳤다(D-89) - 한 줄 숫자 묶음은 이제
  `SetPropertyCommand` 의 잎사귀다.
- 시뮬레이션 뷰 **매 프레임 opt-in** 이 들어갔다(2026-09-15, D-63 끝). 패널이 그려지지 않은 프레임에는
  뷰를 기록하지 않고 텍스처는 그대로 둔다.
- **팝업 큐**가 섰다(D-92). 핸들·같은 Id 중복 방지·한 번에 하나만 뜨는 모달이고, 콜백은 패널처럼
  가상 함수다. 저장 실패는 `MessagePopup` 으로 알린다.
- **캔버스 저장**이 메뉴와 Ctrl+S 로 된다(D-93). 경로를 모르면 플랫폼의 파일 대화상자로 한 번 묻고,
  그 뒤로는 같은 파일에 쓴다. 네이티브 대화상자가 실제로 뜨는지는 **사람이 아직 확인하지 않았다** -
  테스트는 대화상자를 대신하는 함수로 잰다.
- **커맨드가 열 개다.** 컴포넌트 자리 옮기기(D-94)와 오브젝트 나무 붙여넣기(D-95)가 들어갔다.
  기존 서른 개 가까이 중 남은 것: **레이어**(에디터에 레이어 화면 자체가 없다 - 패널을 새로 두는
  일이라 확인이 필요하다), **폴리곤 버텍스**(`Collider2D` 에 버텍스 필드가 없다 - 컴포넌트 필드
  추가라 확인이 필요하다), 뷰포트·캔버스 배경색(그 개념이 새 엔진에 아직 없다).
- **FontAwesome 아이콘**이 들어갔다(D-96). 목록의 손잡이·삭제 표시가 글리프다. 글꼴은 D-277 에서 Material Design Icons 로 바꿨다.
- 표는 인스펙터에서 개수만 보인다. 키 칸을 어떻게 받을지가 정해지지 않았다.
- 못 옮긴 위젯: 에셋 필드, 오디오 셋, 경로 필드, 레이어 머리(D-79 에 이유).
- 인스펙터의 **값 잎사귀**는 공용 위젯을 거친다(D-96). 남은 직접 호출은 구조(접기 머리, 우클릭 메뉴,
  구분선, 회색 글자, 목록 원소 마디 - D-89 가 `Widget::Tree` 를 쓰지 않기로 한 자리)다.
- 방향 확인이 필요한 것(`[열림]`): A5·B2(카테고리 묶음), A7(`지우기` 문구), 뿌리끼리의 차례.

## Divergence Findings — 기존 엔진 대비 대조 (2026-09-15)

기존 엔진(`C:\Users\박주형\source\repos\JBroEngine`)을 읽기 전용 기준으로 놓고 현재 트리를
항목별로 대조한 결과다. **아래는 조사 기록이고 아직 고친 것이 없다.** 방향을 바꾸는 항목에는
`[열림]` 을 붙였다. 이미 `Editor Snapshot` 에 적힌 누락(FontAwesome, 에셋 필드, 팝업 등)은
여기 다시 적지 않는다.

### A. 계약과 코드가 어긋난 것

- **A1. 스크립트 실행 목록을 매 프레임 다시 세웠다.** **고쳤다(2026-09-15, A3 와 함께).**
  `ProjectRule.md` §8 과 D-45 는 "목록은 더티 플래그로 지연 재구축하며 트리거는 스크립트
  부착/분리·`SetParent`·레이어 생성/파괴/이동" 인데, `ScriptSystem::OnUpdate` 가 조건 없이
  `Rebuild` 를 불렀다. 그 안에서 매 프레임 돌던 것은 전체 수집, `std::sort`, 항목마다의 부모
  사슬 거슬러 오르기, 그리고 **선형 탐색이 겹친 이중 순회 두 벌**이었다.

  **고친 방법.** `Canvas` 가 `GetScriptOrderRevision()` 을 들고, D-45 가 이름을 댄 자리에서
  그 값을 올린다 - 스크립트 부착(`AttachComponent<T>` 는 **T 가 스크립트일 때만**, `AttachScript`),
  스크립트 분리와 파괴, `SetParent`, `SetComponentIndex`, `SetChildIndex`, `SetObjectLayer`,
  그리고 레이어 생성·파괴·이동이 전부 거치는 `ReindexLayers`. `GameObject` 는 Tier S 라
  `Canvas` 를 알 수 없으므로 파괴와 같은 방식의 함수 포인터로 건너간다.
  `ScriptSystem` 은 마지막으로 본 값과 다를 때만 다시 세운다.

  **스크립트를 껐다 켜는 것은 트리거가 아니다.** 활성 판정을 목록 만들 때가 아니라 훅을
  부를 때 하도록 옮겼다 - 그러지 않으면 `SetEnabled` 가 트리거 목록에 들어와 D-45 가 댄
  이름들보다 넓어진다.

  **스크립트가 하나도 없으면 트리를 걷지 않는다.** 그러지 않으면 스크립트를 쓰지 않는
  캔버스도 오브젝트 수만큼 배열을 채우고, 그 첫 채움이 정상 프레임의 힙 할당이 된다(§9).
  실제로 `RendererContractTests` 의 할당 계약이 그것을 잡았다. 순회도 재귀가 아니라 멤버
  배열 스택으로 돌아 재구축이 힙을 건드리지 않는다.

  재는 것은 `ScriptSystem::GetRebuildCount()` 이고,
  `ScriptSchedulingTests::TestTheOrderIsRebuiltOnlyWhenSomethingChangedIt` 이 아무것도 건드리지
  않은 프레임에서 그 값이 그대로인지, 트리거마다 오르는지, 스크립트가 아닌 컴포넌트를
  붙였을 때는 오르지 않는지를 확인한다.

- **A2. 스크립트 훅을 부르는 구간에 순회 가드가 없었다.** **재현하고 고쳤다(2026-09-15).**
  `ProjectRule.md` §8 은 "`Canvas` 가 순회 깊이 가드를 소유하고 `ForEach<T>` 와 **스크립트
  실행 목록 순회**에 적용한다" 이다. 가드가 서던 자리를 전부 세어 보니 `ForEachObject`·
  `ForEach<T>`·`CollectScripts` 셋이었고, 조항이 지목한 **스크립트 실행 목록 순회만 빠져
  있었다.** 빠뜨린 정도가 아니라 채울 수 없는 상태였다 - `IterationGuard` 가 `Canvas` 의
  private 이라 다른 모듈의 `ScriptSystem` 은 그것을 들 수조차 없었다.

  **재현.** `ScriptSchedulingTests::TestDestroyingAnObjectFromAScriptHookIsDeferred` 다.
  크래시로 재지 않았다 - 풀 슬롯 메모리는 파괴 뒤에도 남아 있어서 죽은 객체 위의 가상
  호출이 그냥 통과하고, 그러면 "안 터졌으니 괜찮다" 는 반대 결론이 난다. 대신 파수병 값을
  두고 파괴자가 지나간 뒤에 훅이 불렸는지를 직접 보았다. 고치기 전 결과는 다음과 같다.

  ```
  test failure: a script must never receive OnUpdate after its own destructor ran
  ```

  즉 **크래시가 아니라 조용히 도는 쪽**이었다. 기존 테스트는 파괴를 루프 바깥에서만 해서
  이 자리를 재지 않았다.

  **고친 방법.** `Canvas::IterationGuard` 를 공개로 옮기고(Canvas 는 Tier E 라 스크립트
  타깃 include 경로에 없어 사용자에게는 여전히 안 보인다) `ScriptSystem` 의 훅 디스패치
  루프 셋(`OnUpdate`·`OnFixedUpdate`·`OnShutdown`)을 그것으로 감쌌다. 흐름 정리 지점은
  손대지 않았다 - `Framework2D` 가 고정 스텝마다와 시스템 갱신 뒤에 `FlushPendingDestroy`
  를 이미 D-45 가 말한 자리에서 부르고 있었다. **빠진 것은 가드 하나뿐이었다.**
  Debug·Release 양쪽 전체 테스트 통과.

- **A3. 실행 순서 정렬 기준이 구 엔진과 달랐다.** **구 엔진 그대로 되돌렸다(2026-09-15, 빡대리 결정).**
  갈리는 자리가 둘이었고 둘 다 실제로 닿는 길이었다.

  **(가) 형제 서브트리가 섞였다.** 구 엔진은 루트를 (레이어, 생성 순서)로 줄 세운 뒤 루트마다
  서브트리를 깊이 우선으로 내려간다(`AppendObjectScriptsInHierarchyOrder`). 새 코드는
  `(layerOrder, depth, instanceId)` 평면 정렬이라 A(자식 A1)와 B(자식 B1)가 A, **B**, **A1**, B1
  순으로 돌았다.

  **(나) 한 오브젝트 안의 차례가 갈렸다.** 구 엔진은 컴포넌트 배열 자리를 따르고
  `ProjectRule.md` §8 문구도 "컴포넌트 **부착 순서**" 인데 새 코드는 `InstanceId` 로 정렬했다.
  평소에는 같지만 **에디터에서 컴포넌트를 떼었다 되돌리면 갈린다** - D-85 가 원래 자리로
  보내는데(`ComponentCommands.cpp`) `Attach` 가 새로 만든 것이라 `InstanceId` 는 가장 크다.
  배열에서 첫째인 것이 실행은 꼴찌가 됐다.

  **고친 방법.** 깊이 우선 순회로 되돌렸다. 루트는 (레이어 합성 순서, `InstanceId`) 로 줄
  세우고 - `InstanceId` 가 생성 시각을 담으므로 그것이 구 엔진의 `GetCreationOrder` 다(D-9) -
  루트마다 서브트리를 통째로 내려간다. 오브젝트 안에서는 컴포넌트 배열 자리를 그대로 따른다.

  **자식은 정렬하지 않고 배열 자리를 따른다 - 구 엔진과 한 군데 다르다.** 구 엔진은 자식을
  `GetCreationOrder` 로 정렬했는데, 그 엔진에는 형제 자리를 바꾸는 길이 없어 배열 자리가 곧
  생성 순서였다. 이 엔진에는 `GameObject::SetChildIndex` 가 있고 계층에서 끌어 옮기면 그것이
  움직인다(D-84). 정렬해 버리면 사용자가 옮긴 자리를 실행 순서가 무시한다. 아무도 옮기지
  않았으면 배열 자리가 생성 순서이므로 구 엔진과 같은 결과다.

  재는 것은 `ScriptSchedulingTests` 의 `TestSiblingSubtreesDoNotInterleave` 와
  `TestScriptsInOneObjectFollowTheComponentSlotOrder` 다. 뒤의 것은 고치기 전 코드에서
  `[0]=1 [1]=2` 로 실패하는 것을 확인하고 넣었다.

- **A4. 부모의 `Transform2D` 를 끄면 자식 서브트리가 원점으로 튀었다.** **고쳤다(2026-09-15, 빡대리 결정).**
  `Transform2DSystem` 의 루트 판정이 "부모 Transform 이 없거나 **비활성이면** 내가 루트" 였고
  루트는 단위행렬에서 전파했다. 그래서 부모 오브젝트는 켜 둔 채 부모의 `Transform2D` 만
  끄면 자식 서브트리가 부모 월드를 잃고 원점 기준으로 옮겨 갔다. 구 엔진은 Transform 이
  `GameObject` 의 멤버라 끌 수 있는 물건이 아니었고 부모 유무만 봤다.

  **A4b — 갱신이 멈춘 Transform 이 `worldValid = true` 를 그대로 들고 있었다.** 시스템은
  비활성 Transform 을 건너뛸 뿐 캐시를 무효로 만들지 않았다. 그런데 계층 끌어 옮기기는
  `HierarchyCommands` 에서 "한 프레임도 돌지 않았거나 **꺼져 있는 오브젝트다**" 라고 적어 두고
  `worldValid` 로 그것을 가르려 한다. 그 기대가 지켜지지 않아, 꺼 둔 사이에 부모가 움직였으면
  철 지난 월드로 자리를 보존했다. 코드에 적힌 의도가 분명해 방향을 묻지 않고 함께 고쳤다.

  **고친 방법(선택: 서브트리를 통째로 건너뛴다).** 루트는 "부모가 없거나 **부모에 Transform2D 가
  아예 없을 때**" 다. 부모에 Transform 이 있는데 꺼져 있으면 이 노드는 루트가 아니고 어느
  루트에서도 닿지 않으므로 갱신되지 않는다. 갱신 전에 모든 Transform 의 `worldValid` 를 한 번
  내리고, 전파가 닿은 것만 다시 참이 된다. 그리기와 카메라가 `worldValid` 를 보므로 서브트리는
  화면에서 사라질 뿐 **아무것도 엉뚱한 자리에 나타나지 않는다.** `SetActive(false)` 가 서브트리를
  같이 누르는 것과 같은 모양이고, §8 의 "활성 판정은 `IsActiveComponent()` 단일 게이트" 와도 맞는다.

  **부모에 Transform 이 아예 없는 것은 꺼진 것과 다르게 둔다.** 물려받을 자리가 없으므로 그
  아래는 자기 로컬이 곧 월드다. 이쪽 동작은 바뀌지 않았다.

  재는 것은 `Framework2DSystemTests` 의
  `TestDisablingAParentTransformSkipsTheSubtreeInsteadOfMovingIt` 과
  `TestAParentWithNoTransformLeavesTheChildAtItsOwnLocal` 이고, 기존
  `TestTransformHierarchyPropagation` 에 캐시 무효 단언을 덧붙였다. 셋 다 고치기 전 코드에서
  하나씩 터지는 것을 확인하고 넣었다.

  ```
  test failure: a transform that stopped being updated must not stay marked valid
  test failure: a subtree under a disabled transform must not be marked valid
  test failure: the subtree must not be moved to the origin
  ```

- **A5. `Category` 어트리뷰트가 저장만 되고 아무도 읽지 않는다.** (확신 높음)
  `Reflection/Field.h` 의 `Attribute::Category`, `FieldAttributes::category`,
  `PropertyInfo::category` 가 다 있고 `HasEditInfo()` 도 그것을 센다. 그런데
  `InspectorPanel.cpp` 는 `category` 를 한 번도 읽지 않는다 — 붙여도 화면이 그대로다.
  구 엔진은 `EditorReflectionLabels::GetCategoryLabel` 로 `editor.category.*` 키를 찾아
  인스펙터를 묶어 그렸고 카테고리가 일곱 개 있었다. `Field.h` 주석이 "기존 엔진은 알 수
  없는 어트리뷰트를 로그 경고로 넘겨서 오타 난 `Range` 하나가 조용히 사라졌다" 고
  비판한 바로 그 모양이다.

- **A6. `Layer2D` 의 상태를 렌더가 읽지 않는다.** **블렌드·불투명도는 고쳤다(2026-10-06, D-279)** - 캔버스의 `Layer` 로 옮겨 렌더가
  읽고 `Layer2D` 에서는 지웠다. 패럴랙스·별도 텍스처는 여전히 읽는 곳이 없다. (확신 높음)
  `Layer2D` 는 블렌드·공간·불투명도·패럴랙스·별도 텍스처 다섯 값을 들고 있지만,
  `Framework2D.cpp` 의 생성·조회 말고는 어느 렌더 경로도 그것을 읽지 않는다. 구 엔진은
  레이어 블렌드가 실제로 돌고 테스트 프로젝트에 `LayerBlendTest.jcanvas` 가 있다.
  덧붙여 `ProjectRule.md` §7 은 `ScaleMode`·`AnchorToSafeArea` 도 `Layer2D` 소유라고
  적었는데 타입에는 그 둘이 아예 없다 — 문서가 코드보다 앞서 있다.

- **A7. `common.clear: 지우기` 가 D-91 금지 목록에 있는 말이다.** (확신 높음)
  `ProjectRule.md` §11.2 는 `붙이기`·`떼기`·`지우기`·`만들기`·`끝내기` 를 쓰지 말라고
  못박았다. `Localization/ko-KR.yaml` 의 `common.clear` 값이 `지우기` 이고, 쓰이는
  자리는 검색 칸의 지움 단추 툴팁(`Widget/Fields.cpp:91`)이다. 구 엔진 값은 `비우기`
  이므로 §11.2 의 "기존 엔진 한국어 표를 따른다" 와도 어긋난다. `[열림]` — 이 자리에
  둘 말을 정해야 한다.

- **A8. `ProjectFile.h` 머리말이 코드보다 엄격하다.** (확신 높음, 영향 작음)
  머리말은 "모르는 것을 만나면 추측하지 않고 줄 번호와 함께 실패한다" 고 적었는데,
  실제 파서는 모르는 블록과 모르는 키를 **조용히 건너뛴다**(`ProjectFile.cpp` 의
  `skipDeeperThan`). 실제 `.jproject` 를 열려면 건너뛰는 편이 맞으므로 고칠 것은
  머리말 쪽이다. **머리말을 고쳤다(2026-09-15).** 모르는 키는 건너뛰고, 형식이 틀린 것(탭·홀수
  들여쓰기·키 없는 항목·닫히지 않은 따옴표·`key: value` 아닌 줄·타입 불일치)만 줄 번호와 함께
  실패한다고 적었다. 코드는 그대로다.

- **A9. 쓰이지 않는 로케일 키 둘.** `list.empty`, `common.none` 은 어느 코드도 부르지 않는다.
  **지웠다(2026-09-15).** 키 상수와 두 로케일 표에서 함께 뺐다.

- **A10. 에디터 테스트가 한동안 불안정했다.** (실측, 2026-09-15) `[지켜볼 것]`
  같은 실행 파일을 여덟 번 돌렸더니 세 번 실패했고, **실패한 자리가 매번 달랐다.**

  ```
  test failure: the second element must be drawn as a node that can be opened
  test failure: the File menu must be named in the loaded locale
  test failure: the second row must have a handle to drag
  ```

  실패가 한 자리에 머물지 않고 옮겨 다니는 것은 테스트끼리 전역 상태(ImGui 컨텍스트·IO,
  또는 이름으로 찾는 창)를 나눠 쓰고 앞의 것이 남긴 것을 뒤의 것이 밟는다는 뜻이다.

  **잰 것을 그대로 적는다. 원인은 단정하지 않는다.**

  | 커밋 | 기계 상태 | 결과 |
  |---|---|---|
  | `5538a01` 그대로 | 옆에서 빌드가 돌던 중 | 8번 중 3번 실패 |
  | `5538a01` + A3·A1 변경 | 옆에서 빌드가 돌던 중 | 8번 중 6번 실패 |
  | `5538a01` + A3·A1 변경 | 한가함 | Debug·Release 각 5번, 전부 통과 |
  | `e304e08`(현재 HEAD) | 한가함 | 8번 전부 통과 |

  **다른 세션에서 같은 날 잰 것을 덧붙인다(2026-09-15).** 에디터 작업 쪽은 스크래치 워크트리에서
  따로 돌렸고, 실패는 **옆에서 다른 `JBroTests.exe` 가 돌고 있을 때만** 났다 - 빌드만 돌 때는
  나지 않았다. `b47a464` 의 자기 프로세스 창 찾기를 넣은 **뒤에도** 다른 테스트 프로세스가 돌면
  실패했으므로(둘째 줄), 창 이름 충돌은 원인 중 하나였을 수는 있어도 전부는 아니다.

  | 조건 | 결과 |
  |---|---|
  | 다른 `JBroTests.exe` 없이, 옆에서 MSBuild 만 돌던 중 | 연속 4번 통과 |
  | 다른 `JBroTests.exe` 가 도는 중, 창을 프로세스로 찾는 헬퍼 포함 | 5번 중 5번 실패, 자리는 매번 다름(끌기·클릭 자리) |
  | 다른 `JBroTests.exe` 가 끝나길 기다린 뒤 | 이후 회차 전부 통과 |

  **포커스는 아니다.** `EditorUI::PushInput` 에 FocusGained/FocusLost 를 찍는 프로브를 넣고 다른
  프로세스가 도는 중에 돌렸는데 포커스 이벤트가 한 번도 오지 않았다(테스트 창은 숨김이다).
  마우스는 `PostMessage` 로만 넣고 플랫폼은 메시지로만 읽으므로 남는 공유 자원은 GPU 다 - D3D12
  디버그 레이어와 GPU 기반 검증이 켜진 프로세스 둘이 한 GPU 를 나눠 쓴다. 단정하지 않고 적어 둔다.
  당장의 대응: 에디터 테스트를 돌리는 스크립트가 다른 `JBroTests.exe` 가 끝날 때까지 기다린다.
  **덧붙여, 헤더 레이아웃이 바뀐 커밋(`e304e08`)을 증분 빌드로 받았을 때 `Run-Time Check Failure #2 -
  Stack around the variable 'canvas' was corrupted` 로 첫 테스트에서 죽었고, `/t:Rebuild` 로 사라졌다.**
  다른 세션의 커밋을 받은 뒤에는 전체 다시 빌드한다.

  실패를 본 회차는 **전부 `b47a464`(이 프로세스의 창을 이름이 아니라 프로세스로 찾는다) 이전**
  이고 **전부 기계가 바쁠 때**다. 두 조건이 겹쳐 있어 어느 쪽이 고친 것인지 이 기록만으로는
  가를 수 없다. 그러니 닫힌 것으로 표시하지 않는다 - 바쁜 기계에서 다시 여덟 번 돌려 보면
  갈린다. 이것을 적어 두는 이유는 따로 있다: 조사 중에 **"인스펙터 x 필드"·"File 메뉴" 실패를
  작업 변경 탓으로 알고 두 번 쫓았다.** 통과 여부가 회차를 타면 `ProjectRule.md` §13 의
  "커밋 전 테스트 통과 확인" 이 아무것도 보장하지 않는다.

### B. 어긋남은 아니지만 구 엔진보다 못한 것

- **B1. 루트를 고르는 데 매 프레임 선형 탐색이 붙는다.**
  `Transform2DSystem::OnUpdate` 는 transform 마다
  `Canvas::FindComponentRaw<Transform2D>(parent)` 를 부른다 — 부모의 컴포넌트 배열을
  훑는 선형 탐색이다. 구 엔진은 `object.GetParent().IsValid()` 한 줄이었다.
  `ProjectRule.md` §9 의 "조회는 초기화 시점 캐시로 해결한다" 와 반대 방향이다.

- **B2. 컴포넌트 이름·카테고리의 한국어 표시가 통째로 사라진다.** `[열림]`
  구 엔진은 컴포넌트 17종의 한국어 이름과 카테고리 7종을 `ko-KR.yaml` 에 갖고 있었다.
  D-91 이 컴포넌트 이름을 타입 이름으로 고정한 것은 결정이지만, **카테고리까지 같이
  없어진 것은 그 결정이 다룬 범위가 아니다**(A5 와 짝이다). 카테고리 묶음을 되살릴지
  확인이 필요하다.

## Audit Snapshot — 2026-09-12

**그 시점의 기록이다.** 2026-09-12 에 코드와 테스트를 직접 대조해 적었고, 그 뒤의 에디터
작업(D-60, D-63~D-86)은 담지 않는다 - 현재 상태는 위의 `Editor Snapshot` 이다.
아래의 Stage·Review 체크리스트도 당시 스냅샷이라 지금을 증명하지 않는다.

- 현재 브랜치와 워크트리는 `main` 하나다.
- Renderer의 프레임 패킷 API, Canvas·참조·풀의 기본 구현과 버전형 스크립트 DLL 진입점은 코드와
  테스트가 존재한다.
- D-38에 따라 `JBro::Color`는 Core의 단일 정의를 사용한다. Framework2D의 기존 기본 흰색은
  소비자별 명시 초기화로 보존했고, `ScriptAPI.h`와 Framework2D 공개 헤더 결합 테스트가 통과한다.
- `String::Split`은 STL 컨테이너를 공개하지 않고 `Array<String>`을 반환한다. 기본으로 빈 필드를
  보존하고 `skipEmpty=true`일 때만 제외하는 계약을 공개 헤더 결합 테스트로 고정한다.
- `SafePtr.h`는 구 엔진 원본 477줄과 줄 단위로 대조했다. 이식본의 차이는 UTF-8 BOM과
  `namespace JBro` 여닫는 두 줄뿐이며 포인터·수명·캐스트 로직 차이는 0건이다.
- `TObjectPool<T>`의 32슬롯 청크는 생성자에서 받은 `JAllocator`로 할당·반환한다. 200개 생성 시
  7개 청크 할당, 풀 파괴 시 7개 반환, 첫 객체 주소 불변을 Debug/Release 테스트로 확인했다.
- 구 엔진의 `Utillity/Math`는 아직 이식되지 않았다. 현재 `Vector2`/`Rect`/`Matrix3x2`는 Framework2D,
  `Vector3`는 Framework3D, `Matrix4x4`는 Graphics에 분산돼 있다. 공통 수학 타입의 이름과 Core 입주
  범위를 확정하기 전에는 임시 타입을 정식 계약으로 간주하지 않는다.
- Framework3D의 기존 5개 타입은 `ComponentBase` 파생 컴포넌트가 되었고 Runtime Canvas를 사용한다.
  3D 전용 시스템과 렌더 추출은 아직 골격이므로 Framework3D 전체를 완료로 표시하지 않는다.
- D-40에 따라 차원 독립 `Canvas`와 공통 `Layer`를 JBroRuntime으로 옮겼다. D-41에 따라 블렌드·
  불투명도·공간·패럴랙스·별도 합성 텍스처 상태는 Framework2D의 `Layer2D`로 분리했다. Debug_Game3D
  링크에는 JBroRuntime과 JBroFramework3D만 포함되며 JBroFramework2D는 포함되지 않는다.
- 레이어 검색 실패를 `Array::Size()`와 비교하던 기존 오류를 `Array::InvalidIndex` 비교로 바로잡았다.
  파괴된 레이어의 조회·이동·재파괴·오브젝트 배정이 범위 밖 접근 없이 실패하는 테스트를 추가했다.
- D-5에 따라 `Ref<GameObject>`는 템플릿 정적 단언으로 컴파일을 거부한다. 일반 `Ref<T>`의 24B
  레이아웃 검증은 GameObject가 아닌 표본 타입으로 유지하며 음성 컴파일 프로브를 통과한다.
- Framework2D의 `ScriptSystem`은 아직 실행 구현이 없는 스텁이다.
- InstanceId 테스트는 4096 시퀀스를 검사하지만 서로 다른 생성기 세션의 난수 비반복은 검사하지 않는다.
- SDK/Dist 미러와 프로젝트 Templates는 현재 트리에 없다. 존재하기 전에는 관련 완료 조건을 충족한
  것으로 표시하지 않는다.
- draw.io XML 9페이지는 파싱과 연결 무결성을 확인했다. 설치된 draw.io 뷰어가 없어 렌더링 화면
  검수는 아직 증명되지 않았다.

## Open Decisions — 구현 전 빡대리 확인 필요

아래 항목은 구현자가 임의로 좁은 임시 구조를 선택하면 최종 방향을 바꾸므로, 빡대리가 계약을
확정한 뒤 Decisions와 `ProjectRule.md`에 함께 반영한다.

2026-09-12 구조 검토로 3·4·6·7·8이, 2026-09-14 에 1·2·5가 확정되어 Decisions로 옮겼다
(각 항목 끝의 `→ 확정` 참조). **열린 항목은 없다.**

1. **InstanceId 세션 10비트의 범위**
   현재 문구는 프로세스 시작 시 한 번 생성하는 난수를 뜻하지만 구현은 생성기 객체마다 다시 뽑는다.
   프로세스당 값 하나를 공유할지, 생성기마다 0~1023 안에서 비반복 값을 보장할지 결정해야 한다.
   프로세스 재실행 간 절대 비반복은 10비트 난수만으로 보장할 수 없어 비트 구성 또는 영속 상태 변경이
   필요하다.
   **→ 확정: D-59.** 프로세스당 값 하나를 공유하고, 한 실행 안에서의 비충돌만 보장한다.
2. **공통 수학 타입의 이름과 이식 순서**
   차원 독립 공개 타입을 JBroCore에 한 번만 정의한다는 소유권은 D-38로 이미 확정됐다. 여기서 정할
   것은 Core로 옮길지 여부가 아니라 정식 이름·필드 계약과 한 번에 옮길 범위다.
   구 엔진의 `Utillity/Math`에는 `Vector2T`/`Vector2`, `RectT`/`Rect`, `Size`, `Matrix3x2`,
   `Layout2D`가 있다. 신규 트리의 `Vector2`, `Vector3`, `Rect`, `Matrix3x2`, `Matrix4x4`를 한 번에 정식
   타입으로 통합할지, 구 엔진의 2D 타입부터 순차 이식할지 결정해야 한다. 순차 이식을 선택해도 남은
   차원 독립 임시 타입의 Core 통합 의무는 없어지지 않는다. `Layout2D`는 차원 의미가 있으므로
   Framework2D에 남기는 안이 기본 제안이다.
   **→ 확정: D-57.** 수학 타입은 Core 로 올리지 않고 2D·3D 모듈에 나눠 둔다.
3. **ScriptSystem 실행 순서와 변이 경계**
   구 엔진은 레이어 → 하이라키 → 오브젝트의 컴포넌트 부착 순서로 실행 목록을 만들고, 순회 중
   스크립트 생성·파괴가 목록을 무효화하지 않도록 재빌드와 파괴를 안전 지점까지 미룬다. 신규 Canvas는
   이 목록과 지연 변이 경계가 없다. 이 순서를 그대로 유지할지와 FixedUpdate/Update 뒤 flush 시점을
   확정해야 한다. H5의 DLL 리플렉션 생성·파괴 함수 없이 정적 부착 스크립트만 지원하는 구현은 완료로
   간주하지 않는다.
   **→ 확정: D-45.** 구 엔진 계약을 그대로 이식한다.
4. **ScriptAPI 한 줄 include의 실제 소유 위치**
   D-18은 `<JBro/ScriptAPI.h>` 하나만 허용하지만 현재 파일은 Core 경로에서 Runtime을 역참조하고
   Framework2D 공개 타입은 포함하지 않는다. 프로젝트 차원 선택이 같은 경로의 완성된 프렐류드를
   제공할지, 별도 ScriptAPI 빌드 단위를 둘지 결정해야 한다. 사용자가 Framework 헤더를 추가로
   include하게 하는 방식은 D-18을 수정하지 않는 한 채택할 수 없다.
   **→ 확정: D-42.** 각 Framework 모듈의 `Include/JBro/ScriptAPI.h`(같은 경로)로 이동한다.
5. **PixelPerfect 투영 계약**
   기준 해상도, pixels-per-unit, 정수 배율, 남는 영역의 letterbox/crop 정책을 정해야 한다. 현재
   `CameraProjection2D::PixelPerfect`는 존재하지만 시스템이 명시적으로 실패시키며 구현 완료가 아니다.
   **→ 확정: D-58.** 동작해야 한다. 세부 계약은 기존 엔진의 것을 읽고 따른다.
6. **프로젝트 수명의 에셋 소유자 이름과 역할**
   D-12는 `Manager` 명칭을 폐기했지만 현재 코드에는 `AssetManager`, `GetAssetManager` 및 관련 Context
   필드가 남아 있다. 메타데이터를 보관하는 `AssetRegistry`는 별도로 존재하고, 문서에는 사용자 호출
   표면인 `Service::AssetService`도 예고되어 있다. 에셋 로드·캐시를 소유하는 프로젝트 수명 객체를
   `AssetSystem`으로 개명하고 값형 `AssetService`를 앞에 두는 안을 기본으로 제안한다. `AssetRegistry`가
   로드 소유까지 합칠지는 수명과 공개 API를 바꾸므로 빡대리가 확정한다.
   **→ 확정: D-50.** `AssetSystem`(로드·캐시)과 `AssetRegistry`(메타데이터)를 분리 유지, 값형 `AssetService`.
7. **스크립트 리플렉션의 컨테이너 메모리 경계**
   `Allocator.h`는 호스트 할당기를 DLL에 바인딩한다고 설명하지만, 현재 `ScriptModuleLoadContext`에는 할당
   함수가 없고 `BindHeapAllocator` 호출도 0건이다. 또한 `String`은 `HeapAllocator`를 쓰지 않으므로 할당기
   함수만 ABI에 추가해도 스크립트 필드 전체가 안전해지지 않는다. D-37을 유지하려면 호스트는 DLL
   메모리의 C++ 컨테이너를 직접 조작하지 않고, DLL이 제공하는 필드 복사·편집·직렬화 연산을 통하는
   안을 기본으로 제안한다. 반대로 호스트가 직접 편집해야 한다면 `String`까지 포함한 공유 할당기 ABI를
   새로 설계해야 하므로 빡대리가 확정한다.
   **→ 확정: D-51.** 기본 제안 채택 — 호스트는 DLL 컨테이너를 직접 조작하지 않고 DLL이 제공하는 연산을 통한다.
8. **ScriptAPI의 실체 타입 노출 범위**
   `ProjectRule.md` §5는 `Canvas` 같은 구현 타입이 스크립트 헤더에 나타나지 않아야 한다고 규정하지만,
   §6은 `Ref<Canvas>`를 스크립트 참조 종류로 열어 두고 있다. 현재 `ScriptAPI.h`는 실체
   `GameObject.h`를 include하며 그 공개 표면에서 `Canvas* GetCanvas()`까지 보인다. 스크립트가
   `GameObjectHandle`과 서비스만 보게 할지, 실체 타입 선언은 보되 획득 경로만 막을지 확정해야 한다.
   이 결정 전에는 프렐류드 공개 표면을 완료로 표시하지 않는다.
   **→ 확정: D-42.** 스크립트는 `Canvas`·`GameObject` 선언 자체를 받지 않는다. 모듈 계층 분리로 강제한다. (→ D-375: 이름은 불완전 타입으로 보이되 쓸 수 없다로 갱신)

## Decisions

문서 초안과 다르게 확정한 사항이다. 초안보다 이 절을 우선한다.

### 모델

- **D-1. ECS 를 쓰지 않는다. 오브젝트-컴포넌트 모델이 확정이다.**
  `Entity` 정수 ID 없음, 컴포넌트는 다형성, 다중 타입 `Query` 없음.
  시스템은 `ForEach<T>` 로 타입별 컴포넌트 풀을 순회한다.
  **시스템은 `Ref<T>` 를 거치지 않는다** — 순회가 실체 참조를 그대로 주므로 해석 비용이 0 이다.
  순회 중 생성·파괴는 금지한다.
- **D-2. `World` 를 두지 않는다.**
  `Canvas` 가 오브젝트 풀 · 타입별 컴포넌트 풀 · Layer · 시스템을 직접 소유한다.
  수명 계층은 `Canvas` → `GameObject` 하나뿐. `Scene` / `SceneManager` 도 두지 않는다.
- **D-3. 부모·자식·레이어는 `GameObject` 의 멤버. Transform 은 컴포넌트로 유지.**
  기존 엔진 (2D-only) 은 Transform 을 멤버로 뒀지만, 신규 리포는 2D+3D 지원이라 다르다.
  `Component::Transform2D` (Framework2D), `Component::Transform3D` (Framework3D) 각각.
  GameObject 는 dimension 을 모른다. 어느 프레임워크가 로드됐냐에 따라 어느 Transform 을
  attach 할지 결정된다. 부모/자식/레이어는 dimension 무관이라 그대로 멤버로 둔다.
- **D-4. 엔진 내부 참조는 `SafePtr` 를 그대로 쓴다.**
  핸들로 바꾸지 않는다. `Utillity/SafePtr` 는 불가침이다.
  → **W-ref 가 SafePtr 를 이식하고 GameObject 리트로핏.**

### 참조와 식별자

- **D-5. 스크립트에 노출하는 참조는 두 가지뿐이다.** **D-302 로 바뀌었다** - 핸들은 `JBro::Handle` 에 엔진 타입과 같은 이름으로 있고(`GameObject`·`Transform2D`), 빌트인 컴포넌트도 핸들이며, `Ref<T>` 는 스크립트 전용이다.
  1. **`GameObjectHandle`** (16B) — GameObject 만 예외. `IF` 없이 안전 멤버 호출
     (`.Destroy()` / `.SetActive()` / `.GetComponent<T>()` 등). `operator->` 없음.
  2. **`Ref<T>`** (24B) — 그 외 모든 참조 (컴포넌트/스크립트/에셋/캔버스). 저장 · 직렬화용.
- **D-6. 스크립트별 핸들 타입을 코드 생성으로 만들지 않는다.**
  생성 전까지 사용자 코드가 컴파일되지 않아 스크립트를 막 작성한 시점에 편집기가 깨진다.
- **D-7. `Ref<T>` 의 접근자는 하나다.**

  ```cpp
  if (T* p = ref.Get()) p->Foo();   // 확인하고 쓴다
  ref->Foo();                        // 확인 안 하고 쓴다 — 무효면 크래시
  ```

  `operator->` 는 내부적으로 `Get()` 을 부르며 Debug assert 만 차이다.
- **D-8. `GameObjectHandle` 의 무효 접근은 로그 후 무시한다.**
  크래시도 예외도 절반 실행도 없다. 값을 돌려주는 접근만 실패가 드러나게 한다(`TryGetPosition`).
  무검사 경로(`Ref<T>::operator->`)는 이 보장을 하지 않는다. 선택은 사용자가 한다.
- **D-9. 영속 식별자는 `InstanceId`(`uint64` 하나)다.**
  `[42비트 ms][10비트 세션난수][12비트 시퀀스]`. 시간은 프레임당 1회 캐시.
- **D-10. `Ref<T>` 저장부는 24B POD.**
  `InstanceId ObjectId + InstanceId ComponentId + InstanceHandle Cached`.
  로드 직후 일괄 패치업해서 프레임 루프의 식별자 조회를 0 회로 만든다.

### 이름과 경계

- **D-11. 네임스페이스로 구분한다. 타입 접두사를 쓰지 않는다.**
  `JBro::Component` / `Asset` / `System` / `Service` / `Internal`, 나머지는 `JBro` 직속.
  `JBro::Game` 은 두지 않는다.
  예외 둘: 인터페이스 `I` 접두, private 멤버 `m_`.
- **D-12. `Manager` 명칭을 폐기하고 `System` / `Service` 로 나눈다.**
- **D-13. 컨텍스트는 셋이다.**
  `EngineContext`(호스트 전부) → `SystemContext`(DLL 은 받되 사용자엔 비공개) /
  `ServiceContext`(사용자 공개). 서비스 헤더는 시스템을 전방 선언만 하고
  실제 호출은 비인라인 `.cpp` 에 둔다.
- **D-14. DLL 경계는 게임 스크립트 하나뿐이다.**
  RHI 는 정적으로 시작. 두 번째 Windows 백엔드가 생기면 승격.
- **D-15. 2D/3D 배타성은 엔진 빌드가 아니라 사용자 스크립트 프로젝트와 게임 익스포트에만 적용한다.**
  엔진·에디터는 둘 다 포함. 2D 게임 실행 파일에 3D 코드는 안 들어간다.
- **D-16. 디바이스 로스트는 치명적 오류로 처리하고 종료한다.**
  대신 RHI 디바이스 포인터를 그래픽스 계층 밖으로 내보내지 않는다.
- **D-17. `GraphicsSystem` 을 폐기하고 `Renderer` 가 디바이스 부착을 흡수한다.**
  → **W-platform 담당 (JBroGraphics 안에서 신설).**

### 스크립트 표면

- **D-18. `ScriptAPI.h` 는 스크립트 DLL 이 include 하는 유일한 헤더다.**
  `using namespace JBro` 포함. 1-뎁스 네임스페이스 (`Component::Transform2D` 등) 는 유지.
  `SystemContext` 헤더는 include 하지 않는다 (사용자에게 시스템 노출 금지).
  → **W-host 담당.**
- **D-19. 게임 스크립트 클래스는 `JBRO_SCRIPT` 매크로로 선언한다.**
  `class` 로 적으면 컴파일은 되지만 에디터 코드 생성기가 grep 못 해서 목록에 안 뜬다.
  → **W-host 담당.**

### 이번 세션 종료 시점의 상태 재정의 (컨텍스트 압축 후 잊혔던 것들)

- **D-20. `F2. GameInstance 식별자 → InstanceId` 는 폐기.**
  신규 리포엔 `GameInstance` 클래스 자체가 없다. 대체: **GameObject 와 컴포넌트가 생성 시
  `InstanceIdGenerator::Generate()` 로 아이디 발급.**
- **D-21. `G7. using GameObject = CGameObject 별칭 제거` 는 폐기.**
  신규 리포엔 `CGameObject` 자체가 없다.
- **D-22. `D2. GraphicsApi/SurfaceHandle 을 Core 로 이동` 은 철회.**
  대체: `GraphicsApi` 는 RHI, `SurfaceHandle` 은 Platform. 의존은 `RHI → Platform` 방향.
- **D-23. `F5. 프레임 루프 식별자 조회 0회 확인` 은 스코프 축소.**
  프레임 루프 자체가 아직 없다. 대체: `Ref<T>::Get()` 캐시 히트 시 InstanceId 안 읽는지 유닛테스트.
- **D-24. `C5. Physics2D System/Service 분리` 는 크로스-워크트리.**
  `System::Physics2DSystem` (시뮬레이션) 은 W-framework, `Service::Physics2DService` (스크립트 노출)
  는 W-host.
- **D-25. `H4. LoadLibrary/HMODULE 은 코드에 없음` 은 크로스-워크트리.**
  `IPlatform::LoadDynamicLibrary` / `GetSymbol` / `UnloadDynamicLibrary` API 는 W-platform,
  스크립트 로더 소비는 W-host.

### 검토 3차에서 확정한 것

- **D-26. 활성 캔버스 가정. `GameObjectHandle` / `Ref<T>` 는 프로세스-전역 레지스트리로 해석한다.**
  Handle 은 16B 유지. `Canvas::CreateObject` 시 `InstanceId → GameObject*` 를 전역 레지스트리에 등록,
  `DestroyObject` 시 제거. 다중 캔버스 (에디터 미리보기) 는 명시적 캔버스 파라미터 API 로 예외 처리.
  → Unity 의 (자산 GUID = 영구) + (InstanceID = 활성 씬 런타임) 이원 구조와 동일.
- **D-27. `Context.h` 를 3개 파일로 분리한다.**
  - `Runtime/EngineContext.h` — 호스트 전용 (`EngineContext` 정의).
  - `Runtime/SystemContext.h` — DLL 은 include 하지만 `ScriptAPI.h` 프렐류드는 include 하지 않음.
  - `Runtime/ServiceContext.h` — `ScriptAPI.h` 프렐류드가 include. 사용자 노출.
  현재 B0 에서 한 파일에 셋을 모아뒀는데, `ScriptAPI.h` 가 include 하면 `SystemContext` 정의도 사용자
  TU 로 딸려온다. 파일을 나눠서 include 트리로 노출 범위를 강제.
- **D-28. `SystemContext` ABI 는 (c) 재빌드 강제 + (a) 버전 스탬프 안전망 조합.**
  게임 DLL 은 어차피 사용자 프로젝트마다 호스트와 함께 빌드되므로 재빌드가 자연스러운 규약.
  `SystemContext` 첫 필드는 `uint32 AbiVersion`. 호스트/DLL 이 다른 버전이면 로드 거부.
  런타임 함수 테이블(b) 은 매 프레임 호출되는 시스템에 함수 오버헤드가 곤란해서 채택 안 함.
- **D-29. Renderer 는 저수준 API 만 노출한다.**
  `BeginFrame` / `SetCamera` / `SubmitSprite` / `SubmitMesh` / `EndFrame`. `RenderWorld2D` /
  `RenderWorld3D` 같은 프레임 타입은 소비자 (Framework2D/3D 시스템) 가 자기 안에서 만들고
  Renderer 의 저수준 API 를 반복 호출한다. Renderer 가 `RenderWorld2D` 를 인자로 받으면 `JBroGraphics`
  가 `JBroFramework2D` 를 참조해야 하는 역방향 의존이 생겨서 안 됨.
- **D-30. `GetComponent<T>` 는 `GameObject::m_components` 선형 순회.**
  기존 엔진도 같은 구조 (`FindComponentRaw` 가 `m_components` 순회). n=5 기준 캐시-핫 배열 순회가
  해시맵 조회보다 빠르다. 시스템의 매 프레임 순회는 `Canvas::ForEach<T>` 를 쓰므로 GetComponent
  는 사용자 스크립트의 초기 캐싱 용도. 매 프레임 부담이 없다.
- **D-31. `GetComponent<T>` 는 첫 번째만 반환.** 여러 개 필요하면 `GetComponents<T>` (복수형).
  같은 타입 다중 컴포넌트 (B11) 를 지원하지만 첫 매칭을 조용히 반환하는 게 문서 명시된 계약.
- **D-32. D-29를 보정한다 — Renderer 저수준 API는 즉시 드로우가 아니라 프레임 패킷 수집이다.**
  `BeginFrame` 안에서 `BeginView / EndView` 로 카메라·출력 경계를 명시하고, Framework2D/3D 는
  자기 프레임 타입을 Graphics 에 노출하지 않은 채 `ArrayView` 로 스프라이트·메시 패킷을 일괄
  제출한다. Renderer 는 `EndFrame` 에서 컬링·정렬·에셋 해석·배칭·렌더 그래프 구성·커맨드 기록을
  수행한다. `SubmitSprite / SubmitMesh` 단건 API 는 같은 수집 경로의 편의 함수이며 RHI 를 즉시
  호출하지 않는다. 정상 프레임 경로에서 일반 힙 할당·문자열 생성/비교·`WaitIdle` 을 하지 않는다.
- **D-33. 사용자 커스텀 포스트프로세스는 Shader Graph 에셋으로 제공한다.**
  사용자용 Shader Graph 는 컴파일되어 Shader/Material 에셋과 바인딩 메타데이터가 되고,
  `PostProcessProfile` 이 실행 순서를 보관한다. Graphics 내부 Render Graph 는 패스 순서·렌더 타깃
  수명·배리어를 관리한다. 게임 스크립트에는 Renderer/RHI 또는 임의 GPU 콜백을 노출하지 않는다.
  단일 그래프는 기본적으로 입력 하나에서 출력 하나를 만들고, 여러 단계 효과는 Profile 이 연결한다.
  Bloom 처럼 내부 다중 패스가 필요한 그래프는 Shader Graph 컴파일 결과가 그 패스 구성을 가진다.
- **D-34. `ServiceContext`는 서비스 객체를 값으로, `SystemContext`는 좁은 시스템 인터페이스 포인터를 보관한다.**
  서비스 포인터는 사용자 코드에 null 검사와 수명 혼동을 퍼뜨리므로 채택하지 않는다. 구체 시스템 포인터는
  프렐류드 경계를 오염시키므로 채택하지 않는다. 두 Context는 첫 필드의 `AbiVersion`과 POD 경계를 유지한다.
- **D-35. GameHost의 `Skipped` 프레임은 플랫폼 이벤트 인지형 최대 16ms 대기로 제한한다.**
  정상 `Ready` 프레임은 기다리지 않는다. 무조건 `Sleep`하는 방식은 입력·창 종료 반응을 늦추고,
  아무 대기도 하지 않는 방식은 최소화·표면 일시 불가 상태에서 CPU를 소모하므로 채택하지 않는다.
- **D-36. 차원별 서비스는 선택된 Framework의 별도 값 Context로 제공한다.**
  Updates: D-13, D-27, D-34. Runtime의 세 Context는 공통 경계로 유지하고, `Physics2DService`는
  `Framework2DServiceContext`가 값으로 보유한다. 스크립트는 `GetFramework2DServices().Physics2D`로 접근한다.
  활성 프로젝트를 여는 호스트만 Framework의 스크립트 Context를 바인딩한다. 독립 미리보기 초기화는
  전역 바인딩을 바꾸지 않으며, 프로젝트 종료 시 시스템을 파괴하기 전에 바인딩을 해제한다.
  3D 전용 스크립트 타깃에서는 Framework2D include 경로가 없어 이 접근점 자체가 컴파일되지 않는다.
- **D-37. 스크립트 DLL은 단일 버전형 C 진입점과 확장 Context 블록으로 바인딩한다.**
  Updates: D-14, D-28, D-36과 H4의 기존 `JBroScriptModule_Register` 다중 심볼 설명.
  DLL은 `JBroScriptModule_GetApi` 하나를 내보내고, `ScriptModuleApi`의 ABI 버전·구조체 크기·필수
  Context 요구 목록을 호스트가 먼저 검사한다. 공통 `SystemContext`/`ServiceContext`는 고정 필드로,
  차원별 Context는 `TypeId + AbiVersion + Size + Data` POD 블록으로 로드 시 한 번 전달한다.
  Framework2D가 자기 TypeId·요구 버전·블록 생성과 해석을 내부 ABI 어댑터로 소유하므로 Runtime은
  Framework2D를 참조하지 않고 일반 Framework2D 서비스 공개 헤더도 Runtime 내부 계약을 노출하지 않는다.
  `Load`/`Unload` 함수 포인터는 DLL 수명 전환에만 쓰며 매 프레임 호출하지 않는다. `Load` 실패 시에도
  `Unload` 롤백 훅을 먼저 부른 뒤 DLL을 해제한다. 최초 성공 로드와 명시적 언로드, 이전 모듈을 내린
  모든 재로드 시도는 세대 변경으로 외부 캐시 무효화 신호를 만든다.
  DLL 경계로 C++ 가상 객체나 메모리 소유권을 넘기지 않는다. 구 엔진의 C++ 가상 모듈 객체는 컴파일러·
  CRT·할당자 ABI를 경계에 고정하므로 채택하지 않았고, Context별 내보내기 심볼 방식은 Framework가
  늘 때마다 Runtime 로더 수정과 부분 바인딩 실패를 만들므로 채택하지 않았다.
- **D-38. 차원 독립 공개 값 타입은 JBroCore에 한 번만 정의한다.**
  Framework는 같은 이름의 공개 타입을 다시 선언하지 않고 Core의 정식 타입을 include한다.
  임시 타입이 있던 상태에서 정식 타입을 이식할 때는 소비자 마이그레이션과 임시 정의 제거를 같은
  작업의 완료 조건으로 삼는다. `ScriptAPI.h`와 선택 Framework의 공개 헤더를 함께 컴파일하는 검증과
  공개 타입 중복 검사를 통과하기 전에는 이식을 완료로 표시하지 않는다. `Color`가 이 규칙의 첫 교정
  대상이며, 필드명과 기본값처럼 동명이지만 서로 다른 계약도 소비자별로 명시적으로 보존한다.
- **D-39. Windows의 스크립트 DLL은 원본과 같은 디렉터리의 일회성 섭도 복사본으로 로드한다.**
  Updates: D-25, D-37과 H6. Windows가 로드한 파일을 잠그는 동안에도 빌드 출력 경로를
  삭제·교체할 수 있게, `WindowsPlatform` 내부 핸들이 `원본경로.jbro.PID.순번.dll`을 소유한다.
  의존 DLL 탐색 위치를 바꾸지 않도록 원본과 같은 디렉터리를 쓰며, 로드 실패·재로드·언로드에서
  섭도 파일과 네이티브 핸들 래퍼를 함께 정리한다. 로드 중 원본 파일 삭제·재배치와 섭도 복사본
  개수를 실제 DLL 테스트로 검증한다. 별도로 빌드한 V1·V2 DLL을 교체해 내보낸 revision이
  1→2로 바뀌는 것까지 실측했다. `ScriptSystem` 실행과 연결한 `OnUpdate` 로그 변화는 H6에 남는다.
- **D-40. 차원 독립 `Canvas` 본체와 `Layer` 정체성은 JBroRuntime의 단일 정의로 둔다.**
  Updates: D-2, D-3, D-15와 D-38의 단일 정의 원칙. Framework별 Canvas 복제본을 만들지 않는다.
  오브젝트·컴포넌트 풀과 시스템 스케줄러는 공통 Canvas가 소유하고, Framework2D/3D는 선택된 차원의
  컴포넌트·시스템·렌더 추출만 연결한다. Runtime `Layer`에는 차원 독립 정체성과 소속 계약만 두며,
  블렌드·불투명도·패럴랙스·별도 합성 텍스처 같은 2D 상태는 Framework2D가 별도로 소유한다.
- **D-41. Framework2D의 레이어 합성 상태 타입은 `Layer2D`다.**
  Runtime `Layer`에는 식별자·이름·순서·표시 여부만 남긴다. `Layer2D`는 블렌드·불투명도·공간·
  패럴랙스·별도 합성 텍스처 상태를 보관하며 Framework2D가 소유한다. Runtime `Layer`와의 연결 저장
  방식은 Framework2D 내부 구현으로 두며 Runtime 공개 계약이나 직렬화 형식을 늘리지 않는다.
  공통 Layer에 2D 상태를 남기거나 Framework별 Canvas를 복제하는 방식은 채택하지 않는다.

### 2026-09-12 구조 검토에서 확정한 것

근거·대안·검증은 [structural-refactor-plan.md](./structural-refactor-plan.md) §2·§3에 있다.
판단 기준은 "나중에 바꾸는 비용이 큰 계약은 지금 확정한다"이다.

- **D-42. 모듈을 스크립트가 보는 층(Tier S)과 엔진만 보는 층(Tier E)으로 물리 분리한다.**
  Updates: D-18, D-27. Closes: Open Decision 4·8.
  Tier S = `JBroCore`, `JBroRuntime`(Component·Ref·GameObjectHandle·GameScriptBase·System/ServiceContext·ScriptModule·
  `Internal/InstanceRegistry`), `JBroFramework2D`(컴포넌트·서비스·`GameScript2D`·`Layer2D` 값 타입·
  `Internal/ScriptModuleContext`·`ScriptAPI.h`), `JBroAssetTypes`.
  Tier E = `JBroCanvas`(Canvas·GameObject·Layer·GameSystem·SystemScheduler),
  `JBroHost`(EngineInstance·IFramework·ScriptDLLLoader), `JBroFramework2DSystem`(시스템·렌더 추출·`Framework2D` 클래스),
  Graphics·RHI·Platform·Asset. 의존은 Tier E → Tier S 방향만 허용한다.
  `ScriptAPI.h`는 각 Framework 모듈의 `Include/JBro/ScriptAPI.h`에 두어 경로는 하나, 내용은 차원별이다.
  Tier S의 `ComponentBase::GetOwner()`·`GameScriptBase::GetGameObject()`는 `GameObjectHandle`을 반환하며,
  `GameObject*`를 돌려주는 접근은 `JBroCanvas`의 내부 접근 클래스(구 엔진 `CCanvasRuntimeAccess` 패턴)에만 둔다.
  `Canvas::GetComponent<T>(owner)`(`T*` 반환)는 같은 내부 접근 클래스로 옮기고 `FindComponentRaw`로 개명한다.
  기각: 프렐류드 음성 테스트만 늘리는 안(직접 include를 막지 못함), 한 모듈에 include 루트 둘(§3 빌드 단위 원칙과 충돌).
  `Internal/InstanceRegistry`는 Tier S다. `Ref<T>::Get()`과 `GameObjectHandle::Resolve()`가 레지스트리를 호출하고
  이 둘은 스크립트 DLL이 링크해야 하므로(D-44), 레지스트리가 Tier E에 있으면 DLL이 링크되지 않는다.
  `Canvas`는 레지스트리에 등록·해제하는 쪽이고 Tier E → Tier S 방향이라 문제가 없다.
- **D-43. 차원별 시스템 인터페이스는 확장 블록으로 전달하고 공통 `SystemContext`에는 차원 무관 시스템만 둔다.**
  Updates: D-34, D-36, D-37. `SystemContext::Physics2D`를 제거한다(`SystemContextAbiVersion` 3).
  Framework2D는 `Framework2DSystemContext`(Tier S `Internal/`)를 D-37 확장 블록으로 전달하고
  `Physics2DService.cpp`는 `GetFramework2DSystems().Physics2D`를 읽는다.
- **D-44. `InstanceRegistry`는 프로세스 전역·캔버스 무관이며, 스크립트 DLL에 로드 시 1회 바인딩한다.**
  Updates: D-26. `ScriptModuleLoadContext`에 `Internal::InstanceRegistry* Registry`를 추가한다(ABI 2).
  Runtime의 `InstanceRegistry::Get()`은 바인딩된 포인터를 반환한다. 호스트는 프로세스 시작 시 자기 인스턴스를,
  DLL은 `Load`에서 호스트 것을 바인딩한다. 포인터 1회 바인딩이므로 §6.2의 "매 프레임 함수 테이블 우회 금지"와 충돌하지 않는다.
  레지스트리는 캔버스를 모른다. 슬롯은 프로세스 전역이고 `InstanceId`는 프로세스 유일이므로 캔버스 두 벌(에디터 편집본+Play 사본)이
  공존해도 해석이 모호하지 않다. D-26의 "다중 캔버스 명시 파라미터 예외"와 보류 절의 "Canvas 두 벌이면 핸들 재검토"는
  **재검토 없이 성립**한다. `GameObjectHandle` 16B·`Ref<T>` 24B는 영구 고정이다.
  "어느 캔버스에 생성하는가"는 해석이 아니라 서비스 문제이며, 생성 서비스는 호출 스크립트의 소유 오브젝트에서 캔버스를 얻는다.
- **D-45. 스크립트 실행 순서와 변이 경계는 구 엔진 계약을 그대로 이식한다.**
  Closes: Open Decision 3. 실행 목록은 레이어 합성 순서 → 오브젝트 계층(부모 먼저) → 컴포넌트 부착 순서다.
  목록은 더티 플래그로 지연 재구축하며, 트리거는 스크립트 부착/분리·`SetParent`·레이어 생성/파괴/이동이다.
  순회 중 생성은 즉시 수행하되 목록에는 다음 프레임 반영, 순회 중 파괴는 지연 큐에 넣고 `FixedUpdate` 묶음 뒤와 `Update` 뒤
  두 지점에서 flush한다. 순회 깊이 가드(`ScriptIterationGuard`)는 `Canvas`가 소유하고 `Canvas::ForEach<T>`에도 적용한다.
- **D-46. `Layer`는 식별자(`LayerId`)와 합성 순서 캐시(`m_order`)를 분리해 갖고, 렌더가 순서와 가시성을 사용한다.**
  Updates: D-41(유지·보강). `LayerIndex`를 `LayerId`로 개명한다(단조 증가·재사용 없음·직렬화 값).
  `Canvas`는 Create/Destroy/Move에서 `ReindexLayers()`로 `m_order`를 갱신한다(구 엔진 `CGameLayer::m_index`와 같은 역할).
  렌더 정렬 키는 `(layerOrder, renderOrder, sourceId)`를 `std::uint64_t` 하나로 패킹하고, 비가시 레이어는 추출 단계에서 건너뛴다.
  `Layer2D`는 지연 생성한다 — `GetLayer2D(id)`는 살아 있는 런타임 레이어에 상태가 없으면 기본값으로 만들고,
  죽은 레이어면 스테일 엔트리를 지우고 `nullptr`을 반환한다. Runtime 공개 계약 변경 없음.
  구 엔진 `CGameLayer`의 잔여 필드 귀속: `ScaleMode`·`AnchorToSafeArea` → `Layer2D`,
  `SourceAssetGuid`·`KeepOnCanvasChange` → Runtime `Layer`.
  기각: Runtime `Canvas`에 수명 콜백 추가(D-41 위반, 등록 누락 시 재발), 가변 `Canvas` 접근 차단(D-42로 이미 해소).
- **D-47. 월드 변환 캐시는 `Component::Transform2D` 안에 둔다. `WorldTransform2D`는 폐기한다.**
  Updates: D-3(Transform은 컴포넌트 — 유지). `Transform2D`에 `world`·`worldRotation`·`worldScale`·`worldValid`를 두고
  시스템만 쓴다. `Transform2DSystem`은 `Canvas::GetHierarchyVersion()`이 바뀔 때만 부모 먼저 순서의 `Transform2D*` 배열을
  재구축하고, 매 프레임은 그 배열을 한 번 선형 순회한다(조회 0회, 재귀 없음).
  기각: 시스템이 `WorldTransform2D`를 자동 부착(사용자가 붙이지 않은 컴포넌트가 인스펙터·프리팹 diff에 나타남).
- **D-48. `ComponentBase`의 가상 함수 집합을 확정한다.**
  `~ComponentBase()`, `GetTypeId()`, `OnAttached()`, `OnDetached()`, `OnEnabled()`, `OnDisabled()`.
  스크립트 DLL이 파생하는 타입의 vtable은 ABI이므로 이후 추가는 D-28 재빌드 규약 위에서만 허용한다.
  `GameScriptBase`의 `OnCreate`는 `OnAttached` 뒤, `OnDestroy`는 `OnDetached` 앞에 온다.
  형제 컴포넌트 캐시는 `OnAttached`에서 잡고 `InstanceHandle`과 함께 저장해 프레임 시작에 세대 비교 1회로 검증한다.
- **D-49. `IFramework::Render()`는 `RenderResult { Submitted, NothingToSubmit, Failed }`를 반환한다.**
  호스트는 `Failed`만 치명으로 본다. `Framework3D`는 렌더 시스템이 생길 때까지 `NothingToSubmit`을 반환한다.
- **D-50. 에셋은 값 타입 모듈과 시스템 모듈로 나누고 `AssetManager`는 `AssetSystem`으로 바꾼다.**
  Closes: Open Decision 6. `JBroAssetTypes`(Tier S: `AssetId`·`AssetHandle`·`AssetMetadata`·`Asset::*`)와
  `JBroAsset`(Tier E: `AssetSystem` 로드·캐시 소유, 프로젝트 수명; `AssetRegistry` 메타데이터). 스크립트 표면은 값형 `Service::AssetService`.
  `AssetRegistry`는 로드 소유를 합치지 않는다.
- **D-51. `String`은 `std::string` 래퍼로 영구 확정하고 경계·핫 데이터에서는 금지한다.**
  `GameObject::m_tag` 이식 완료(2026-09-12). 원문은 `NameTable`이 보관하고 `NameId`는
  `MakeNameId(text)`로 표 없이 구할 수 있다. `NameTable`도 `InstanceRegistry`와 같은
  `Local`/`Get`/`Bind`를 가지며 `ScriptModuleLoadContext.Names`로 DLL에 바인딩한다(ABI 3).
  Closes: Open Decision 7(기본 제안 채택). POD Context·패킷·`Ref`·핸들·컴포넌트 공개 필드에 `String`을 두지 않는다.
  이름·태그는 인턴된 정수(`NameId = MakeStableTypeId(text)`)로 두고 문자열은 에디터·직렬화 계층이 보관한다.
  `GameObject::m_tag`가 첫 교정 대상이다. 스크립트 리플렉션 필드의 컨테이너 편집은 DLL이 제공하는 연산을 통한다.
- **D-52. 컨테이너 할당기 정책은 인스턴스를 가질 수 있어야 하며, 프레임 임시 배열은 `JMemoryContext.frame`을 쓴다.**
  구현됨(2026-09-12). 되감기 주체는 `Canvas::BeginFrame`이 아니라 `EngineInstance::Tick`이다 —
  프레임을 여는 쪽이 프레임 메모리를 소유하며, Canvas는 이 메모리를 소유하지 않는다.
  복사는 원본 정책을 물려받지 않고 대입은 받는 쪽 정책을 지킨다. 재해싱은 정책을 유지한다.
  아레나를 넘긴 요청은 기본 힙에서 받아 오고 그 블록도 되감기가 회수한다.
  `Array<T, Allocator>`·`Table<..., Allocator>`의 정책 타입에 `[[no_unique_address]]` 멤버로 상태를 허용한다.
  기본 `HeapAllocator`는 빈 타입으로 유지(크기 증가 0), `JAllocatorRef` 정책을 추가한다.
  `frame`은 `Canvas::BeginFrame`에서 리셋되는 선형 할당기다. 도입 시점은 단계 3의 첫 항목이다 — 프레임 임시 배열을 처음 쓰기 직전.
- **H5 리플렉션 — 생성·파괴 경로만 구현됨(2026-09-13).**
  `ScriptRegistry`(Runtime, `Local`/`Get`/`Bind`)에 DLL이 `{name, typeId, size, alignment, Construct, Destruct}`를
  등록하고 `Canvas::AttachScript(owner, name)`이 `ScriptPool`로 만든다. 로드 컨텍스트 ABI 4(`Scripts`).
  기존 엔진의 `CreateScriptFunc`가 캔버스를 받던 모양은 쓸 수 없다 — D-42의 Tier 분리 때문이다.
  **프로퍼티·인스펙터 메타데이터·직렬화는 아직 없다.** Open Decision 3은 생성 경로를 지목했고 그것은 섰다.
- **프로젝트 파일은 `.jproject`(YAML), 기존 엔진과 같은 키를 쓴다(2026-09-13).**
  `LoadProjectFile` / `EngineInstance::OpenProjectFile`. 읽는 범위는 기존 파일이 실제로 쓰는 부분집합이고,
  모르는 구조는 줄 번호와 함께 거절한다. 아직 읽지 않는 키 아래 블록은 들여쓰기로 건너뛴다.
- **D-53. 죽은 계약을 삭제하고 골격은 "미완"으로 명시한다.**
  삭제: `EngineContext`(`EngineInstance`가 그 역할), `RuntimeModule`/`Runtime.h`, `RefCategory::Canvas`·`Asset`,
  스켈레톤 스모크 3개, `TObjectPool::Slot::generation`, `GameObject::m_destroyContext`/`m_destroyCallback`.
  Audit Snapshot에 명시: `PrefabSpawner`·`AssetRegistry`·`AssetSystem::Load`·`ScriptSystem`은 선언만 있는 골격.
- **D-54. 성능 계약을 측정 가능한 형태로 고정한다.**
  Updates: D-32(패킷 필드 보강). 정상 프레임(스폰 포함)에서 힙 할당 0회, `InstanceRegistry` 영속 조회 0회를 카운팅 할당기·카운터로 단언한다.
  `TObjectPool`: ControlBlock을 구 엔진처럼 `m_freeBlocks`로 재활용하고 `Reserve`에서 미리 확보, `Destroy`는 청크 베이스
  정렬 배열 이진 탐색으로 슬롯을 찾는다. `GameObject`는 `m_activeInHierarchy`를 캐시하고 `SetActive`·`SetParent`가 전파한다.
  `Ref<T>::Get()`은 캐시 슬롯이 살아 있고 세대만 다르면 확정 사망으로 단락한다. `Table<InstanceId, …>`는 항등 해시를 쓴다.
  `SpriteSubmit`·`GpuSpriteInstance`의 `world`는 `Matrix4x4`가 아니라 아핀 6 + 깊이 1이다.
  구현형은 `SpriteTransform2D { float linear[4]; float translation[2]; float depth; }`(28B)이고 인스턴스 스트라이드는 44B다.
  셰이더는 `float4x4`를 조립하지 않고 두 내적으로 위치를 만든다. `MeshSubmit`은 `Matrix4x4`를 유지한다.
  `SpriteSubmit::renderOrder`는 렌더러가 읽지 않아 제거했다(D-53) — 정렬은 `RenderWorld2D`가 제출 전에 끝낸다.
  `depth`는 깊이 버퍼가 붙기 전까지 항상 0이며, 자리를 비워 둔 것은 그때 ABI를 다시 깨지 않기 위해서다.
  `RenderWorld2D`는 `(uint64 key, uint32 index)`를 정렬하고
  아이템은 제자리에 둔다. `Ref<T>`·`GameObjectHandle`은 `SafePtr`와 같이 메인 스레드 전용이다.
- **D-55. `ComponentBase::m_owner`는 `SafePtr<GameObject>`로 유지한다.**
  raw 포인터로 줄이면 8B와 역참조 하나를 아끼지만 §6의 명시 규칙을 바꾸는 일이다. private 멤버라 나중에 바꿔도 공개 계약이
  깨지지 않으므로(D-28 재빌드 규약) 지금 열지 않는다.

- **D-56. 게임 스크립트 언어를 자작하고 C++ 로 트랜스파일한다. 이름 JBroScript, 확장자 `.jscript`.**
  **아직 아무것도 구현하지 않았다.** 방향·근거·실측은 [tasks/jbroscript-plan.md](./jbroscript-plan.md) 에 있다.
  요지: 백엔드는 VM 이 아니라 C++ 소스이며 `ScriptDLLLoader`·`ScriptRegistry`·`ScriptPool`·Tier 분리·POD ABI 가 전부 그대로 쓰인다.
  리플렉션은 **형식 하나(`PropertyInfo`), 생산자 둘** 로 푼다 — 빌트인 컴포넌트는 C++ 매크로, 사용자 스크립트는 트랜스파일러.
  언어는 대체가 아니라 **추가 프론트엔드**다. C++ 스크립트 경로를 죽이지 않으므로 언어가 막혀도 엔진은 멀쩡하다.
  `PropertyInfo` 모양은 2026-09-14 에 확정했다(계획서 §8) — 타입의 사실은 `TypeDescriptor` 에,
  필드의 사실은 `PropertyInfo` 에 두고, 접근은 오프셋이 아니라 접근자 하나로 한다.
  **쪽지 보관함은 둘이다** — 빌트인 컴포넌트는 엔진 수명, 스크립트는 DLL 수명이라 한 그릇에 섞지 않는다.
  Open Decision 3 / H5 의 남은 절반(프로퍼티·인스펙터 메타데이터·직렬화)이 이 결정의 대상이다.
  **기존 엔진의 `JPROP` 스크립트 59건은 옮기지 않는다(2026-09-15).** 변환기도 만들지 않는다.
  남은 언어 결정(구현 언어·타입 범위·표현식·반환 타입·오류 처리·타입체커·API 투영)의 **제안**은
  계획서 §20 에 있고 아직 확정이 아니다.
  **2026-09-15 에 논의를 정리본 둘로 모았다.** 사용자 문법은 [jbroscript-syntax.md](./jbroscript-syntax.md),
  컴파일러 규칙은 [jbroc-rules.md](./jbroc-rules.md). 확정·제안·열림을 항목마다 표시했다.
  **빌트인 쪽 생산자는 2026-09-14 에 붙였다**(`JBRO_FIELD`, `7be6602`) — 계획서 §14.
  **보관함 둘과 2D 빌트인 부착도 2026-09-14 에 끝냈다**(`c64b8c6`, `ff94c69`, `b7354f2`) — 계획서 §15.
  `TypeDescriptor` 에 `fields` 가 생겨 구조체가 자기 필드로 말한다(88 → 96 바이트).
  **3D 빌트인 다섯도 붙였다**(`926491b`, 계획서 §16). 남은 것은 `ArrayOps`/`TableOps` 구현과
  직렬화(`.jcanvas`)다. 등록 함수의 반환값은 소비자가 없어 실패 경로가 변이로 잡히지 않는다(§16.3).
  에셋 참조는 `AssetId`(저장) + `AssetHandle`(해석된 런타임 값, 비저장)로 나눴다(`ff6b41f`, 계획서 §15.4).
  `AssetSystem` 이 스텁이라 **해석 패스는 아직 없다** — 로드가 실제로 생길 때 붙인다.
  **직렬화의 아래층(YAML 부분집합 읽기·쓰기)은 붙였다**(`e5cf75f`, `JBro/Host/Yaml.h`).
  기존 엔진의 `.jcanvas` 다섯 개를 실제로 읽고, 쓰는 모양이 그 파일들과 같다는 것을 테스트가 고정한다.
  **캔버스 저장도 붙였다**(`87d73d6`, 계획서 §17). 구조체는 이름 없이 나열하고
  (`TypeDescriptor::writeFieldsAsSequence`), 기존 엔진의 `.jcanvas` 는 읽지 않는다 —
  거기 있는 컴포넌트가 이 엔진에 하나도 없어서 읽어 봐야 거의 다 버려진다.
  **읽는 쪽도 붙였다**(`05ac54b`, 계획서 §17.5). `ComponentRegistry` 가 이름으로 컴포넌트를
  붙이고, 저장→로드→저장이 같은 글자를 낸다. 읽기는 모르는 필드·타입을 조용히 넘기지 않고
  어디서 멈췄는지 말한다. 3D 컴포넌트 다섯도 이름으로 붙는다(`8930c98`).
  **에디터가 `.jproject` 와 `.jcanvas` 를 연다**(`e076f96`) — 프로젝트를 열고, 씬을 읽고,
  돌리고, 저장하는 길이 UI 없이 한 번 관통한다. 차원(2D/3D)은 `.jproject` 에 적는 자리가
  없어서 호출자가 넘긴다. 그 과정에서 결함 둘을 고쳤다 — 여는 데 실패했을 때 빈 오류를
  돌려주던 것과, 프로젝트 파서가 `Key: ""` 를 `Key:` 로 착각해 그 키와 뒤따르는 줄을
  건너뛰던 것이다.
  **`#line` 디버그 매핑도 확인했다**(계획서 §13.3.1) — 주소에서 `.jscript` 의 줄을 정확히
  되찾는다. 다만 **그것은 절반이다**(§18): 그 줄에 서서 스크립트가 보이려면 이미터가
  ① 문장마다 `#line` 을 찍고 ② 이름을 1:1 로 두고 ③ 임시변수를 만들지 않아야 한다.
  셋을 안 지키면 지역 변수 창에 `jbro_tmp_0..8` 이 뜨고 중단점이 옆 줄에 선다(실측).
  그리고 이 실측은 **Visual Studio 기준**이다 — 자작 Code-OSS 포크에서는 MS C/C++ 확장이
  막혀 있고 오픈 대안은 PDB 지원이 약하다. 그쪽은 아직 열린 항목이다(§18.7).

- **D-57. 수학 타입은 차원별 모듈에 둔다. Core 로 올리지 않는다.** [뒤집힘: D-241]
  Closes: Open Decision 2. Narrows: D-38. Obsoleted by: D-241 (2026-09-27).
  `Vector2`·`Rect`·`Matrix3x2` 는 `JBroFramework2D/Math2D.h`, `Vector3` 는 `JBroFramework3D/Math3D.h`,
  `Matrix4x4` 는 `JBroGraphics/Renderer.h` 에 두는 현재 배치를 유지한다.
  D-38 의 "차원 독립 공개 값 타입"은 `Color` 처럼 **차원 의미가 없는 것**에만 적용된다.
  벡터·행렬은 차원이 곧 의미이므로 그 대상이 아니며, 2D 프로젝트가 3D 수학을 링크하지 않는다.
  대가: 2D 와 3D 를 모두 보는 코드(에디터·Graphics)는 양쪽 타입을 각각 받는다.
  변환이 필요하면 그 지점에 명시적으로 둔다.

- **D-58. `CameraProjection2D::PixelPerfect` 는 실제로 동작해야 한다.**
  Closes: Open Decision 5. 지금 `RenderBridge2D` 가 명시적으로 실패시키는 자리를 구현으로 바꾼다.
  세부 계약(기준 해상도, pixels-per-unit, 정수 배율, 남는 영역 처리)은 착수 시 기존 엔진의 것을
  먼저 읽고 따른다 — `.jproject` 때와 같은 이유로 두 번째 계약을 새로 만들지 않는다.

- **D-59. `InstanceId` 의 세션 비트는 한 실행 안에서의 비충돌만 보장한다.**
  Closes: Open Decision 1. 프로세스당 값 하나를 만들어 모든 생성기가 공유하고, 그 안에서 인덱스가 겹치지 않게 한다.
  실행 간 절대 비반복은 보장하지 않는다 — 10비트는 1024회 실행에 한 바퀴 돌며, 그것을 없애려면
  비트 폭을 늘리거나 영속 상태를 두어야 한다. 저장 파일이 세션을 넘어 ID 를 신뢰해야 할 때 다시 연다.

- **D-60. 에디터 UI 는 ImGui 로 하고, 외부 라이브러리는 소스째로 `ThirdParty/` 에 둔다.**
  Closes: 서드파티 정책이 없던 상태. Narrows: `<JBro/...>` include 규칙(외부 라이브러리는 예외).
  **왜 ImGui 인가**: 인스펙터는 매 프레임 프로퍼티 표에서 다시 그려지는 것이고, 이미모드가 그
  모양이다. 리테인드 UI 를 쓰면 뷰모델을 따로 들고 동기화해야 하며 그 둘이 어긋나는 버그가 생긴다.
  RHI 에 필요한 것(`SetScissor`·`SetViewport`·정점/인덱스 버퍼·텍스처·`DrawIndexedInstanced`)이
  전부 이미 있어 새로 뚫을 것이 없다.
  **Code-OSS 와 겹치지 않는다**: 씬 에디터는 네이티브, 코드 에디터는 Code-OSS 다. 씬 뷰를
  웹뷰에 넣으면 매 프레임 렌더 결과를 복사해 넘기고 입력을 되돌려받아야 하는데 얻는 것이 없다.
  둘은 파일(`.jproject`·`.jcanvas`·`.jscript`)로 대화한다.
  **소스째로 넣는 이유**: 빌드 재현성과 버전 고정. 대가는 리포 크기(ImGui 4MB).
  기존 엔진도 같은 방식이었다.
  **성능 규칙의 범위**: "매 프레임 도는 경로에 힙 할당·문자열 생성 금지" 는 **게임 프레임 경로**
  얘기다. ImGui 는 매 프레임 할당과 `std::string` 을 쓰며, 에디터 UI 는 그 규칙의 대상이 아니다.
  가져온 것은 코어뿐이고 **백엔드는 `JBroRHI` 위에 직접 쓴다** — `imgui_impl_dx12` 를 쓰려면
  RHI 가 감춘 D3D12 핸들을 도로 꺼내야 하고 그러면 추상화에 구멍이 생긴다.

- **D-61. RHI 는 텍스처와 샘플러를 슬롯에 직접 묶는다.** 바인드 그룹도 바인들리스도 아니다.
  ImGui 백엔드(D-60)를 쓰려다 렌더러에 **텍스처링이 아예 없다는 것**이 드러나 정한 것이다 —
  스프라이트 셰이더는 틴트를 돌려주고, RHI 에는 `TextureUsage::Sampled` 라는 enum 값만 있었지
  픽셀을 올리는 길도, 샘플러도, 묶는 길도 없었다. 스프라이트도 결국 필요한 기능이다.
  **모양**: `SetTexture(slot, texture)` / `SetSampler(slot, sampler)`. 슬롯 번호가 곧 셰이더의
  `t`/`s` 레지스터다. 기각: 바인드 그룹(지금 필요보다 크다), 바인들리스(`ImTextureID` 와 잘 맞지만
  초기 설정이 크다 — 나중에 옮기더라도 바뀌는 것은 백엔드와 셰이더이고 호출부는 한 줄이다).
  **파이프라인이 개수를 미리 선언한다**(`sampledTextureCount`, `samplerCount`). 루트 시그니처가
  파이프라인과 함께 만들어져 바뀌지 않으므로 그리기 직전에 알 수 있는 값이 아니다.
  선언한 자리를 비운 채 그리면 거절한다 — 통과시키면 셰이더가 남의 디스크립터를 읽는다.
  **디스크립터 링은 프레임 슬롯마다 갈라 둔다.** 겹쳐 도는 프레임이 아직 읽는 자리를 덮지 않게
  해야 한다. 샘플러 쪽은 프레임당 512 가 상한에 가깝다 — D3D12 가 셰이더 가시 샘플러 힙을
  2048개로 제한하고 그것을 프레임 수가 나눠 갖기 때문이다(`static_assert` 가 둘을 묶는다).
  **업로드는 GPU 를 기다리고 프레임 안에서는 거절한다**(`ReadTexture` 와 같은 계약).
  검증은 2x2 텍스처를 화면에 그리고 픽셀을 되읽어 네 텍셀이 제 사분면에 앉는지 본다 —
  디스크립터가 엉뚱한 자리에 가도 D3D12 는 아무 말도 하지 않는다.

- **D-62. 입력은 플랫폼이 이벤트로 모아 준다.** 매 프레임 읽어 가는 키 상태 배열이 아니다.
  ImGui 를 붙이려다 **플랫폼이 입력을 아예 안 만진다는 것**이 드러나 정한 것이다 —
  `WindowProcedure` 가 `WM_CLOSE` 하나만 보고 나머지는 `DefWindowProcW` 로 넘기고 있었다.
  **모양**: `IPlatform::GetInputEvents()` 가 지난 `PumpEvents` 가 모은 `JArrayView<InputEvent>`
  를 돌려준다. 다음 `PumpEvents` 가 그 목록을 비운다. `InputEvent` 는 20바이트 POD 다 —
  게임 DLL 경계를 넘는다. 기각: 폴링식 상태(한 프레임 안에 눌렀다 뗀 키와 글자 입력 순서가
  사라진다. 에디터의 텍스트 필드가 바로 그것을 필요로 한다), ImGui 가 `WndProc` 을 직접 훅
  (`imgui_impl_win32` 방식. 지금은 제일 짧지만 게임 입력을 나중에 또 만들게 된다).
  **키는 물리 키다.** `Key::A` 는 QWERTY 의 A 자리이지 그 키가 내는 글자가 아니다.
  글자는 `InputEventKind::Text` 로 따로 온다 — 같은 키가 배열에 따라 다른 글자를 내기 때문이다.
  **Win32 가 숨긴 것 셋을 넘어야 했다.** 좌우 Shift·Control 과 Enter·키패드 Enter 는 같은
  가상 키이고 스캔코드와 확장 비트로만 갈린다. 글자는 `TranslateMessage` 가 만드는 `WM_CHAR`
  로 온다. BMP 밖 글자는 UTF-16 반쪽 둘로 나눠 오므로 앞쪽을 들고 있다가 합친다.
  플랫폼 포인터는 창 클래스의 여분 슬롯(`cbWndExtra`)에 둔다 — `GWLP_USERDATA` 는 이미
  닫기 플래그가 쓰고 있다. 한 프레임 상한은 4096개이고 넘치면 버린다.
  검증은 창에 실제 메시지를 `PostMessageW` 로 넣고 펌프를 돌려서 본다 —
  `SendMessageW` 로 `WndProc` 을 직접 부르면 `PeekMessage` 와 `TranslateMessage` 를 건너뛰어
  실제로 도는 경로가 아닌 다른 경로를 재게 된다. 뮤테이션 15/15.

- **D-63. 에디터의 게임 뷰는 렌더 타깃 하나 차이다.** 렌더 경로를 따로 만들지 않는다.
  빡대리가 못박은 선이다 — *"렌더러가 최종 게임화면을 메인 렌더타겟에 전해주냐,
  에디터 뷰포트에 전해주냐 차이"*. 경로가 갈리면 에디터에서 보는 것과 실행했을 때
  보는 것이 달라지고, 그 어긋남은 한참 뒤에야 드러난다.
  기존 엔진도 같은 모양이다(`Render2DFrameDesc::Target`, null 이면 백버퍼).
  **모양**: `Renderer::BeginFrame(const FrameTarget&)`. 렌더러의 모드가 아니라 **인자**다 —
  같은 렌더러를 게임 실행에서는 백버퍼로, 에디터에서는 텍스처로 부른다.
  크기가 함께 간다: 뷰포트가 타깃 안에 드는지 재는 기준이 그것이고, 창 크기로 재면
  게임 해상도가 창보다 클 때 멀쩡한 뷰포트가 "화면 밖" 으로 거절당한다.
  **UI 는 같은 프레임 안에서 백버퍼에 얹는다.** `Renderer` 가 뷰를 다 기록한 뒤,
  제시하기 전에 `FrameOverlay` 를 부른다. 프레임과 커맨드 컨텍스트를 밖으로 꺼내지 않고
  불러들이는 이유는, 꺼내 주면 프레임을 여닫는 주체가 둘로 갈리기 때문이다.
  오버레이가 false 를 돌려주면 프레임을 버린다 — 반쯤 그려진 UI 를 내보내지 않는다.
  **그릴 것이 없는 프레임을 버리는 규칙(F-7)에 예외가 생긴다.** 에디터에서는 게임 화면이
  텍스처로 가서 백버퍼에 낼 것이 없는 것이 정상이고, 그 프레임을 버리면 UI 까지 사라져
  화면이 통째로 멈춘 것처럼 보인다. 오버레이가 걸려 있으면 버리지 않는다.
  `Renderer::GetDevice()` 를 연다. 에디터가 게임 뷰 텍스처와 자기 UI 파이프라인을
  만들어야 하는데 디바이스를 쥔 것이 렌더러뿐이었다. **리소스 생성·파기 전용**이다.
  기존 엔진에서 가져올 것 둘: 게임 뷰 RT 는 **프로젝트 해상도**로 만들고 패널에는
  레터박스로 붙인다(패널 크기로 만들면 창을 끌 때마다 재생성되고, 무엇보다 게임이 보는
  화면 크기가 에디터 창에 따라 달라져 `ScreenToWorld` 가 어긋난다). 그리고 게임 뷰 렌더는
  **매 프레임 opt-in** 이다 — 패널이 실제로 그려질 때만 다음 프레임용으로 요청을 다시
  켠다. 탭이 닫히거나 가리면 렌더가 멈추고, RT 는 파기하지 않아 다시 보일 때 이어진다.
  기각: 게임 화면 위에 UI 를 덮는 오버레이만 두는 안(게임 뷰를 패널 안에 넣을 수 없다),
  에디터가 프레임을 직접 여닫는 안(게임 실행과 에디터에서 루프가 둘로 갈린다).
  검증은 같은 스프라이트를 창(64x64)보다 큰 96x48 텍스처에 그려 백버퍼에 그렸을 때와
  같은 그림이 나오는지 보고, 다음 프레임을 타깃 없이 돌려 백버퍼로 돌아오는지 본다.
  호스트 쪽은 가짜 하니스로 네 상태를 밟는다 — 타깃 없음/있음, 빈 프레임을 오버레이
  없이/있게. 뮤테이션 6/6(타깃) + 7/7(오버레이).
  **매 프레임 opt-in 을 넣었다(2026-09-15).** `FrameTarget::recordViews` 가 거짓이면 렌더러는 그 프레임의
  뷰를 기록하지 않고 `RendererFrameStats::skippedViewCount` 로 센다(버린 것과 구분한다). UI 는 엔진 Tick
  보다 먼저 만들어지므로 게임 뷰 패널이 `ImGui::Image` 를 붙인 프레임에 `EditorApplication::RequestGameView()`
  를 부르고, `Tick` 이 엔진 Tick 직전에 그 플래그로 타깃을 다시 준다 - "다음 프레임용" 이 아니라 같은
  프레임이다. 닫힌 패널·다른 탭에 가린 패널은 `Begin` 이 거짓이라 `OnDraw` 가 불리지 않는다. 텍스처는 파기하지
  않는다. 호스트 계약 테스트 ⑤(렌더 패스가 열리지 않고 프레임은 제시됨)와 에디터 테스트(패널을 닫으면
  `skippedViewCount == 1`, 다시 열면 `viewCount == 1`)로 잰다. 뮤테이션 4/4(늘 기록, 요청 플래그 안 내림, 패널이 요청 안 함, 렌더러가 플래그 무시).

- **D-64. 그래픽 테스트는 검증 레이어가 조용한지까지 본다.** 픽셀만 보지 않는다.
  가드를 지워도 그림이 같아 뮤테이션이 죽지 않는 일이 두 번 나와서 정한 것이다 —
  하드웨어가 잘못된 호출을 조용히 주워 담고, 그 기계에서만 맞게 나온다.
  **모양**: `IRHIDevice::GetValidationErrorCount()`. D3D12 는 info queue 를 읽는다.
  세 가지를 지켜야 한다. **디버그 레이어는 프로세스 단위이고 첫 디바이스 전에 켜야 한다**
  (`EnableD3D12ValidationForProcess()`, `main` 맨 앞). 늦게 켜면 D3D12 가 아무 말 없이
  무시하고, 그러면 아무것도 안 세는 0 을 증거로 믿게 된다. **심각도는 꺼내는 쪽에서**
  거른다(쌓는 쪽에 걸면 저장되지 않아 나중에 볼 수 없다). **WARNING 까지 센다** —
  D3D12 는 인덱스 버퍼 초과를 WARNING 으로 낸다. 최적 클리어 값 권고(ID 820) 하나는
  제외한다: 패스마다 지우는 색이 달라 만들 때 정할 수 없고, 매 실행 섞이는 잡소리
  하나가 나머지 경고를 보지 않게 만든다.
  **GPU 기반 검증도 켠다.** 기본 레이어는 그릴 때 디스크립터 테이블의 리소스 상태를
  보지 않아서, 렌더 타깃 상태로 샘플링하는 것을 잡지 못한다. 이 스위트에서 약 5초를
  더 쓰고, 배리어 뮤테이션을 1/4 에서 4/4 로 올렸다.
  **손잡이가 도는지 자체를 재는 테스트를 둔다** — 인덱스 6개짜리 버퍼에서 12개를 그리고
  숫자가 올라가야 한다. 그것이 없으면 다른 테스트의 "조용했다" 가 전부 공허해진다.
  세는 김에 메시지도 찍는다: 숫자만으로는 다시 재현해서 디버거를 붙여야 한다.
  여기서 알게 된 것 하나 — **음수 시저는 D3D12 오류가 아니다**(뷰포트 경계 하한 -32768).
  `EditorUI` 의 clamp 는 D3D12 에서 아무것도 하지 않고, Vulkan 규격 때문에 남긴다.

- **D-65. 에디터는 실행 파일을 따로 갖는다(`JBroEditorHost`).** 게임 실행(`JBroGameHost`)과 나란히 둔다.
  화면에 띄울 길이 없어서 정한 것이다 — 그때까지의 확인은 전부 숨긴 창의 백버퍼를
  되읽는 것이었고, "칠해졌다" 는 알아도 "제대로 보인다" 는 몰랐다.
  인자로 프레임 수를 받으면 그만큼 돌고 끝난다. 사람 없이 띄워 보고 창을 캡처하려면
  그 손잡이가 있어야 한다.
  **켠 상태로 실제 화면을 확인했다**: 1280x720 창, `Game` 패널, 그 안에 640x360 게임 뷰가
  레터박스로. 창 크기를 700x900 으로 바꿔도 패널이 따라가고 비율이 유지된다.

- **D-66. `EditorUI` 의 정점·인덱스 버퍼는 프레임 슬롯마다 나눈다.**
  하나로 두고 매 프레임 덮어쓰고 있었다. `WriteBuffer` 는 매핑된 메모리에 그냥 memcpy 라
  **아무것도 기다려 주지 않는데**, 프레임은 셋까지 겹쳐 돈다 — 지난 프레임이 아직 읽는
  중에 다음 프레임이 덮어쓴다. 렌더러는 스프라이트 인스턴스 버퍼를 같은 이유로 이미
  슬롯마다 나눠 갖고 있었다.
  **나누는 열쇠는 프레임 슬롯이다.** 그 슬롯의 지난 프레임이 끝났다는 것은 RHI 가 이미
  보장한다. 그래서 오버레이가 슬롯을 함께 받고, `Draw(commands, frameSlot)` 이 그 슬롯의
  버퍼에 채운 뒤 그린다. **버퍼를 만드는 일은 프레임 밖에 남는다**(`CreateBuffer` 가
  프레임 안에서 거절한다) — 어느 슬롯이 쓰일지 알기 전이므로 `EndFrame` 이 전부 잡아 둔다.
  슬롯 수는 `IRHIDevice::GetFramesInFlight()` 에게 묻는다. 짐작하는 것은 백버퍼 포맷을
  짐작하는 것과 같은 실수다.
  **이 결함은 그림으로 잡히지 않는다.** 테스트가 느려서 겹치지 않기 때문이다. 대신
  두 가지를 붙잡았다: 프로브를 두 프레임 돌려 **두 번째**(슬롯 0 이 아닌) 프레임의 그림을
  보고, 렌더러 계약 쪽에서는 **연속 두 프레임의 슬롯이 달라야 한다**고 못 박았다.
  후자가 없으면 늘 0 을 넘기는 코드가 통과한다 — 0 에 쓰고 0 을 읽으니 그림은 맞다.

- **D-67. 프로젝트가 없어도 에디터는 그린다.** 호스트의 "그릴 것이 없으면 프레임을
  버린다"(F-7)에 두 번째 예외가 생겼다.
  첫 예외는 게임이 텍스처로 가서 백버퍼가 빌 때였고(D-63), 이번은 프레임워크가 아예
  없을 때다. 게임에게는 프로젝트가 없으면 그릴 것이 없는 게 맞지만, **에디터는 그때가
  메뉴와 프로젝트 브라우저가 필요한 때다.** 오버레이가 걸려 있으면 프레임을 연다.
  최소화와 프로젝트 정리 중은 그대로 건너뛴다 — 그릴 표면이 없거나 지금 내려가는 중이다.

- **D-68. 빌려 쓰는 디바이스는 먼저 죽을 수 있다.** `EditorUI::AbandonDevice()` 가 그 경우다.
  호스트는 렌더가 실패하면 **그 프레임 안에서 스스로 정리하고 디바이스까지 놓는다**.
  에디터 UI 가 그 디바이스로 만든 파이프라인과 텍스처를 뒤늦게 해제하려 들면 그 자리에서
  터진다 — 실제로 터졌고, 창을 닫는 **보통 경로**가 바로 그 길이다.
  `AbandonDevice` 는 아무것도 해제하지 않고 핸들만 버린다. 디바이스가 죽을 때 그 위의
  것들도 함께 죽었기 때문이다. 에디터는 `Tick` 이 거짓을 돌려주는 즉시 그것을 부른다.

- **D-69. 테스트 프로세스에서 단언은 대화상자를 띄우면 안 된다.**
  뮤테이션 한 번이 7분을 멈춰 있었고 교착인 줄 알았는데, ImGui 단언이 CRT 의
  중단/재시도/무시 창을 띄우고 사람을 기다리고 있었다. **사람 없이 도는 자리에서는
  멈춘 것과 실패한 것을 구분할 수 없다** — 이쪽이 터지는 것보다 나쁘다.
  `TestMain` 이 `_CrtSetReportMode` 로 단언을 stderr 로 보내고 중단시킨다.
  뮤테이션 도구도 함께 고쳤다: 테스트에 시간 제한을 두고, 원본을 기억해 두었다가
  되돌리는 대신 **`git checkout` 으로** 되돌린다. 기억해 두는 방식은 그 사이에 사람이
  고친 것을 지워 버린다(실제로 지웠다).

- **D-70. 에디터 패널은 레지스트리에 등록한다. 생명주기 훅은 다섯이다.**
  `EditorApplication::BuildEditorUi` 안에 `ImGui::Begin("Game")` 이 박혀 있어서 패널
  두 개째부터 안 되던 것을 고치면서 정했다.
  **모양**: `EditorPanel` — `OnCreate` / `OnDestroy` / `OnUpdate` / `OnDraw` / `OnMenuBar`.
  `AddPanel` / `FindPanel` / `GetPanelCount`. 같은 제목은 거절한다(ImGui 가 제목으로
  창을 식별해서 둘이 한 창을 나눠 쓴다).
  **훅이 다섯인 것은 재 봤기 때문이다.** 기존 엔진의 `IImWindow` 는 스물한 개를 두었고,
  그 위의 패널 열세 개가 override 하는 것을 세어 보니 `OnCreate` 16, `OnRenderStay` 16,
  `OnUpdate` 7, `OnDestroy` 6, `OnMenuBar` 5 였다. 나머지 아홉(포커스·렌더·클립의
  Enter/Stay/Exit)은 **패널 override 가 0건**이다. 나중에 넣는 것이 지우는 것보다 쉽다.
  **`OnUpdate` 는 닫혀 있어도 돈다.** 안 보인다고 멈출지는 프레임워크가 아니라 패널이
  정할 일이고, 열어 볼 때만 세는 통계 패널은 열어 보는 행위가 측정을 바꾼다.
  **도킹**: 창 전체를 덮는 dockspace. 처음에 전부 한 노드에 붙였더니 탭으로 겹쳐
  맨 위 하나만 보였다 — 그래서 패널이 `GetPreferredDock()` 으로 자기 자리를 말하고
  (Center/Left/Right/Bottom) 에디터는 여전히 어느 패널이 무엇인지 모른다.
  기존 엔진의 `InitializeDockLayout(dir)` 이 그 자리다. 기본 자리는 첫 프레임에 한 번만
  잡고 그 뒤로는 사용자가 옮긴 자리를 따른다.
  기각: 기존 21개 그대로(안 쓰는 훅 아홉을 지금 만들고 유지해야 한다),
  3개로 더 줄이기(기존 패널 6개가 `OnUpdate` 를, 4개가 `OnMenuBar` 를 쓴다).

- **D-71. 편집은 커맨드로만 한다. 드래그 하나가 되돌리기 하나다.**
  기존 엔진 `IEditorCommand` 를 그대로 따른다 — `GetName` / `Execute` / `Undo` / `Redo` /
  `TryMerge`. **`Execute` 가 성공해야 쌓인다**: 실패한 편집이 스택에 남으면 다음 Ctrl+Z 가
  일어나지도 않은 일을 되돌린다.
  **드래그 병합이 기존에서 가져온 가장 값진 부분이다.** 슬라이더를 끄는 동안 프레임마다
  커맨드가 생기는데 그것을 다 쌓으면 되돌리기를 백 번 눌러야 한다. `Execute` 는 값이 바뀐
  프레임에만 불려서 "손 뗀 순간" 을 볼 수 없는데, 마우스 왼쪽 버튼의 **누른 시간이 누르는
  동안 단조 증가하고 새로 누르면 0 으로 돌아간다** — 그 값이 줄었으면 새 덩어리다.
  인스펙터도 기즈모도 배선할 것이 없다.
  **저장 여부는 불리언이 아니라 판번호다**(`revision != savedRevision`). 고쳤다 되돌려도
  상태가 어긋나지 않는다. 기존은 문서마다 두었고(스프라이트·이펙트 편집기가 따로 있어서)
  여기는 캔버스 하나뿐이라 하나다.
  **인스펙터는 값을 직접 쓰지 않는다**: 스냅샷 → 위젯이 바꿈 → 도로 되돌림 → 커맨드로
  다시 적용. 쓰는 길이 하나로 남아야 되돌리기가 무엇을 되돌리는지 갈리지 않는다.
  Ctrl+Z / Ctrl+Y / Ctrl+Shift+Z(기존과 같은 배치). **텍스트 필드에 타자 치는 중이면
  건너뛴다** — 글자를 되돌려야지 씬을 되돌리면 안 된다.
  기존과 다른 점 둘. **커맨드가 하나다**: 기존은 바이트 복사용과 직렬화 스냅샷용을
  나눴는데(메모리를 소유하는 타입은 얕은 복사가 안 되므로) `ValueCodec` 이 그 구분을
  흡수했다. **스택에 상한(256)을 두었다**: 기존에는 없어서 오래 켜 두면 계속 자란다.
  검증은 유닛 6 + 마우스가 있는 것 1. 드래그 병합은 ImGui 컨텍스트가 있어야만 도는
  코드라 나머지가 못 미친다 — 렌더러 없이 컨텍스트만 세우고 버튼을 손으로 눌러
  네 가지를 봤다(드래그 3프레임=1항목, 뗐다 다시=새 항목, 드래그 중 다른 필드=안 합침,
  되돌린 직후=안 합침).

- **D-72. 커맨드는 오브젝트를 포인터가 아니라 에디터 번호로 가리킨다.**
  **삭제를 되돌리면 오브젝트가 새로 만들어진다.** 그 전에 쌓인 커맨드가 들고 있던
  포인터는 죽는다 — 옮기고, 지우고, 되살린 뒤에 그 옮김을 되돌리면 아무 일도 안 난다.
  사용자에게는 Ctrl+Z 가 고장 난 것으로 보인다.
  기존 엔진은 파일 직렬화용 GUID 가 이미 있어서 커맨드마다 그것으로 다시 찾았다.
  우리는 없으므로 **에디터가 자기 번호를 매긴다**(`EditorObjectRegistry`). 저장 파일에는
  나가지 않고 편집하는 동안만 산다. 되살릴 때 `Rebind` 로 **같은 번호에 다시 건다**.
  모르는 번호에는 걸지 않는다 — 지어내면 그 번호를 들고 있던 커맨드가 엉뚱한 것을 찾는다.
  **삭제 undo 는 스냅샷이다**(기존과 같다). 컴포넌트는 풀이 소유하고 되살리면 주소가
  달라지므로 바이트를 들고 있을 수 없다. 값은 코덱 글자로 뜬다.
  **나무는 평평하게 + ParentIndex** 로 뜬다 — `Array` 가 자기 타입을 품을 수 없기도 하고,
  캔버스 파일이 이미 같은 방식으로 계층을 적는다. 앞에서부터 만들면 부모가 늘 먼저 있다.
  프로퍼티를 등록하지 않은 컴포넌트 타입이 있으면 **삭제를 거절한다** — 되살려도 값이
  비므로, 조용히 잃는 것보다 낫다.
  아직 없는 것: 다중 선택, 복사/붙여넣기, 컴포넌트 추가·제거·순서 커맨드
  (기존에는 서른 개 가까이 있다).

- **D-73. 에디터 생김새는 기존 엔진에서 그대로 옮긴다.** **[D-245 가 대체함]** 비슷하게 새로 고르지 않는다.
  색 일흔 개와 치수(모서리 3.0, 탭만 각지게 + 위 선 2.5, 트리선, 도킹 분리선 1.0,
  `WindowMenuButtonPosition = None`, `WindowMinSize (60,30)`)는 눈으로 맞춰 가며 깎은
  값이다. 바꿀 이유가 생기면 그 이유를 `EditorTheme.cpp` 에 적고 바꾼다.
  글꼴도 malgun 15px, 오버샘플 3×3, `PixelSnapH` 로 같다. **다른 점 하나**: 기존은 한글
  자모·음절 범위를 손으로 넘겼는데 그때 ImGui 는 아틀라스를 미리 구워야 했기 때문이다.
  우리 백엔드는 `RendererHasTextures` 를 켜서 글자가 필요할 때 올라가므로, 범위를 적으면
  쓰지도 않을 글리프를 굽고 적지 않은 글자는 못 쓴다. 글꼴이 없는 기계는 기본 글꼴로
  떨어지고 그렇게 말한다 — 거기서 멈추면 글꼴 하나 때문에 아무것도 못 본다.
  아직 안 가져온 것: FontAwesome 아이콘 폰트(파일도 없고 아이콘 쓸 자리도 아직 없다).

- **D-74. 좁은 문자열 리터럴은 UTF-8 이다(`/utf-8`).**
  한글 이름을 넣어 보다 알았다. `/utf-8` 이 없으면 MSVC 가 좁은 리터럴을 **시스템 코드
  페이지**(한국어 윈도우에서 949)로 인코딩하는데, 우리가 글자를 넘기는 곳은 전부 UTF-8 을
  기대한다 — ImGui 도, `.jcanvas` 도, `NameTable` 도. 한글이 섞인 UI 문자열이 화면에서
  깨지고 컴파일러는 경고(C4566)만 하고 지나간다.
  기존 엔진은 모든 구성에 `/utf-8` 을 켜 두었다. `JBro.Common.props` 에 넣어 모든 모듈에
  적용한다.

- **D-75. 프레임 밖에서 명령 할당자를 되감기 전에, 그것을 쓰던 프레임을 기다린다.**
  에디터 뮤테이션을 돌리다 인스펙터를 훑는 테스트에서 디바이스가 날아가 찾았다.
  `DXGI_ERROR_INVALID_CALL`, **검증 레이어는 한 마디도 하지 않았고**, 매번 죽지도
  않았다 - API 호출만 보면 틀린 곳이 없는 GPU 타임라인의 사고라서 그렇다.
  `D3D12Device::WriteTexture` 는 프레임 밖에서 돌면서
  `m_commandAllocators[m_nextFenceValue % MaxFramesInFlight]` 를 그냥 되감았다.
  그 할당자를 GPU 가 아직 읽고 있으면 디바이스가 통째로 죽는다.
  `BeginFrame` 은 자기 슬롯의 펜스를 기다리고 `ReadTexture` 는 `WaitIdle` 로 흐름을
  비운다 - **여기만 빠져 있었다.**
  **이 길은 글꼴 아틀라스에 글자가 하나 늘 때마다 돈다**(ImGui 1.92 는 글리프를
  필요할 때 굽는다). 툴팁이 처음 뜰 때, 메뉴를 처음 열 때, 처음 보는 이름이
  인스펙터에 뜰 때다. 한가하면 할당자가 마침 비어 있어 멀쩡하고, 프레임이 밀려
  있을 때만 죽는다.
  고침은 되감기 전 `WaitIdle()`. 슬롯 셈이 `BeginFrame` 과 달라
  (`m_nextFenceValue` 대 `m_frameSerial`) 어느 슬롯이 걸릴지 모르고, 이 함수는
  어차피 아래에서 제 복사가 끝날 때까지 막는다.
  검증은 프레임마다 **아직 안 그린 한글 음절**을 그리는 패널로 300프레임이다.
  ASCII 는 이미 구워져 있어 이 길을 열지 못하고, 몇 프레임으로는 재현되지 않는다.

- **D-76. 삭제 커맨드는 반쪽 스냅샷을 거절한다.** 배열이 비었는지만 보아서는 모자란다.
  `Capture` 는 프로퍼티를 등록하지 않은 컴포넌트를 만나면 거짓을 돌려주는데
  (D-72), **부르는 쪽이 그 대답을 버리고 있었다.** 뿌리가 걸리면 배열이 비어
  걸러지지만, **자식**이 걸리면 뿌리 스냅샷은 이미 들어가 있어 안 비었다 -
  캔버스는 나무를 통째로 지우고 되돌리기는 뿌리만 되살린다. 자식은 영영 사라지는데
  커맨드는 성공했다고 말한다.
  닿을 수 있는 길이다: `Canvas::AttachScript` 가 붙인 스크립트도 `GetComponents()`
  에 들어오고 리플렉션 표는 없다.
  뜬 결과를 `m_captured` 로 들고 있다가 `Execute` 에서 함께 본다.

- **D-77. 뮤테이션으로 재고 나서 남는 것은 "죽일 수 없는 것" 과 "안 잰 것" 을 갈라 적는다.**
  에디터 구간에 71개를 돌렸다. 1회차 36개 중 13개만 잡혔고, 그 자리를 메우며
  진짜 버그 둘(D-75, D-76)이 나왔다. 최종으로 남은 넷은 **동치 뮤턴트**라고
  판단했고 근거는 이렇다 - 테스트를 지어내지 않고 여기 적는다.
  - `prop:an-empty-path-resolves`: `path.depth == 0` 을 빼도 루프가 돌지 않아
    `found` 가 널로 남고 그 아래 검사가 잡는다. 이른 탈출은 뜻을 적은 것이다.
  - `cmd:duration-equal-breaks-drag`: `<` 를 `<=` 로. 누른 시간은 프레임마다
    늘어나므로 같아지려면 `dt == 0` 이어야 한다.
  - `insp:widget-write-is-not-reverted`: 위젯이 쓴 값과 커맨드가 쓰는 값이 같다.
    되돌려 놓는 줄은 **쓰는 길을 하나로 남기는 뜻**이지(D-71) 값을 바꾸지 않는다.
  - `insp:readonly-edit-still-commits`: 읽기 전용 값은 `BeginDisabled` 안이라
    위젯이 "바뀌었다" 고 답할 수 없다. 저 조건의 `editable` 은 겹으로 두른 것이다
    (`insp:readonly-is-editable` 이 잡히므로 `BeginDisabled` 자체는 재고 있다).

- **D-78. 에디터 UI 계층(공용 위젯·로컬라이징·레이아웃)을 이식하지 않은 것은 누락이다.**
  화면을 띄워 놓고 사용자가 짚었다. 기능은 도는데 **기존 엔진이 깎아 놓은 UI 계층을
  통째로 건너뛰고** ImGui 원시 호출로 패널을 그리고 있었다. 규칙은 `ProjectRule.md` §11
  로 옮겼고, 여기에는 무엇이 있었는지와 실측을 적는다.
  **① 공용 위젯**: `Application/Editor/ImItem/` 에 20여 종 4,700줄이 있다.
  `ImListVirtual` 은 저장소를 모르는 목록이다 - 원소 접근을 콜백으로 받아 타입이 지워진
  리플렉션 `Array` 도 같은 UI 로 그리고, 추가·삭제·드래그 재정렬·읽기 전용이 그 안에 있다.
  **우리 `ArrayOps`/`TableOps` 가 비어 있는 것과 같은 자리다** - 목록 UI 를 새로 짤 이유가
  없었다. `ImTreeBegin` 은 행 사각형과 내용 사각형을 나눠 주어 행에 썸네일·배지를 얹게 한다.
  그 밖에 `ImAssetField`·`ImSearchBox`·`ImSectionHeader`·`ImStatusBadge`·`ImSplitter`·
  `ImValidationMessage`·`ImEnumCombo`·`ImDragScalar` 등이 있다.
  **② 로컬라이징**: `Loc::Text(key)` / `Loc::TextOr(key, fallback)`, 키는
  `EditorLocalizationKeys.h` 에 669줄. 기본 `ko-KR`, 폴백 `en-US`. 우리는 영어 리터럴을
  소스에 박아 두었다.
  **③ 레이아웃**: `ImGui::Utillity::FormLayout` 이 2열 표를 만들고 왼쪽 라벨, 오른쪽
  `SetNextItemWidth(-FLT_MIN)` 위젯을 둔다. **기존 인스펙터의 모든 위젯은 라벨을 `""` 로
  넘긴다** - 라벨은 표의 왼쪽 칸이 그린다. 우리는 위젯에 라벨을 넘겨 ImGui 가 오른쪽에
  붙이게 두었고, 좁은 패널에서 `orthographicSi…` 로 잘렸다.
  **한 값 한 줄**도 여기서 갈렸다. 기존은 잎사귀를 **타입으로 분기**해
  `Vector2`→`DragFloat2`, `Rect`→`DragFloat4`, `Color`→`ColorEdit4` 로 **한 줄**에 그린다.
  우리는 필드가 있으면 무조건 타고 내려가 색 하나가 네 줄을 먹었다. 우리 리플렉션에도
  이미 표시가 있다 - `TypeDescriptor::writeFieldsAsSequence`(`MakeVectorTypeDescriptor`)
  가 "같은 종류 값을 늘어놓은 구조체" 를 뜻한다.
  **닫기 단추는 확인해 보니 기억과 달랐다.** 기존 `CImWindow::HandleBegin` 은
  `IMWINDOW_FLAG_NO_CLOSE_BUTTON` 이 없으면 `&isVisible` 을 `ImGui::Begin` 에 넘긴다 -
  즉 **기본값은 X 가 있는 쪽**이고, 그 플래그를 세우는 곳은 `MainDockWindow` 하나뿐이다.
  그러니 기존에서도 도구 창에는 X 가 있었을 것이다. 다만 **창마다 고를 수 있어야 한다는
  것**은 맞고, 우리는 모든 패널에 일률적으로 달고 있었다. 사용자 확인이 필요한 자리다.

- **D-79. 에디터 공용 위젯은 `JBro::Widget` 네임스페이스에 옮긴다.** 이름의 `Im` 접두어는 뗀다.
  기존 엔진 `Application/Editor/ImItem/` 과 `Engine/Editor/ImGuiUtillity.h` 를 옮겼다.
  접두어를 떼는 것은 이 코드베이스의 규칙이고(`I` 와 `m_` 만 예외), 네임스페이스가
  그 일을 대신한다 - `Widget::List` 가 `ImList` 만큼 읽힌다.
  옮긴 것: `StyleScope`·`DisableScope`·`InvalidScope`·`IdScope`(스스로 되감는 스코프),
  `FormLayout`, `FieldLabel`·`SectionHeader`·`ValidationMessage`, `Tree`, `List`,
  `TextButton`·`IconButton`·`ActionButton`, `SearchBox`·`TextField`·`StatusBadge`·
  `Splitter`·`EnumCombo`·`DragInt`·`DragFloat`·`LoadingSpinner`·`CheckMark`.
  **그리는 규칙은 손대지 않았다.** 특히 `Tree` 는 기존이 `TreeNodeBehavior` 를 통째로
  다시 쓴 550줄이고, 눈으로 맞춰 깎은 값이라 이름만 바꿔 옮겼다.
  다른 점 셋. **`EnumCombo` 는 `magic_enum` 대신 리플렉션의 `enumNames` 를 쓴다** -
  같은 사실의 출처를 둘로 만들지 않는다. **아이콘 글꼴이 없어 글리프가 글자다**
  (FontAwesome 은 파일도 없다) - 글꼴이 생기면 넘기는 값만 바뀐다.
  **`Table` 을 다루는 `List` 덮개는 아직 없다** - 키를 받는 칸을 어떻게 그릴지가
  정해지지 않았고, 목록 위젯의 `drawAddRow` 자리가 그것을 위해 열려 있다.
  옮기지 못한 것: `ImAssetField`(에셋 시스템이 껍데기), `ImAudioBusField`·
  `ImAudioVisualizer`·`ImSpectrumVisualizer`(오디오가 없다), `ImPathField`·
  `BrowseFileButton`(파일 대화상자가 없다), `ImLayerHeader`(레이어 UI 가 아직 없다).

- **D-80. 화면에 나오는 글자는 키로 쓰고, 창의 정체는 번역하지 않는다.**
  `Loc::Text(key)` / `Loc::TextOr(key, fallback)`, 키는 `LocalizationKeys.h`,
  로케일은 `Localization/<로케일>.yaml`. 기본 `ko-KR`, 폴백 `en-US`(기존과 같다).
  **`Text` 는 못 찾으면 키를 내놓는다** - 빠진 자리가 화면에서 보여야 한다.
  `TextOr` 는 부른 쪽이 들고 있던 영어를 내놓고, 코드에 있는 것이 그것이라
  이쪽이 기본 쓰임새다.
  **패널 제목은 둘로 나뉜다.** `GetTitle` 은 번역하지 않는 안정된 이름이고
  `GetDisplayTitle` 이 보이는 이름이다. ImGui 는 창을 이름으로 식별하므로 제목을
  번역하면 언어를 바꾸는 순간 모든 창이 처음 보는 창이 되어 도킹 배치가 날아간다.
  창은 `보이는이름###안정된이름` 으로 연다 - `ImHashStr` 이 `###` 에서 해시를 다시
  세므로 앞쪽은 마음대로 바뀌어도 된다(기존 `CImWindow::GetImGuiLabel` 과 같은 수).
  **읽기에 실패하면 있던 표를 지우지 않는다.** 기존 엔진은 로케일과 폴백이 같은
  이름이고 그 파일이 없을 때 "폴백은 필요 없었으니 성공" 이 되어 빈 표를 깔았다 -
  화면의 모든 글자가 키로 바뀌는데 부르는 쪽은 참을 받는다. 테스트가 잡았다.

- **D-81. 인스펙터는 한 값을 한 줄에 그리고, 라벨은 위젯에 넘기지 않는다.**
  줄은 `Widget::FormLayout` 의 2열이다 - 왼쪽 라벨, 오른쪽 `SetNextItemWidth(-FLT_MIN)`.
  위젯에 라벨을 넘기면 ImGui 가 오른쪽에 붙이고 좁은 패널에서 **잘린다**
  (`orthographicSi…` 로 실제로 났다). 기존 인스펙터의 모든 위젯이 라벨을 `""` 로
  넘기는 것이 이 때문이다.
  **잎사귀가 전부 실수이고 넷 이하인 구조는 한 줄이다.** `Vector2`→`DragFloat2`,
  `Rect`→`DragFloat4`, `Color`→`ColorEdit4`(견본과 알파 막대). 필드가 있다고
  무조건 타고 내려가면 색 하나가 네 줄을 먹고, 사용자는 색을 고르는 대신 숫자를
  맞추게 된다. **주소를 모아서 넘긴다** - 실수 넷이 붙어 있다고 믿지 않는다.
  **한 줄에 안 담기는 구조는 같은 표 안에서 이어 그린다.** 값 칸에 표를 하나 더
  열면 안쪽 칸 폭이 바깥과 따로 놀고 이름이 두 번 나온다(그렇게 났다). 트리 마디를
  줄 전체에 걸치고 자식을 같은 표의 다음 줄로 낸다.
  보이는 컴포넌트 이름에서 `Component::` 접두어를 뗀다.

- **D-82. 컨테이너의 타입소거 조작을 채웠다.** 인터페이스만 있고 구현이 없었다.
  `ArrayOps` 는 `Array<T>`, `TableOps` 는 `Table<K,V>` 다. 표의 커서는 **원시 슬롯**을
  그대로 쓴다 - `Table` 에 이미 `IsSlotOccupied`/`KeyAt`/`ValueAt` 이 있었고 주석이
  "리플렉션의 타입소거 순회용" 이라고 적어 두었다. 순회 서수로 흉내내면 훑기가
  제곱이 된다.
  `RemoveAt` 은 뒤를 당긴다. 마지막 것을 끌어다 덮으면 순서가 깨지고, 순서가 있어서
  배열이다.
  `String` 에 설명자를 붙였다 - `Table<String, ...>` 의 키에 필요했고, 인스펙터의
  글자 칸에 실제로 닿는 타입이 그 전에는 하나도 없었다. 코덱의 `Assign` 이
  복사하는 것이 `ValueCodec::Assign` 이 존재하는 이유 그대로다.
  **배열 원소 편집은 아직 커맨드가 아니다.** 프로퍼티 길은 필드 번호의 나열이고
  원소 번호를 담으려면 길이 "필드인가 원소인가" 를 함께 들어야 한다 - 되살리기와
  직렬화가 같이 바뀐다. 늘리고 줄이는 것만 즉시 반영한다(D-71 의 예외).

- **D-83. 고른 것 전부에 편집이 미치고, 숫자는 델타로 간다.**
  기존 엔진 `CSetObjectTransformCommand` 를 따랐다 - 대상마다 시작값을 잡고
  델타만 누적하며, 되돌리기는 시작값으로 돌아간다.
  **숫자를 절대값으로 옮기면 안 된다.** 위치가 저마다 다른 셋을 골라 x 를 끌었을 때
  셋이 한 자리로 모이면 옮긴 것이 아니라 뭉갠 것이다. 델타가 없는 것(bool·enum·
  문자열)만 고른 값을 그대로 준다.
  델타는 **위젯의 쓰기를 되돌린 뒤에 잰다.** 되돌리기 전에 재면 위젯이 쓴 값
  자체가 델타가 된다.
  **묶는 쪽을 따로 두었다**(`CompoundCommand`). 기존은 대상 목록을 든 전용 커맨드였는데,
  기존에도 "단추 하나가 두 값을 바꾼다" 를 위한 커맨드가 따로 있었으므로 묶는 것을
  일반화하면 둘 다 덮는다. **전부 되거나 하나도 안 된다** - 중간에 실패하면 앞서
  적용된 것을 되돌린다(D-76 과 같은 이유).
  **`CanMerge` 를 커맨드 인터페이스에 더했다.** `TryMerge` 만으로는 묶음을 합칠 수
  없다 - 셋을 합친 뒤 넷째가 거절하면 절반만 합쳐진 상태이고 되돌릴 방법이 없다.
  먼저 전부 물어보고 전부 합친다.
  대상은 **(같은 타입, 같은 번째)** 로 고른다. 그 컴포넌트가 없는 오브젝트는 빠지고,
  조상이 함께 골라진 오브젝트도 빠진다(부모를 옮기면 자식은 따라 움직인다).
  뮤테이션 10개 전부 잡는다. 처음에 둘이 살아남았다 - **컴포넌트 번째를 무시해도**
  (대상마다 컴포넌트가 하나뿐인 테스트만 있었다), **되돌리기를 정순으로 해도**
  (서로 독립인 대상만 묶는 테스트뿐이었다) 아무 테스트도 울지 않았다. 둘 다 메웠다.

- **D-84. 계층에서 끌어 옮기면 부모·형제 자리·월드 위치가 한 커맨드로 함께 움직인다.**
  기존 `CMoveGameObjectInHierarchyCommand` 와 같은 자리다 - 셋은 드롭 한 번에 함께
  바뀌므로 커맨드를 나누면 되돌리기가 쪼개진다.
  **월드 자리를 지킨다**(기존의 WorldStay). 부모가 바뀌면 같은 로컬 값이 다른 월드
  자리를 뜻하게 되어, 안 고치면 놓는 순간 화면에서 튄다. 기존은 부모 월드 행렬을
  뒤집고 분해했는데, 우리 트랜스폼은 월드를 **이미 분해해서 들고 있어**(D-47)
  역행렬이 필요 없다 - 부모 월드 위치를 빼고, 역회전하고, 부모 크기로 나눈다.
  **런타임을 두 군데 손봤다.**
  `GameObject::SetParent` 가 옛 부모에서 뺄 때 `RemoveAllSwap` 이 아니라 `RemoveAll`
  을 쓴다. 마지막 것을 끌어다 덮으면 **부모를 바꾸는 것만으로 남은 형제들의 차례가
  흐트러진다** - 계층에 보이는 순서이고, 끌어 옮긴 것을 되돌려도 제자리로 오지 않는다.
  `SetChildIndex` / `FindChildIndex` 를 더했다. 기존 배열을 다시 늘어놓을 뿐 새
  상태를 만들지 않는다.
  **안 하는 것들**: 자기 밑으로 넣기는 아예 뜨지 않는다(거절당한 뒤 순서만 바뀌면
  반쯤 적용된 상태가 된다). 제자리 옮기기는 편집이 아니다. 월드 값이 아직 안 선
  트랜스폼과 크기 0 인 부모 아래에서는 짐작하지 않고 로컬을 그대로 둔다.
  **옮기는 것은 프레임이 끝난 뒤다.** 그리는 도중에 부모를 바꾸면 지금 순회 중인
  자식 배열이 그 자리에서 달라진다.
  **뿌리끼리는 차례를 못 바꾼다.** 뿌리의 순서는 캔버스 풀의 순회 순서이고 캔버스에
  순서라는 것이 없다. 주는 것은 UI 결정이 아니라 데이터 모델 결정이다 - 저장 파일의
  차례도 그것을 따라야 하므로, 사용자 확인 뒤에 한다.
  뮤테이션 10개 전부 잡는다. 처음에 둘이 살아남았고 **둘 다 테스트가 약해서였다.**
  형제가 셋일 때는 가운데를 빼면 밀어낸 것과 마지막을 끌어다 덮은 것의 결과가 같다 -
  넷이라야 갈린다. 그리고 옮길 자리를 늘 0 으로만 시험하면 "언제나 맨 앞에 꽂는"
  구현과 구분되지 않는다. 둘 다 고쳤다.

- **D-85. 되돌리기는 자리까지 되살린다. 프로퍼티 편집도 주소로 가리킨다.**
  배열 편집 설계(D-86)를 준비하다 결함 둘을 테스트로 재현했다.
  **① 프로퍼티 편집이 `SafePtr` 로 대상을 들고 있었다.** D-72 가 번호로 가리키게
  정했는데 `SetPropertyCommand` 만 남아 있었다. 고치고 → 지우고 → 삭제를 되돌리고 →
  고침을 되돌리면 옛 컴포넌트가 죽어 있어 **아무 일도 일어나지 않았다.** 이제
  `ComponentAddress`(오브젝트 번호, 타입, 같은 타입 중 몇 번째)를 들고 쓸 때마다 찾는다.
  주소는 프로퍼티 커맨드도 쓰므로 `ComponentAddress.h` 로 떼었다(컴포넌트 커맨드 →
  스냅샷 → 프로퍼티 커맨드로 include 가 돈다).
  **② 떼기를 되돌리면 컴포넌트가 맨 뒤에 붙었다.** 같은 타입이 둘이면 차례가 뒤바뀌고,
  그 전에 쌓인 편집의 "몇 번째" 가 **형제를 가리켜 값을 엉뚱한 컴포넌트에 썼다** -
  아무 일도 안 일어나는 것보다 나쁘다. 기존 엔진도 맨 뒤에 붙였지만 GUID 로 가리켜서
  드러나지 않았다. `GameObject::SetComponentIndex` / `FindComponentIndex` 를 더했고
  (D-84 의 `SetChildIndex` 와 같은 모양 - 밀어서 끼우고, 끝을 넘으면 끝), 떼기 커맨드가
  슬롯 번호를 적어 두었다가 되돌릴 때 그 자리로 보낸다. 스크립트 실행 순서는 슬롯이
  아니라 `InstanceId` 로 정렬하므로 바뀌지 않는다.
  기각: **`InstanceId` 를 스냅샷에 넣어 되살리고 그것으로 가리키기**(기존 엔진과 같은
  구조, 되돌린 오브젝트를 가리키던 `Ref<T>` 도 이어진다) - 캔버스에 "id 를 정해 붙이기"
  가 필요하고 D-72 의 번호 체계를 다시 정하는 일이라 이 결함 하나로 열지 않는다.
  **형제까지 떠서 전부 다시 붙이기** - 멀쩡한 형제가 새로 만들어져 `InstanceId`·주소가
  바뀌고 `OnDetached`/`OnAttached` 가 다시 돈다.
  뮤테이션 16개 중 14개를 잡았고, 남은 둘은 잴 수 없는 줄이라 지웠다. 커맨드 병합의
  레지스트리 비교(에디터 하나에 스택·레지스트리가 하나씩이다)와, 되돌린 뒤 "몇 번째" 를
  다시 세는 줄(되돌리기는 차례대로 오므로 같은 슬롯이면 같은 값이다). 처음에는 떼는
  것이 0번 슬롯인 테스트뿐이라 "언제나 0번에 꽂는" 구현을 가려내지 못해서, 앞에 다른
  타입을 두고 슬롯을 직접 확인하게 고쳤다.

- **D-86. 컨테이너 편집은 컨테이너 전체를 글자로 떠서 되돌린다.** D-82 의 "원소 번호를
  길에 담는다" 방향을 `Updates` 한다. **구현을 마쳤다(2026-09-15).**
  **길은 처음 만나는 컨테이너에서 멈추고, 그 아래는 컨테이너의 글자가 담는다.**
  `SetPropertyCommand` 의 잎사귀는 코덱을 가진 값이거나 컨테이너이고, 컨테이너의 글자는
  캔버스 파일과 같은 YAML 이다. 원소 값·추가·삭제·옮기기가 모두 "컨테이너 전체의 전과 후"
  다(기존 `CSetComponentSerializedPropertyCommand` 와 같다). 컨테이너 쓰기는 전부 되거나
  하나도 안 된다 - 못 읽으면 쓰기 전 글자로 돌려놓는다.
  **목록은 편집을 값이 아니라 연산으로 적는다**(`ListEdit`). 위젯이 원소에 쓴 값은 그 자리에서
  되돌리고 델타(실수·실수 묶음)나 고른 글자(bool·int·enum·문자열)로 적으며, 추가·삭제·
  옮기기는 적기만 한다. 다 그린 뒤 `MakeListEditCommand` 가 고른 대상마다 연산을 다시 적용해
  전후를 뜨고 한 묶음으로 실행한다(D-83). **연산이 다 맞지 않는 대상은 통째로 빠진다** -
  원소가 모자라 뒤 연산이 막혔는데 앞 연산만 남기면, 사용자가 한 적 없는 편집이 된다.
  **값을 YAML 로 쓰고 읽는 걸음은 한 곳이다**(`JBro/Reflection/ReflectedYaml.h`). 캔버스 파일에만
  있던 것을 JBroCore 로 옮겨 스냅샷·커맨드가 함께 쓴다. 배열은 시퀀스로, 표는 `Key`/`Value`
  맵의 시퀀스로 **키 글자 순으로** 적는다 - 슬롯 순서는 넣은 내력에 따라 달라서, 그대로 적으면
  내용이 같은 표가 다른 글자가 되고 되돌리기가 바뀌지 않은 것을 바뀌었다고 본다. 같은 키가
  두 번 나오면 실패다. 나열로 적는 원소(`Color`)와 배열 안의 배열은 기존 엔진 `.jcanvas` 가
  `Array<Vector2>` 를 적는 모양 그대로 대시만 있는 줄 아래에 적는다.
  기각: **길에 원소 번호 담기** - 길이 "필드인가 원소인가" 를 들어야 하고 깊이 4 가 모자라며,
  원소 추가·삭제·옮기기 커맨드 셋과 원소 스냅샷이 따로 필요하다. **주된 대상 하나에만 적용**
  (기존 엔진) - 여럿 고른 편집이 전부에 미친다는 D-83 과 어긋난다. 대가는 되돌리기 기록에
  배열 전체가 들어가고, 드래그 중 프레임마다 전체를 글자로 바꾸는 것이다.
  **고치며 드러난 결함 다섯**, 모두 테스트로 먼저 재현했다.
  (1) 스냅샷이 컨테이너를 **조용히 건너뛰어** 지웠다 되살린 배열이 비어 돌아왔다(D-76 위반).
  (2) 스냅샷이 잎사귀를 512바이트 고정 버퍼로 읽고 읽지 못한 값을 조용히 뺐다. 이제 크기
  제한이 없고, 뜨지 못한 값이 하나라도 있으면(구조체 안이라도) 캡처가 실패해 삭제·떼기가 거절된다.
  (3) `TableOpsOf` 가 키를 만드는 함수를 `CreateValue` 자리에 넣고 `CreateKey` 를 비워 두었다 -
  값을 만들라고 하면 키 크기의 객체가 나왔고, 테스트도 그 이름으로 키를 만들어 드러나지 않았다.
  (4) `YamlWriter::BeginSequence(nullptr)` 가 아무것도 적지 않고 돌아와 뒤따르는 닫기가 부모
  블록을 닫았다. (5) 인스펙터의 옮기기가 원소 주소를 받은 **뒤에** 배열을 늘려, 저장소가 옮겨
  가면 해제된 메모리에 썼다. 이제 늘린 뒤에 주소를 받고, 테스트는 용량을 원소 수에 딱 맞춘
  배열로 그 길을 밟는다.
  뮤테이션 30개(값 걸음 8·스냅샷 7·목록 편집 10·인스펙터 5)를 전부 잡는다. 처음에 일곱이
  살아남았다. 여섯은 테스트가 약해서 메웠고 - 같은 키가 두 번일 때 **이유**, 항목에 낀 다른 키,
  구조체 안에서 막힌 캡처, 반쯤 적용된 대상, 실수 묶음 원소 끌기, 도달한 값을 델타로 삼은 것
  (둘이 같은 만큼 틀리게 움직여도 통과했다) - 하나(삭제의 범위 검사)는 `RemoveAt` 이 이미
  보는 것이라 동치로 적지 않고 줄을 지웠다.
  **남은 것**: bool·int·enum 원소의 글자 옮기기와 목록 끌어 옮기기는 단위 테스트만 있고 마우스로
  재지 않았다. 필드를 가진 구조체 원소는 여전히 그리지도 옮기지도 못한다(코덱이 없어 `Assign`
  이 없다). 표 편집 UI 는 개수만 보인다. 스냅샷은 깊이 4 를 넘는 필드를 아직 조용히 건너뛴다
  (지금 닿는 컴포넌트는 없다).
  **(2026-09-15 추가) 깊이 4 를 넘는 필드는 이제 캡처를 실패시킨다.** 건너뛰면 떼기가 성공하고
  되돌린 컴포넌트에서 그 값만 기본값이 되는데, 캔버스 파일은 깊이 제한 없이 쓰므로 파일에 있는
  값이 되돌리기에서만 사라진다 - §11.5 "되살릴 수 없는 것은 하지 않는다" 그대로다. 넷째 칸
  잎사귀는 떼었다 되돌리면 돌아오고, 다섯째 칸이 있는 컴포넌트는 떼기가 거절된다
  (`TestRemovingIsRefusedWhenAValueIsTooDeepToAddress`). 뮤테이션 2/2(건너뛰기로 되돌림, 경계를
  한 칸 당김).
  **사용자 확인이 필요했던 자리**: `TableOpsOf` 의 키·값 만들기가 `new`/`delete` 를 직접 썼다.
  D-88 에서 풀었다.

- **D-87. 스크립트 편집기는 Code-OSS 포크 "JBro Script Editor" 이고 `.jscript` 만 다룬다.**
  계획·근거·단계는 [tasks/ide-plan.md](./ide-plan.md) 에 있다. **2026-09-15 에 P0 스파이크를 닫았고 P1(문법 강조
  확장)이 편집기 리포 `F:\Project\JBroScriptEditor` 에 섰다.** 포크 빌드는 아직 없다.
  **2026-09-29 에 그 리포를 엔진 리포 `source/JBroScriptEditor` 로 합쳤다(D-261).**
  D-60 의 "코드 에디터는 Code-OSS" 를 구체화한다. C++(빌트인 컴포넌트와 C++ 스크립트 경로)은
  Visual Studio 에서 편집하므로 C++ 언어 서비스는 넣지 않는다. C++ 스크립트 경로는 D-56 대로 남는다.
  **JBro 기능은 전부 내장 확장으로 만든다.** 코어 패치는 하되 제품 모양(기본 UI·배치·메뉴)에만
  쓰고 패치 하나에 바꾸는 것 하나를 이유와 함께 둔다. **무엇을 바꿀지는 D-102 에서 정했다(2026-09-16).**
  **확장 마켓플레이스는 연결하지 않는다.** 포크는 약관상 MS 마켓에 접속할 수 없고, 필요한 확장은
  편집기가 싣는다. ~~`product.json` 한 곳이라 되돌릴 수 있다.~~ **Code-OSS 는 `extensionsGallery`
  키를 아예 갖고 있지 않아 비울 것이 없다(D-102).** 열려면 그 키를 새로 적는다.
  **화면은 기본 한국어이고 로컬라이징을 전제로 한다**(D-80 과 같이 폴백은 영어). 원문은 영어로 쓰고
  한국어는 번역 파일이다. 본체는 내장 언어 팩, JBro 확장은 `package.nls`·`l10n` 번들, `jbroc` 진단은
  LSP 가 넘기는 `locale` 로 고른다. 마지막 것은 `jbroc` 설계에 들어가야 하는 요구 사항이다.
  **화면 언어 설정은 씬 에디터와 공유한다.** 둘 다 읽는 파일로 하며(D-60), 그 파일은 씬 에디터에
  사용자 설정 파일이 생길 때 정한다.
  **포크 빌드는 배포할 것이 생길 때 한다.** 그 전에는 확장을 일반 VS Code 에서 개발한다.
  ~~편집기 리포는 엔진과 분리하고~~(**D-261 이 대체: 엔진 리포 `source/JBroScriptEditor`**)(`JBroScriptEditor`, CLI `jbro-script-editor`), 언어 지식은
  엔진 리포의 `jbroc --lsp` 에 둔다. 그래서 문법 강조 외의 모든 기능이 `jbroc` 을 기다린다.
  기각: 전체 브랜치 포크(매달 병합 충돌), 포크 없이 VSCodium + 확장팩(제품 정체가 없다),
  clangd 로 C++ 편집 지원(범위 밖).
  **스파이크에서 확인한 결함 하나(2026-09-15)**: `Field.h` 의 `__FUNCSIG__` 파싱이 clang 형식을 읽지 못해
  clang-cl 23.1.1 로는 `JBRO_FIELD` 를 쓰는 파일이 컴파일되지 않는다(MSVC 대조군은 통과).
  jbroscript-plan §18.7 의 `clang-cl -gdwarf` 디버깅 경로를 쓰기 전에 고쳐야 한다. 실측은 ide-plan §4.1.

- **D-88. 타입을 모르는 저장소는 부르는 쪽이 준 자리에 만들고 지운다.** D-86 에 남긴 확인 자리를
  푼다(`Updates` D-86).
  `TableOps` 의 키·값 만들기가 `new` 로 만든 객체의 소유를 `void*` 로 넘겼다. §14 는 `new`/`delete` 를
  막고 `MakeOwnerPtr` 를 가리키는데, **`OwnerPtr` 는 이 계층에 과하다** - 객체마다 제어 블록을 힙에
  따로 두고, 참조 수가 원자적이지 않아 메인 스레드 전용이며, JBroCore 의 컨테이너·리플렉션 같은
  바닥이 소유 도구를 끌어오면 의존 방향이 거꾸로 선다. 게다가 소유를 놓는 길이 없어 `void*` 로 넘길
  수 없고, POD 가 아니라 스크립트 DLL 과 나누는 함수 표에 담을 수도 없다.
  **`Array`·`Table` 이 이미 답이었다.** 둘은 `SafePtr.h` 를 끌어오지 않고, 할당기에서 받은 메모리에
  `std::construct_at`/`std::destroy_at` 으로 원소를 만들고 지운다. 조작 함수를 `ConstructKey(자리)`·
  `DestructKey`·`ConstructValue`·`DestructValue` 로 바꿨고, 자리는 부르는 쪽이 설명자의 `size`·
  `alignment` 로 할당기에서 받는다. 만들고 지우는 코드는 표를 등록한 모듈 안에 남으므로 경계를
  넘는 것은 여전히 함수 포인터와 `void*` 뿐이다. §14 에 이 경우를 규칙으로 적었다 - `new`/`delete`
  금지와 `MakeOwnerPtr` 는 객체의 소유권 이야기이고, 타입을 모르는 저장소는 할당기와 제자리 생성이다.
  기각: **예외로 두고 `new`/`delete` 유지** - 규칙에 구멍이 생기고 표를 읽을 때 항목마다 소유가
  날 포인터로 돈다. **`OwnerPtr` 를 돌려주는 조작 함수** - POD 경계에 어긋나고 `OwnerPtr<void>`
  를 만들 수 없다(`T& operator*` 가 `void&` 가 된다).

- **D-89. 필드를 가진 구조체 원소의 목록을 그리고 고치고 옮긴다.** (①~⑤ 완료, `Updates` D-86)
  D-86 이 남긴 "구조체 원소는 그리지도 옮기지도 못한다" 를 푼다. 기존 엔진에는 옮겨 올 화면이
  없다 - 필드 타입이 18값 닫힌 enum 이라 사용자 구조체 원소가 아예 없었다(§11.4).
  사용자가 고른 방향(2026-09-15): **옮기기는 원소 타입을 아는 `ArrayOps::Move`**, **원소 행은
  접기 마디이고 기본은 접힘**, **원소 안의 배열·표는 이번에 개수만 보여 주고 고치지 않는다.**
  단계: ① `ArrayOps::Move` ② `ListEdit` 에 원소 안의 필드 길 ③ 목록 위젯 행이 내용 높이를 따른다
  ④ 인스펙터가 그리기와 커밋을 나눠 원소 안에서도 같은 잎사귀 규칙을 쓴다 ⑤ 마우스 테스트·
  스크린샷·뮤테이션.
  **① 에서 진짜 결함이 나왔다.** 옮기기가 원소 코덱의 `Assign` 을 빌렸는데, 필드로 말하는
  타입(`Vector2`·`Color`)에는 코덱이 없다 - **`Vector2`·`Color` 목록을 끌어 놓으면 대상이 전부 빠지고
  아무 일도 없었다.** 옮기기 테스트가 `Array<float>` 뿐이라 드러나지 않았다. `ArrayOpsOf<T>` 가
  `std::rotate` 로 제자리에서 돌리게 했고, 끝에 임시 자리를 늘리던 수(늘기 전 주소가 죽던 위험)도
  함께 없어졌다. `ArrayOps` 가 48 에서 56 바이트가 되어 경계 단언의 잰 값을 고쳤다 - 지금은
  스크립트 DLL 이 리플렉션 표를 받지 않으므로 양쪽 레이아웃이 어긋날 곳은 없다.
  테스트는 수정 전에 `Color` 옮기기에서 실패했다. 조작 함수는 내용이 밖에 있는 `String` 원소로
  잰다(얕게 옮기면 두 자리가 한 버퍼를 든다). 뮤테이션 6/6 - 뒤로 옮길 때 한 칸 모자람, 앞으로
  옮기기가 아무것도 안 함, 끝을 넘는 목적지·출발지 받아들이기, 옮기지 않고 성공이라 말하기,
  출발지와 목적지 뒤바꾸기. 끌어 옮기기를 마우스로 재는 것은 ⑤ 에 남았다.
  **② 원소 안의 필드 길.** `ListEdit` 에 `fieldPath[4]`·`fieldDepth` 를 더했다. 적용은 원소의 필드를
  따라 잎사귀까지 내려가 숫자면 델타를, 아니면 글자를 쓴다. 안쪽 배열·표와 필드를 더 가진 구조체는
  코덱이 없어 거절되고, 원소나 길이 맞지 않는 대상은 지금처럼 커맨드에서 빠진다. 테스트는 종류가
  섞인 원소(실수·bool·색·안쪽 구조체·안쪽 배열)로 재고, 컴포넌트 두 개에 한 되돌리기로 닿는지와
  고치지 않은 필드가 목록 전체의 글자를 타고 온전히 돌아오는지를 본다. 수정 전에는 첫 델타에서
  실패했다. 뮤테이션 7/8 - 길 무시, 없는 필드 받아들이기, 잎사귀를 지나 내려가기, 타입·주소가
  원소에 머물기, 원소의 코덱·숫자를 읽기. **살아남은 하나는 길이 상한 검사다.** `fieldPath` 밖을
  읽지 않게 막는 줄인데, 이 레이아웃에서는 배열 바로 뒤가 `fieldDepth` 자체라 검사를 빼도 결과가
  같다 - 관찰할 수 없지만 메모리 안전 때문에 지우지 않는다.
  **④ 에서 정할 것.** 목록을 글자에서 읽으면 원소를 기본값으로 다시 만들고 글자에 있는 필드만
  채운다(`ReadArray`). 그래서 원소 안의 `NoSerialize` 필드는 고쳐도 글자가 같아 편집이 빠지고,
  목록을 편집하거나 되돌릴 때마다 기본값으로 돌아간다. 원소 안에서는 읽기 전용으로 그리는 것이
  맞아 보인다 - 저장하지 않는 값은 되살리지 않는다는 스냅샷의 전제와 같다.
  **③ 목록 행이 내용 높이를 따른다.** 목록 위젯이 행마다 그린 뒤 커서를 한 줄 높이의 배경 자리
  끝으로 되돌려, 여러 줄을 그리는 행 위에 다음 행이 겹쳤다. 되돌리는 줄을 지웠다 - 손잡이 줄이
  이미 한 줄 높이를 차지하므로 한 줄짜리 행은 전과 같은 자리에 온다. **에디터 스크린샷
  (`editor_list`·`editor_inspector`)을 고치기 전후로 찍어 한 바이트도 다르지 않음을 확인했고**, 그때
  잰 한 줄 행 사이 틈(4)을 테스트에 박았다 - 모든 행에 같은 만큼 틈이 늘면 "키 큰 행 뒤의 틈이
  짧은 행 뒤와 같다" 는 비교로는 드러나지 않는다. 배경과 끌기 자리는 여전히 첫 줄만 덮는다.
  뮤테이션 2/2(한 줄 높이로 되돌리기, 모든 행 1픽셀 키우기).
  **④ 를 시작하다 두 번째 진짜 결함이 나왔다: `Vector2`·`Color` 필드 편집이 커맨드를 거치지 않았다.**
  인스펙터는 커밋 전에 코덱으로 전 글자를 떴는데, 한 줄 숫자 묶음에는 코덱이 없어 뜨지 못했고
  뜨지 못하면 커밋을 건너뛰었다 - 위젯이 쓴 값이 그대로 남았다. `Transform2D.position`·`scale`,
  `SpriteRenderer2D.tint`·`pivot`·`size`, 콜라이더 `offset`·`size` 를 끌면 **되돌릴 수 없었고 여럿
  골라도 주된 것만 움직였다**(D-71·D-83 위반). 여럿 고른 편집 테스트가 실수(회전)만 끌어서
  드러나지 않았다. `SetPropertyCommand` 는 "가지는 잎사귀가 아니다" 로 `position` 을 거절하도록
  테스트로 박혀 있었다.
  사용자가 고른 방향(2026-09-15): **한 줄 숫자 묶음을 잎사귀로 받는다.** 글자는 컨테이너처럼 값
  전체의 YAML 이고(D-86 과 같은 걸음), 대상마다 커맨드 하나이며 길 깊이를 더 쓰지 않는다. 칸
  (`position.x`)으로 내려가는 길도 그대로 잎사귀다 - 스냅샷이 칸마다 뜬다. 가지의 예는 한 줄에
  담기지 않는 `world`(`Matrix3x2`, 실수 여섯)로 바꿨다. 인스펙터는 코덱 대신 커맨드의
  `ReadValue`/`ApplyValue` 로 뜨고 되돌린다. 기각: **실수 칸마다 커맨드** - 규칙은 그대로지만
  대상마다 커맨드가 2~4개이고, 드래그 병합이 칸 수에 묶이며, 구조체 안의 `Rect` 처럼 깊은 곳은
  길 깊이 4 를 넘는다.
  UI 테스트(`TestAVectorFieldEditsThroughACommand`)는 수정 전 "and leave one thing to undo" 에서
  실패했다. 뮤테이션 6/6 - 숫자 묶음을 잎사귀에서 빼기, 아무 구조체나 잎사귀로 받기, 통째 쓰기의
  되돌림 빼기, 커밋·스냅이 코덱으로 뜨기, 위젯이 쓴 값을 되돌리지 않기.
  **스크립트 타입과의 관계(사용자 메모, 2026-09-15)**: 스크립트는 엔진 타입만 쓰고 `Int`(64비트)·
  `Float`·`Vector2` 만 있다(jbroscript-syntax §7.1). 인스펙터는 위젯을 타입 이름(`"float"`·`"int32"`·
  `"JBro.Color"`)으로 고르므로, 스크립트 타입이 리플렉션으로 들어오면 그 이름 비교를 고쳐야 한다.
  엔진 `Vector2` 는 `Vector2` 로 바꾸기로 확정됐지만(jbroscript-syntax §12 의 2번) 이름 변경 작업은 따로
  남아 있어 여기서 바꾸지 않았다. 바꿀 때 인스펙터의 `"JBro.Color"` 같은 타입 이름 비교도 함께 본다.
  **④ 구조체 원소를 그린다(2026-09-15).** 목록 원소 하나를 필드와 같은 잎사귀 규칙(`DrawValue`)으로
  그리고, 필드를 가진 구조체면 접기 마디(기본은 접힘) 안에 필드마다 한 줄씩 그린다. 원소 안의 편집은
  컴포넌트 길 대신 원소 번호와 원소 안의 필드 길을 든 `ListEdit` 로 적혀(`Context::element`), 목록이 다
  그려진 뒤 고른 대상마다 한 되돌리기로 간다. 원소 안의 `NoSerialize` 필드는 잠그고(사용자 확인, 목록을
  글자로 되돌리므로), 원소 안의 배열·표는 개수만 보인다. enum 원소는 이제 글자 칸이 아니라 콤보다.
  **화면에서 고친 셋.** 처음 모양(값 칸 안의 목록 → 원소 안의 두 칸 표)을 1024 창에서 찍어 보니
  ① 값 칸이 몇 픽셀이라 `100` 이 `1` 로 보였고 ② 펼친 줄의 삭제 표시가 필드 표에 밀려 반쯤 잘렸고
  ③ 계층 패널용 `Widget::Tree` 가 줄 왼쪽부터 배경을 칠해 손잡이와 번호를 덮었다.
  ① 은 사용자가 고른 방향(2026-09-15)으로 풀었다: **구조체 원소의 목록은 컴포넌트 표를 끊고 줄 전체를
  쓰며, 라벨은 한 줄 위에 선다**(`FormLayout::Break`). ImGui 표에는 칸 합치기가 없어서 `FullRow` 로는
  첫 칸에 갇혔다(해 보고 확인했다). 다시 연 표는 같은 이름이라 ImGui 가 한 표의 인스턴스로 보고 칸 폭을
  함께 쓴다 - 처음에는 라벨 폭을 프레임 너머로 넘기는 저장소 코드를 썼는데, 끄고도 테스트가 통과해
  잴 수 없는 줄로 지웠다. 끊긴 뒤 항목의 Id 사슬에는 "##Instances" 와 인스턴스 번호가 낀다. 트리 마디가
  열린 자리(구조체 필드 안의 목록)에서는 끊으면 표가 마디의 Id 를 빼므로 값 칸에 둔다. 마디 안에서는
  들여쓰기를 필드 표에서 돌려받는다. ② 는 필드 표 폭을 행 내용 폭으로 주고(`FormLayout` 의 `width`),
  목록 위젯이 삭제 표시를 줄마다 같은 칸(내용 폭 끝)에 두게 해 풀었다. ③ 은 중첩 구조체 필드와 같은
  `ImGui::TreeNodeEx` 로 바꿔 풀었다. 기존 `editor_list`·`editor_inspector` 스크린샷은 고치기 전후로
  한 바이트도 다르지 않다.
  UI 테스트(`TestAStructElementOpensAndEditsEveryChosenList`)는 수정 전 "마디로 그려져야 한다" 에서
  실패했다. 원소 안 실수 끌기가 두 목록에 같은 델타 한 되돌리기, bool 이 두 목록에, 저장하지 않는 필드
  잠금, 원소 안 배열이 목록으로 그려지지 않음, 값 폭이 목록 폭의 4분의 1 이상(값 칸 안에서는 7%),
  삭제 표시가 같은 칸이고 값이 그 앞에서 멈춤, 끊긴 표 앞뒤 값 칸이 같은 x, 구조체 필드 안의 목록이
  단언 없이 그려짐을 본다. 뮤테이션 12/12 - 원소 범위 안 넘기기, 위젯이 쓴 값 남기기(숫자 묶음·잎사귀),
  저장하지 않는 필드 풀기, 안쪽 목록 그리기, 끊지 않기, 열린 마디 아래서 끊기, 표가 폭 다 쓰기,
  들여쓰기 남기기, 표 다시 열지 않기, 삭제 표시가 내용에 붙기, 타입만 보는 숫자 묶음 판정이 늘 거짓.
  **⑤ 마우스로 재었다(2026-09-15).** 테스트 둘을 더했다(`TestDraggingAStructElementReordersEveryChosenList`,
  `TestFlagCountAndToneElementsEditByMouseOnEveryChosenList`). 행의 손잡이(`##row_body`)를 잡아 행 사이의
  놓는 자리(`##slot`)에 두 축으로 끌면(`DragTo`) 고른 목록 전부에서 같은 원소가 같은 자리로 가고 한
  되돌리기다. 위로 한 번, 맨 아래로 한 번 끌어 **뒤로 갈 때 목표를 한 칸 당기는 보정**까지 재고, 바로
  아래 자리에 놓으면 되돌리기가 늘지 않는 것도 본다. 켜기 칸 누르기·정수 끌기·enum 콤보 고르기는 델타
  없는 값이라 주된 목록에서 고른 값이 다른 목록의 같은 자리에 그대로 간다(D-83) - 정수도 그렇다.
  `CollectNumbers` 가 실수만 숫자로 보므로 여럿 고른 정수 필드 편집도 같은 길이다. enum 은 콤보 칸
  번호가 아니라 이름 글자로 가며(값이 2·5·9 로 연속이 아닌 `Tone` 으로 재었다), 고르면 팝업이 닫힌다.
  컴포넌트 하나에 목록이 셋이라 몸통을 화면 위에서 아래로 세는 헬퍼(`FindListBodyAt`)와 한 칸짜리
  위젯을 여러 x 에서 찾는 헬퍼(`FindItemAnywhereInWindow`)를 더했다 - 처음에 한 x 로 짐작해 켜기 칸을
  빗맞혔고, 콤보 항목 Id 에 칸 번호가 끼는 것도 실측으로 알았다. 스크린샷 `editor_toggled_list` 를 찍어
  목록 셋이 손잡이·번호·값·삭제 표시 순으로 그려지는 것을 봤다.
  **위젯 무대에서도 끈다.** 인스펙터 테스트는 커맨드가 생기는지로 재므로, 제 바로 아래 자리에 놓는
  손짓에 위젯이 "바뀌었다" 고 답해도 커맨드가 값을 비교해 걸러 보이지 않았다(뮤테이션에서 살아남았다).
  그 답은 위젯의 계약이라 렌더러 없는 무대(`EditorWidgetTests`)에서 ImGui 입력 이벤트로 끌어 재는
  테스트(`TestDroppingARowMovesItOnceAndDroppingBelowItselfChangesNothing`)를 더했다 - 위로 놓기,
  바로 아래 놓기(콜백도 반환값도 없어야 한다), 맨 끝에 놓기(보정된 번호 2)를 본다.
  뮤테이션 8/8 - 놓는 자리 한 칸 어긋남, 뒤로 갈 때의 보정 빼기, 꾸러미에 다음 행 번호 담기, 바로 아래
  놓기 guard 빼기(위젯 테스트가 잡는다), 옮기기 편집의 출발·목적 뒤바꾸기, bool·enum 글자 안 뜨기,
  위젯이 쓴 값 안 되돌리기, enum 원소 커밋 빼기.
  **다른 세션과 같은 트리에서 재지 않는다.** 이번에 엔진 쪽 작업이 같은 트리에서 진행 중이라 그 미완성
  수정이 빌드를 깨거나 앞 절의 테스트를 실패시켰고, 뮤테이션 둘이 "build" 로 나와 결론이 나지 않았다.
  커밋된 HEAD 로 스크래치 워크트리를 만들어 거기서 빌드·테스트·뮤테이션을 돌렸다.
  **잔여 결함 둘을 고쳤다(2026-09-15).** ① **행 배경과 끌기 자리가 행이 그린 만큼 덮는다.** 행 높이는
  그려 봐야 알므로, 지난 프레임에 잰 내용 높이를 창 상태 저장소에 행 번호 아래 `##row_height` 로 두고 다음
  프레임의 `Selectable` 크기로 쓴다. 마디를 펼친 첫 프레임 한 번은 첫 줄만 덮이고 다음부터 맞는다. 내용
  끝으로 재고 배경으로 재지 않는다 - 배경으로 재면 한 번 늘어난 높이가 접은 뒤에도 줄지 않는다(테스트가
  먼저 잡았다: 처음 검사는 바깥 `GetFrameHeight()` 와 비교해 틀렸고, 목록은 줄 간격을 좁힌 제 스타일로
  그리므로 한 줄이 된 행이 실제로 그린 높이와 비교한다). 배경이 넘치는 것은 겹침 규칙 때문에 뒤 항목이
  가려 마우스로는 보이지 않아, 위젯 테스트가 저장값을 직접 본다. 뮤테이션 3/3(기억 안 함, 줄지 않음, 배경에
  안 씀). ② **펼침 상태가 원소를 따라간다.** 마디의 펼침과 행 높이는 ImGui 창 상태 저장소에 행 번호 아래의
  Id 로 쌓이므로, 옮기기·지우기 때 그 값을 함께 옮긴다(`Widget::CarryRowInt/Float`, `DropRowInt/Float`).
  위젯은 제 행 높이를 스스로 옮기고, 인스펙터는 마디 이름(타입 표시 이름)으로 펼침을 옮긴다 - 콜백이 목록
  몸통 안에서 불리므로 같은 창의 저장소다. 되돌리기는 UI 상태를 되살리지 않는다 - 옮긴 뒤 되돌리면 펼침은
  새 자리에 남는다. 테스트는 펼친 둘째를 첫째 위에 놓고 첫째의 마디가 열려 필드가 보이는지, 펼친 둘째 위의
  첫째를 지우면 새 첫째가 열려 있는지를 본다. 뮤테이션 4/4(옮길 때 안 옮김, 지울 때 안 옮김, 옮긴 값 잃음, 마지막 행 안 지움).
  **남은 것(그 뒤)**: 원소 안 `NoSerialize` 필드의 값은 목록을 편집하거나 되돌릴 때 기본값이 된다
  (스크린샷에서 `echo` 5 → 0). 인스펙터가 아직 `ImGui::` 를 직접
  부르는 자리가 많다(§11.1) - 이번에 더한 마디도 기존 중첩 구조체와 같은 직접 호출이다.
  기각: **원소 안은 라벨 위·값 아래로 쌓기** - 표를 끊지 않아 단순하지만 §11.3 두 칸 규칙의 예외가
  생기고 필드마다 두 줄이다. **두 칸 그대로** - 기본 폭에서 값이 몇 픽셀이다.
  기각: **구조체 설명자에 복사 함수** - "fields 와 codec 은 함께 있지 않다" 옆에 예외가 생긴다.
  **원소를 YAML 글자로 떠서 옮기기** - 새 함수는 없지만 느리고 실패할 길이 는다.

- **D-90. 작업마다 관련 문서를 갱신한다.** `ProjectRule.md` §1 에 MUST 로 넣었다.
  빡대리의 지시다(2026-09-15). 계기는 스크립트 편집기 작업에서 **대화로만 오간 것이 문서에 빠진 일**이다.
  엔진 API 시그니처를 스크립트 표기로 자동 변환하는 프로브 결과와, 편집기의 진행 현황·남은 일·막힌 곳이
  대화에서 보고만 되고 계획서에는 적히지 않았다. 둘은 이 결정과 함께 `jbroc-rules.md` §7.1 과 `ide-plan.md` §8 에 옮겼다.
  **규칙**: 코드·설계·조사·논의 어느 작업이든 끝났다고 보고하기 전에, 정하거나 새로 알게 된 것(결정, 실측·프로브 결과,
  진행 현황, 남은 일, 막힌 곳)을 계획서·Decisions·`ProjectRule.md` 중 맞는 곳에 적고 커밋한다. 사용자 확인을 기다리는 것도
  `[열림]`·`[대기]` 처럼 상태를 붙여 적는다. 대화에만 나오고 문서에 없는 결정·실측은 없는 것으로 본다.

- **D-91. 한국어 문구는 번역체로 쓰지 않는다.** `ProjectRule.md` §11.2 에 MUST 로 넣었다(`Updates` D-80).
  빡대리의 지시다(2026-09-15): `컴포넌트 붙이기`·`켜짐` 같은 말은 남에게 보이는 제품에 맞지 않고, 문구는
  **어디에 쓰이는지 확인하고** 옮겨야 한다. D-80 에서 키를 채울 때 영어를 낱말마다 옮겨 번역체가 됐다.
  `ko-KR.yaml` 44개 키를 코드에서 쓰는 자리마다 확인하고 다시 썼다. 바뀐 것과 그 자리:
  | 자리 | 전 | 후 |
  |---|---|---|
  | 창 제목·창 메뉴 | 게임 / 계층 | 게임 뷰 / 계층 구조 (→ D-161 에서 기존 이름 `레이어`) |
  | 파일 메뉴 항목 | 끝내기 | 종료 |
  | 편집 메뉴 항목 | 되돌리기 / 다시하기 | 실행 취소 / 다시 실행 |
  | 메뉴바 오른쪽 끝 표시 | 저장 안 됨 | 저장되지 않음 |
  | 계층 빈 상태 | 캔버스가 비어 있습니다 | 캔버스에 오브젝트가 없습니다 |
  | 계층 우클릭 메뉴 | 오브젝트 만들기 / 자식 만들기 / 지우기 | 오브젝트 추가 / 자식 오브젝트 추가 / 삭제 |
  | 계층 검색 칸 힌트, 검색 칸 기본 힌트 | 찾기 | 검색 |
  | 인스펙터 빈 상태 | 고른 것이 없습니다 | 선택한 오브젝트가 없습니다 |
  | 인스펙터 여럿 선택 표시 | %d개를 골랐습니다 | 오브젝트 %d개 선택됨 |
  | 컴포넌트 켜기 칸 라벨 | 켜짐 | 사용 |
  | 컴포넌트 추가 단추 / 머리 우클릭 메뉴 | 컴포넌트 붙이기 / 떼기 | 컴포넌트 추가 / 제거 |
  | 추가 팝업 빈 상태 | 등록된 컴포넌트 타입이 없습니다 | 추가할 수 있는 컴포넌트가 없습니다 |
  | 컴포넌트 본문 안내 | 이 타입은 프로퍼티를 등록하지 않았습니다 | 속성 정보가 등록되지 않은 컴포넌트입니다 |
  | 이름 모를 컴포넌트 머리 | (이름 없는 컴포넌트) | (알 수 없는 컴포넌트) |
  | 값 칸 대신 | (그릴 방법이 없는 타입) / (너무 깊어 고칠 수 없음) / (너무 길어 보일 수 없음) | (표시할 수 없는 타입) / (중첩이 깊어 편집할 수 없음) / (값이 길어 표시할 수 없음) |
  | 통계 줄 | 프레임 / 초당 %.0f 프레임 / 누적 프레임 / 버린 뷰 | 프레임 시간 / FPS %.0f / 총 프레임 수 / 그리지 못한 뷰 |
  | 목록 맨 아래 줄 / 삭제 표시 툴팁 | 원소 추가 / 원소 삭제 | 항목 추가 / 항목 삭제 |
  그대로 둔 것: 인스펙터, 통계, 파일·편집·창, 캔버스 저장, (이름 없음), 활성, 뷰·스프라이트 %u개, %d개,
  지우기(검색 칸 비우기 단추의 툴팁이라 맞다), 없음. 형식 지정자는 차례까지 그대로다(`TestTheShippedLocalesAgreeOnFormats`).
  화면에서 확인했다(1024 창 스크린샷: 계층 구조·검색·게임 뷰·오브젝트 2개 선택됨·활성·사용·항목 추가·저장되지 않음).
  기각: **기존 엔진 한국어 표를 그대로 가져오기** - 기존 표에도 `원소 추가`·`요소 추가` 가 섞여 있고 `다시 실행`
  옆에 `되돌리기` 를 쓴다. 용어의 출처로는 따르되 같은 번역체를 옮기지 않는다.
  **컴포넌트 이름과 필드 이름은 번역하지 않는다(사용자 결정, 2026-09-15).** 인스펙터 머리는 타입 이름
  (`Transform2D`), 필드 라벨은 필드 이름(`position`) 그대로다. 기존 엔진은 `editor.component.<타입>` 키
  (`트랜스폼 2D`)로 한국어화했지만 **새 엔진은 따르지 않는다** - 컴포넌트는 어디서나 타입 이름으로 일관되게
  보인다. 확인해 보니 이미 그렇다: 인스펙터 머리·컴포넌트 추가 팝업·목록 원소 마디 셋이 모두
  `DisplayTypeName`(접두어를 뗀 타입 이름)을 쓰고, 새 엔진에는 컴포넌트 이름 키가 하나도 없다. 그래서 코드는
  그대로 두고 규칙만 적었다(§11.2). 기각: **이름으로 키 짓기**(`editor.component.*`)와 **`Name()` 어트리뷰트에
  키 적기** - 코드·문서·화면의 이름이 갈린다.

- **D-92. 모달 팝업은 큐를 거치고, 콜백은 가상 함수다.** 기존 엔진 `ImPopupDesc` + `CImPopupWindow` 를
  옮겼다(2026-09-15). 남긴 것: 핸들(`PopupHandle`, 포인터 대신 번호 - D-72 와 같은 이유), 같은 Id 가 살아
  있으면 `OpenPopup` 이 그 핸들을 돌려주는 중복 방지, 한 번에 하나만 뜨고 앞이 닫힌 다음 프레임에 뒤가
  뜨는 FIFO(ImGui 모달은 스택이라 한 프레임에 하나만 정상이다). 바꾼 것: `std::function` 셋을
  `EditorPopup::OnEnter/OnDraw/OnExit` 가상 함수로(패널 D-70 과 같은 모양, 에디터에 `std::function` 을 쓰는
  자리가 없고 팝업이 들고 갈 상태는 파생 클래스 멤버가 자연스럽다). 창 이름은 `제목###popup_<핸들>` 이라
  제목이 바뀌어도 같은 창이다(D-80 과 같은 수). 뜨지 않은 채 닫힌 것은 훅을 받지 않고, UI 가 꺼지면
  큐를 비운다. `MessagePopup`(제목·글·확인 단추)이 첫 사용자다. 테스트는 두 팝업을 열어 하나만 뜨고,
  핸들로 닫으면 나가는 훅이 한 번 오고 다음 것이 뜨며, 닫기 단추가 없는 팝업은 X 를 그리지 않는 것을
  본다(`window->HasCloseButton`). 뮤테이션 6/7 - 살아남은 "스스로 닫은 팝업을 `CloseCurrentPopup` 으로
  ImGui 에 알리기" 는 다음 프레임에 `BeginPopupModal` 이 안 불리면 ImGui 가 스스로 닫아 결과가 같으므로
  **지웠다**(§12).

- **D-93. 캔버스 저장은 경로를 한 번 묻고, 그 뒤로는 같은 파일에 쓴다.** (2026-09-15)
  `IPlatform::ShowFileDialog(owner, FileDialogDesc, String&)` 를 더했다. 기본은 "없다"(거짓)이고 Windows 는
  기존 엔진 `ShowFileDialogEx` 를 옮긴 `IFileDialog`(COM) 구현이다 - COM 은 부르는 자리에서 켜고 끈다
  (게임 실행이 COM 을 들지 않게). `EngineInstance::GetMainWindow()` 가 주인 창이다. 에디터 쪽: 저장
  메뉴와 Ctrl+S(`ImGui::Shortcut`, 전역 라우트)가 `RequestSaveCanvas()` 로 플래그만 세우고, `Tick` 이
  UI 프레임을 닫은 뒤 엔진 프레임을 열기 전에 `PerformSaveRequest()` 로 처리한다 - **대화상자는 막히는
  호출이라 어느 프레임도 열려 있지 않은 자리여야 한다.** `LoadCanvas`·`SaveCanvas` 가 경로를 기억하고
  (`GetCanvasPath`), 프로젝트를 닫으면 잊는다. 저장이 되면 `MarkSaved`, 실패하면 `MessagePopup`(Id
  `save_failed` 라 연달아 실패해도 하나). 취소는 아무것도 남기지 않는다.
  **테스트 자리**: `EditorApplicationConfig::fileDialog` 함수 포인터가 널이 아니면 플랫폼 대신 그것을
  부른다 - 네이티브 대화상자는 사람 없이 닫히지 않는다. 그래서 **대화상자가 실제로 뜨고 경로를 돌려주는지는
  사람이 확인해야 한다**(§11.4) - 아직 하지 않았다. Ctrl+S 도 같다: `PostMessage` 로 넣은 키는
  `GetKeyState` 의 조합키 상태를 바꾸지 못해 테스트로 재지 못했다.
  뮤테이션 8/8(저장 뒤 경로 안 기억, 저장됨 표시 안 함, 요청 플래그 안 내림 - 처음엔 살아남아 요청 뒤
  프레임을 더 돌리는 단언을 더했다, 취소해도 저장, 실패를 조용히, 프로젝트 닫아도 경로 유지, 읽어도
  경로 안 기억, 열기 대화상자로 뜸).

- **D-94. 컴포넌트 슬롯 옮기기는 커맨드다.** (2026-09-15) `MoveComponentCommand(registry, objectId,
  from, to)` - 기존 `CReorderComponentCommand`. 슬롯 순서가 스크립트 실행 순서라(D-45, A3) 되돌릴 수
  있어야 한다. 슬롯 번호로 가리킨다 - 되돌리기는 차례대로만 오므로 `to` 자리의 것이 옮긴 그것이다.
  같은 자리·끝을 넘는 번호·모르는 오브젝트 번호는 거절한다. 인스펙터 컴포넌트 머리의 우클릭 메뉴에
  `위로 이동`·`아래로 이동` 이 붙었고 양 끝에서는 그쪽이 잠긴다. 여럿 골랐을 때는 주된 오브젝트의
  것만 옮긴다 - 컴포넌트 제거와 같다(머리는 주된 오브젝트의 슬롯을 그린다). 테스트는 커맨드
  단위(옮기기·되돌리기·다시하기·거절 셋)와 화면 단위(우클릭 → 메뉴 항목 → 순서 → 되돌리기, 첫 슬롯의
  `위로 이동` 잠김)다. 뮤테이션 5/5(되돌리기가 도로 안 옮김, 같은 자리 받아들임, 끝 넘는 번호 받아들임, 메뉴가 반대로 옮김, 첫 슬롯의 `위로 이동` 안 잠김).

- **D-95. 복사·붙여넣기는 에디터 안의 스냅샷 클립보드다.** (2026-09-15) 지우기 되돌리기(D-76)의
  평평한 나무 스냅샷을 `ObjectTreeSnapshot` 으로 꺼내 `DeleteObjectCommand` 와 새
  `PasteObjectsCommand` 가 같이 쓴다 - 다른 점은 옛 번호에 다시 거는지(`rebind`) 새 번호를 받는지뿐이다.
  붙여넣기의 첫 실행은 새 번호를 받아 항목에 적고, 다시 하기는 그 번호에 다시 건다 - 붙인 것을 골라
  고친 커맨드가 그 뒤에 쌓이기 때문이다. `CopySelection` 은 고른 것 중 맨 위 것들만 뜬다(자식은 그 안에
  있다). 하나라도 뜨지 못하면 클립보드를 건드리지 않는다. `PasteClipboard` 는 주된 선택의 **형제**로
  붙이고(고른 것이 없으면 뿌리), 붙인 뿌리들을 고른다. 부모가 지워졌으면 거절한다 - 뿌리에 슬쩍 붙이지
  않는다. 반쯤 붙다 막히면 붙은 것을 도로 지운다. Ctrl+C/Ctrl+V(글자 칸이 입력을 먹고 있을 때는 그 칸의
  것)와 계층 메뉴의 `복사`·`붙여넣기`(클립보드가 비면 잠김, 빈 자리의 붙여넣기는 뿌리)다. 프로젝트를
  닫으면 클립보드를 비운다 - 번호는 그 프로젝트의 것이다.
  기존 엔진과 다른 점: 기존은 YAML 글자를 **시스템 클립보드**에 두어 프로세스 사이에서도 붙었다. 지금
  캔버스 파일 쓰기는 캔버스 전체 단위라 부분 나무의 글자 왕복이 없어 에디터 안에서만 붙는다. 그 왕복이
  생기면(프리팹이든 부분 저장이든) 그때 글자 클립보드로 바꾼다. 기존의 "붙인 그룹 중심을 마우스 자리로"
  도 넣지 않았다 - 씬 뷰 안의 마우스 좌표가 아직 없다.
  뮤테이션 12/12 - 처음 11/12 였고 살아남은 "뜨지 못한 뿌리가 있어도 반쪽 클립보드를 채움" 은 프로퍼티를 등록하지 않은 컴포넌트를 든 오브젝트를 함께 골라 복사하는 단계를 더해 잡았다(새 번호 안 적음, 자식 안 뜸, 다시하기가 새 번호 받음, 사라진 부모를 뿌리로 대체, 원본이 그대로 선택, 늘 뿌리에 붙음 등).

- **D-96. 아이콘은 Font Awesome 글리프고, 인스펙터 잎사귀는 공용 위젯으로 그린다.** (2026-09-15)
  **아이콘.** 기존 엔진의 `Font Awesome 7 Free-Solid-900.otf` 를 `ThirdParty/FontAwesome/` 에 그대로 두었다
  (OFL 1.1, README 에 출처·라이선스). `EditorTheme::ApplyFont` 가 본문 글꼴(malgun, 없으면 기본 글꼴)에
  `MergeMode` 로 U+F000..F8FF 만 합친다. **파일이 있는지 `fopen` 으로 먼저 본다** - ImGui 는 없는 글꼴
  파일에 단언으로 죽는다(워크트리에 글꼴을 안 복사했을 때 테스트 전체가 abort 로 죽어 알았다). 없으면
  아이콘은 네모지만 에디터는 뜬다. 경로는 `EditorApplicationConfig::iconFontPath`(실행 폴더 기준, 로컬라이징
  표와 같다). 쓰는 글리프는 `EditorIcons.h` 에 실제로 쓰는 것만 둔다. 목록 위젯의 손잡이(`=`)와 삭제
  표시(`x`)를 `GripLines`·`Xmark` 로 바꿨고, 스크린샷 `editor_list` 에서 ≡ 와 ✕ 로 그려지는 것을 봤다.
  테스트는 글꼴이 합쳐졌는지(`HasIconFont`)와 두 글리프가 글꼴 안에 있는지(`IsGlyphInFont`)를 본다.
  삭제 표시의 Id 가 글리프 글자가 되어 테스트의 `"x"` 를 `Icons::Xmark` 로 바꿨다.
  **위젯 계층(§11.1).** 인스펙터의 값 잎사귀가 ImGui 원시 호출 뭉치였다. `Widget::Checkbox`·`ColorField`·
  `ScalarRunField`·`SliderFloat`·`SliderInt` 를 더하고, 실수·정수·bool·enum·글자·색·숫자 묶음을 전부
  `Widget::DragFloat/DragInt/EnumCombo/TextField` 와 그것들로 그린다. `DragFloat/DragInt` 는 **단추가 없으면
  Id 를 쌓지 않는다** - 칸 하나뿐이면 `id` 가 곧 그 칸이라 필드 Id(`##value`)를 세는 테스트가 그대로다.
  실수 형식은 위젯 기본 `%.2f` 가 되어 소수 자리가 하나 줄었다(기존 엔진 값이다, D-73).
  **잠재 결함 하나가 드러났다.** `ImGuiSliderFlags_AlwaysClamp` 는 `ClampZeroRange` 를 품어 min == max == 0 인
  끌기를 0 에 묶는다 - 범위 없는 필드를 위젯으로 그리자 회전 끌기 테스트가 "값이 움직이지 않는다" 로
  잡았다. 위젯이 범위가 있을 때만 붙잡게 고쳤다(`ClampFlags`). 위젯 테스트가 범위 없는 끌기를 재지 않아
  숨어 있던 것이다.
  **남은 직접 호출**: 접기 머리(`CollapsingHeader`), 우클릭 메뉴(`BeginPopupContextItem`·`MenuItem`), 구분선·
  회색 글자·들여쓰기, 목록 원소의 마디(`TreeNodeEx` - D-89 가 `Widget::Tree` 의 배경 칠 때문에 고른 것).
  §11.1 의 MUST 는 이것들을 뭉치로 보지 않는 해석이며, 확인이 필요하면 `[열림]` 으로 올린다.
  뮤테이션 5/5(글꼴 안 합침, 합쳐도 안 알림, 단추 없는 끌기가 Id 를 쌓음, 켜기 칸이 Id 무시, 슬라이더가 범위를 버림).
- **D-97. 에디터는 실행 인자로 프로젝트를 받고, 런처는 그 위에 선다.** (2026-09-16)
  **왜.** 유니티 허브처럼 프로젝트를 관리하고 골라서 여는 런처(C# / WinUI 3)를 만들기로 했다.
  런처와 에디터는 항상 같이 배포하므로 같은 리포에 두고, 둘은 **프로세스 경계로만 만난다** -
  런처가 `JBroEditorHost.exe` 를 인자와 함께 실행하고 종료 코드와 표준 출력으로 결과를 받는다.
  엔진을 런처 안에 싣지 않는다. 엔진이 죽어도 런처는 살아 있어야 한다. 계획은
  [launcher-plan.md](./launcher-plan.md) 에 있다.
  **인자 규약.** `--project <경로>` · `--framework 2d|3d` · `--content-root <경로>` ·
  `--frames <수>` · `-h`/`--help` 이고, 이름 없는 인자 하나는 프로젝트 경로다.
  **예전에 첫 인자를 프레임 수로 읽던 것을 버렸다** - 경로를 주는 것이 사람이 손으로 여는
  기본 동작이고, 숫자와 경로를 한 자리에서 구분하면 규약이 지저분해진다. 프레임 수는
  `--frames` 전용이다(사람 없이 돌리는 확인용).
  **종료 코드.** `0` 정상, `1` 초기화 실패, `2` 프로젝트 열기 실패, `3` 에디터 UI 실패,
  `64` 인자 오류. 런처가 이 값으로 사용자에게 무엇이 틀어졌는지 구분해 보여 준다.
  **차원은 인자로 받는다.** `.jproject` 에 2D/3D 를 적는 자리가 없기 때문이고, 이것은
  `OpenProjectFile` 이 이미 정한 것이다. 런처가 프로젝트마다 기억한다.
  **`--content-root`.** 로컬라이징 표와 아이콘 글꼴은 작업 폴더 기준이었다(D-96). 런처가
  작업 폴더를 옮기는 대신 이 값을 넘긴다. 주지 않으면 예전처럼 작업 폴더가 기준이다.
  **경로 인코딩 결함을 하나 잡았다.** 한국어 윈도우에서 `argv` 는 UTF-8 이 아니라 ANSI
  코드페이지(949)로 들어온다. 엔진이 `fopen_s` 로 여는 자리는 이것과 맞아떨어져 한글 경로도
  열리는데, **ImGui 는 받은 경로를 UTF-8 로 보고 넓은 문자로 바꾼다** - `--content-root` 에
  `C:\Users\박주형\...` 를 주자 아이콘 글꼴을 못 열고 단언으로 죽었다. `MergeIconFont` 가
  파일을 직접 읽어 `AddFontFromMemoryTTF` 로 넘기게 고쳤다(버퍼는 아틀라스가 물려받으므로
  `ImGui::MemAlloc` 으로 잡는다). D-96 의 `fopen` 미리보기는 그 읽기에 흡수됐다.
  **확인한 것.** `--help`·값 없는 옵션·모르는 차원·프로젝트 두 번 주기가 각각 종료 코드
  64 와 사유를 낸다. 작업 폴더를 `%TEMP%` 로 옮긴 채 한글이 섞인 프로젝트 경로와 한글이
  섞인 `--content-root` 로 45 프레임 띄우고 종료 코드 0 을 봤다. 없는 프로젝트 파일은
  `(line 0): cannot open the project file` 과 종료 코드 2 다. `JBroTests` Debug 전체 통과.
  **막힌 것(`[열림]`).** 스크립트 DLL 이 없는 프로젝트는 열리지 않는다
  (`EngineInstance::OpenProjectFile` 이 DLL 로드 실패를 프로젝트 열기 실패로 본다).
  런처의 "새 프로젝트 만들기" 가 이것에 막히므로 정책을 정해야 한다(launcher-plan §4 Q1).
  **→ D-98 이 정했다.**
- **D-98. 스크립트 DLL 을 싣지 못해도 프로젝트는 열린다.** (2026-09-16) (`Updates` D-97)
  **왜.** 아직 한 번도 빌드하지 않은 프로젝트에는 스크립트 DLL 이 없다. 그것을 빌드하는 곳이
  에디터인데 그 에디터가 열리지 않으면 새 프로젝트를 시작할 길이 없다. 런처의 "새 프로젝트
  만들기" 도 여기에 막혀 있었다.
  **무엇을 바꿨나.** `EngineInstance::OpenProject(framework, scriptModulePath)` 가 DLL 로드
  실패를 프로젝트 열기 실패로 보지 않는다. 대신 못 실었다는 사실이 남는다 -
  `IsScriptModuleLoaded()` 와 `GetScriptModuleError()` 이고, `EditorApplication` 이 그대로
  내보낸다. **조용히 열지는 않는다** - 호스트가 `note:` 와 `warning:` 두 줄을 내므로
  런처가 그대로 사용자에게 보여 줄 수 있다. 프로젝트를 닫으면 사유도 지워진다.
  스크립트를 애초에 가리키지 않는 프로젝트는 예전과 같이 열리고 사유도 비어 있다.
  **확인한 것.** 스크립트 DLL 이 없는 `.jproject` 를 30 프레임 띄우고 종료 코드 0 과 경고
  두 줄을 봤다. 테스트 두 개를 새 계약으로 고쳤다 - `TestAFailedOpenSaysWhy` 는
  `TestAProjectOpensWithoutItsScriptModule` 이 되어 열림·안 실림·사유·모듈 이름을 재고,
  `ScriptDLLLoaderTests` 의 호스트 배선 테스트는 실패한 모듈 뒤에도 프레임워크가 남아
  있는지와 닫으면 사유가 지워지는지를 잰다. Debug / Release 빌드와 테스트 전체 통과.
  **남은 일.** 에디터 화면에 이 경고를 띄우는 것은 아직 없다. 지금은 표준 출력뿐이다.
  로컬라이징 키가 필요하므로(§11.2) 런처 작업(L1)과 같이 한다.
- **D-99. `.jproject` 가 엔진 버전과 차원을 적고, 둘 다 없으면 프로젝트가 아니다.** (2026-09-16)
  (`Updates` D-97 · `Obsoletes` 기존 엔진 프로젝트 호환)
  **왜.** 런처가 다중 엔진 버전을 다루려면 "이 프로젝트를 어느 엔진으로 여는가" 를 알아야 하고,
  그 값이 런처 목록에만 있으면 프로젝트 폴더를 다른 기계로 옮기는 순간 사라진다. 유니티도
  같은 이유로 `ProjectSettings/ProjectVersion.txt` 를 프로젝트 안에 두고 허브가 그것을 읽는다.
  **우리는 파일을 나누지 않고 `.jproject` 안에 넣는다** - 런처는 이름과 해상도를 보여 주려고
  어차피 이 파일을 읽고, 파일을 둘로 두면 어긋날 자리만 하나 더 생긴다.
  **무엇을 바꿨나.** `EngineVersion`(문자열)과 `Framework`(`2D`/`3D`) 를 더했고 **둘 다 필수**다.
  없으면 줄 0 과 사유로 거절한다. 기본값을 두지 않는 이유는 3D 프로젝트가 조용히 2D 로 열리면
  화면이 비어 있는 채로 원인을 찾게 되기 때문이다. `FrameworkKind` 는 `JBro/Editor/
  EditorApplication.h` 에서 `JBro/Host/ProjectFile.h` 로 옮겼다 - 파일이 그 값을 적는 자리다.
  `EditorApplication::OpenProjectFile` 은 차원 인자를 버리고 파일에서 읽으며(열기 한 번에
  파일을 한 번 더 읽는다, 프레임 경로가 아니다), 호스트의 `--framework` 인자도 없앴다.
  **기존 엔진 프로젝트 호환을 접었다.** 옮겨 올 프로젝트가 없다는 것이 근거다(2026-09-16 확인).
  `ProjectFile.h` 의 "그 쪽 프로젝트를 그대로 열 수 있어야 한다" 문단을 고쳤다. `.jcanvas` 는
  그대로 기존 파일을 읽는다 - 이 결정은 `.jproject` 에만 적용된다.
  **확인한 것.** 이 기계에 있는 **기존 엔진의 실제 `.jproject`** 가 이제 거절되고, 그 사유가
  `EngineVersion` 을 가리키는 것을 봤다(형식 오류로 거절되는 것이 아니다). 키 하나씩 빠진
  경우·빈 엔진 버전·`Framework: 4D` 를 각각 거절하고 줄 번호를 낸다. `Framework: 3D` 프로젝트를
  에디터로 열어 `GetCanvas()` 가 3D 프레임워크에서 나오는 것까지 봤다 - `GetCanvas` 가
  `m_frameworkKind` 를 믿고 `static_cast` 하므로 여기가 어긋나면 조용히 틀리는 자리다.
  한글 경로 프로젝트를 40 프레임 띄우고 `(engine 0.1.0, 2D)` 를 봤다. Debug / Release 통과.

- **D-100. 런처는 `source/JBroLauncher`, 비패키지 자체 포함, 순수 로직은 따로 잰다.** (2026-09-16)
  **자리와 배포.** 엔진과 항상 같이 배포하므로 같은 리포에 둔다. .NET 10,
  `net10.0-windows10.0.19041.0`, Windows App SDK `1.8.260804001` **고정**(엔진 툴셋 고정과
  같은 이유다 — "최신" 으로 두면 기계마다 다른 것으로 빌드된다). 비패키지에 자체 포함이라
  사용자가 런타임을 따로 깔지 않는다.
  **엔진 설치 폴더의 모양.** `JBroEditorHost.vcxproj` 가 빌드 뒤 `Localization/` 과 아이콘
  글꼴을 실행 파일 옆으로 복사한다. 그전에는 리포의 `source/JBroEngine` 을 작업 폴더로 두고
  실행해야만 글자와 아이콘이 나왔다. 런처는 이 폴더를 등록하고 작업 폴더로 준다.
  **테스트.** `source/JBroLauncher.Tests` 는 `Model` 아래 소스를 **링크해서** 컴파일한다 -
  WinUI 를 참조하면 로직을 재는 데 창이 필요해진다. 엔진의 `JBroTests` 처럼 실행 파일 하나다.
  **확인한 것.** 빌드 경고 0 건, 창이 실제로 떴다(제목 `JBro Launcher`). 런처 테스트 통과.
  **뮤테이션 2/2.** ① `Build` 블록 확인을 빼면 다른 블록의 `ProductName` 이 제품 이름이 된다 -
  **처음에는 살아남았다.** 테스트가 그 블록을 파일 뒤에 두어서 나중 값이 이겨 우연히 같은
  답이 나왔다. `Build` 를 앞에 두도록 고쳐서 잡았다. ② 빈 엔진 버전을 `null` 검사로만 보면
  빈 문자열이 통과한다.
  **막힌 것(`[열림]`).** 엔진 설치가 자기 버전을 말하는 방법이 없다(launcher-plan §4 Q5).
  지금은 실행 파일의 제품 버전을 보고 없으면 폴더 이름을 쓰는데, 버전 리소스가 없어서
  폴더 이름(`Debug`)이 버전이 된다. **그래서 프로젝트와 매칭되지 않고, 여는 것이 막힌다.**

- **D-101. 엔진 버전은 `JBro.Common.props` 한 곳에 있고, 실행 파일의 버전 리소스가 그것을 말한다.** (2026-09-16)
  **왜.** `.jproject` 가 `EngineVersion` 을 적는데(D-99) 엔진 설치 쪽에는 그 값에 대응하는
  것이 없었다. 런처가 폴더 이름으로 짐작하던 동안에는 등록한 엔진이 `Debug` 버전이 되어
  **프로젝트를 여는 것 자체가 막혀 있었다.**
  **무엇을 했나.** `JBro.Common.props` 에 `JBroVersionMajor/Minor/Patch` 와 합친 `JBroVersion`
  을 두고(현재 `0.1.0`), `JBroEditorHost` 가 `Source/EditorHost.rc` 로 버전 리소스를 굽는다.
  숫자는 `ResourceCompile` 의 정의로 넘어가므로 **리소스 파일에는 버전이 적혀 있지 않다.**
  올릴 때는 props 의 세 줄만 바꾼다.
  **런처는 짐작하지 않는다.** `EngineVersionReader` 가 제품 버전을 읽고, 비어 있거나
  `0.0.0` 이면 등록을 거절한다. 짐작한 값이 프로젝트와 우연히 맞으면 엉뚱한 엔진으로 열게
  되고 그때 무엇이 잘못됐는지 알 길이 없다.
  **확인한 것.** 빌드한 `JBroEditorHost.exe` 가 `ProductVersion=0.1.0`·`ProductName=JBro Engine`
  을 말하고, 런처 테스트가 그 실행 파일에서 `0.1.0` 을 읽는 것을 봤다(리포에 빌드가 없으면
  건너뛰고 그 사실을 남긴다). 버전 리소스가 없는 실행 파일과 없는 경로는 각각 거절한다.
  **재지 못한 것.** `0.0.0` 을 버전으로 보지 않는 분기는 테스트가 없다 - 그 값을 가진
  실행 파일을 만들 방법이 마땅치 않다. rc 의 기본값이 `0,0,0` 이라 실제로 생길 수 있는 값이다.

- **D-102. 편집기 코어 패치는 넷이다 - 첫 실행 한국어, 채팅·AI 제거, `.vsix` 설치 차단, 메뉴 구조.** (2026-09-16)
  (`Updates` D-87)
  **왜 이제 정하나.** D-87 이 "코어 패치는 하되 무엇을 바꿀지는 미정" 으로 남겨 둔 질문이다.
  패치 목록이 빌드 스크립트의 입력이라 포크 빌드를 시작하기 전에 답이 있어야 한다. upstream
  `1.137.0` 소스를 `F:\Project\JBroScriptEditor\upstream` 에 받아서 읽고 정했다. 항목과 줄 번호,
  위험은 [ide-plan.md](./ide-plan.md) §5.2 의 패치 목록에 있다.
  **고른 기준은 "설정이나 확장으로는 닿지 않는가" 다.** 닿는 것은 패치하지 않는다. 그래서 셋을 뺐다.
  시작 화면(환영 탭)을 뜨지 않게 하는 일은 확장이 `workbench.startupEditor` 기본값을 기여하면 된다.
  **계정 메뉴는 깃 로그인을 연결하기로 해서 그대로 둔다** - 채팅을 없애도 Git·GitHub 확장이
  저장소에 접근하려면 이 메뉴가 로그인 창구다. **`inlineCompletions` 도 그대로 둔다** - 인라인 제안의
  엔진은 `editor/contrib` 에 있고, 확장이 제안을 내놓는 통로는 평범한 확장 API 라 로그인과 무관하다.
  `workbench/contrib` 쪽에 든 것은 상태 표시줄 항목과 설정 스키마뿐이라 지워서 얻는 것이 없고,
  나중에 `jbroc` 의 LSP 가 제안을 줄 때 그 표시가 쓸모 있다.
  확장 마켓플레이스는 Code-OSS 가 이미 `extensionsGallery` 키를 갖고
  있지 않아서 **비울 것이 없다** - D-87 의 "`product.json` 한 곳" 이라는 서술은 이 점에서 틀렸다.
  ~~**채팅·AI 제거는 설정으로 대신할 수 없다.** `chat.disableAIFeatures` 는 Copilot 확장을 끄는
  것이 중심인데 마켓이 없어 그 확장이 설치되지 않는다.~~ **틀렸다(2026-09-17, 아래).**
  `product.json` 은 기본 설정값을 바꾸지 못한다(`IProductConfiguration` 에 `configurationDefaults` 가 없다).
  `defaultChatAgent` 만 지우면 설정 논리는 죽지만 `chatSetupHidden` 기본값이 `false` 라 **UI 는 남는다.**
  ~~그대로 두면 로그인만 권하고 눌러도 되는 것이 없는 화면이 된다 - 그래서 지운다.~~
  ~~**오프라인으로 동작하는 것을 확인했다.**~~ `product.json` 에 `updateUrl`·`telemetryOptInStatusUrl`·
  `experimentsUrl`·`surveys` 가 없고, 채팅의 자격 확인은 로그인하지 않으면 네트워크 요청을 내지 않는다.
  **그러나 "오프라인으로 동작한다" 는 결론은 근거가 부족했다**(2026-09-17, 아래).
  **메뉴 구조(0004)는 재편하되 기본 레이아웃은 VS Code 와 비슷하게 유지한다.** 세부 항목은
  포크를 띄워 실제 화면을 보고 정한다 - 지금 목록으로 적어도 화면을 모르고 적는 것이 된다.
  **2026-10-14 후속: 위 기본 레이아웃 유지·항목 미정은 D-311이 대체한다.** 당시 판단은 보존하며 새 화면 작업의 제한으로 적용하지 않는다.
  **2026-09-17: 0001·0003 을 만들었고 0002 는 전제가 틀려 방식을 바꿨다.** 패치 파일과 적용 스크립트는
  편집기 리포 `patches/`·`scripts/apply-patches.mjs` 에 있고, 항목마다 무엇을 쟀는지는 ide-plan §5.2 에 있다.
  - **틀린 전제.** Copilot Chat(`GitHub.copilot-chat` 0.65.0)은 소스 트리의 **내장 확장**(`extensions/copilot`)이고,
    패치 없는 개발 실행에서 에이전트 호스트가 **로그인 없이 Copilot 클라이언트를 띄웠다.** "마켓이 없어 설치되지
    않는다" 와 "죽은 UI" 는 둘 다 틀렸다. 채팅·AI 를 없애기로 한 판단은 이것으로 약해지지 않는다 - 오히려 시작만 해도
    프로세스가 뜨므로 근거가 강해졌다. "오프라인으로 동작한다" 는 `product.json` 만 보고 내린 결론이었고, 에이전트
    호스트의 통신은 재지 않았다.
  - **0002 의 첫 방식(기여 import 삭제)은 버렸다.** 창은 떴지만 태스크 서비스·디버그 도구 모음·확장 기여·시작 화면
    실행기가 채팅 서비스에 기대고 있어 20개 넘는 기여가 만들어지지 않았고, 에이전트 호스트도 그대로 떴다. 태스크가
    죽으면 `jbroc` → MSBuild 빌드를 태스크로 돌릴 수 없다.
  - **0002 는 `chat.disableAIFeatures` 기본값을 `true` 로 바꾼다.** 에이전트 호스트를 켤지를 이 설정이 정하고, 내장
    Copilot 확장도 이 설정으로 꺼진다. 띄워서 에이전트 호스트가 뜨지 않고, 어떤 로그에도 Copilot 이 없고, 에러가
    없는 것을 봤다. 화면에 채팅 UI 와 Copilot 안내가 뜨지 않는 것은 빡대리가 봤다.
    **"없앤다" 는 "기본으로 끈다" 로 정했다(2026-09-17).** 사용자가 설정에서 다시 켤 수 있고, 그것을 막는 추가 패치는
    하지 않는다. 한 줄이라 upstream 을 올릴 때 부담이 거의 없다는 것이 이유다.
  - **0003 은 결정할 때보다 넓다.** 입구가 여덟이었고(API 명령 `workbench.extensions.installExtension`, Windows 기본
    확장 초기화, "Developer: Install Extension from Location..." 을 새로 찾았다) 모두 node 설치 서비스의 `install()`·
    `installFromLocation()` 에서 만나므로 거기서 거절한다. 폴더 설치도 같은 통로라 포함했다. 형식을 갖춘 `.vsix` 를
    CLI 로 넣어 거절되는 것을 봤고, 형식이 틀린 파일로는 CLI 가 먼저 zip 에러를 내서 잴 수 없었다.

- **D-103. 설치본은 `Launcher/` 와 `Editor/<버전 폴더>/` 이고, 런처가 알아서 찾는다.** (2026-09-16)
  (`Updates` D-100)
  **왜.** 런처가 엔진을 하나도 모른 채 시작해서, 사용자가 폴더를 등록해 줘야만 프로젝트를
  열 수 있었다. 같이 배포하는 물건이 서로를 모르는 것이 이상하다.
  **모양.**
  ```
  JBroEngine/
    Launcher/            런처 실행 파일
    Editor/
      v0.1.0/            JBroEditorHost.exe · Localization/ · ThirdParty/
      v0.1.1/
  ```
  런처는 자기 실행 파일 옆의 `..\Editor` 를 훑어 엔진을 찾는다. **목록을 그릴 때마다 다시
  훑는다** - 폴더를 지우거나 새로 넣은 것이 런처를 다시 켜지 않아도 보여야 한다.
  찾은 것은 저장하지 않으며, 저장하는 것은 다른 경로에 둔 엔진을 직접 등록한 경우뿐이다.
  같은 폴더가 양쪽에 있으면 찾은 쪽만 남긴다 - 같은 엔진이 두 줄이면 어느 것을 고른 것인지
  알 수 없다. 찾은 엔진은 목록에서 뺄 수 없다(빼도 다음에 다시 나타난다).
  **폴더 이름은 버전이 아니다.** 보여 주기용이고, 버전은 실행 파일의 버전 리소스가
  말한다(D-101). 폴더 이름을 믿으면 이름만 바꿔도 다른 엔진이 된다. 버전을 말하지 않는
  폴더는 목록에 올리지 않는다.
  **배포본이 죽던 결함을 잡았다.** `EnableMsixTooling=false` 로 두었더니 `dotnet publish`
  산출물에서 앱의 리소스 색인(`JBroLauncher.pri`)과 컴파일된 XAML(`.xbf`)이 빠지고, 그
  실행 파일이 창을 띄우기도 전에 `0xC000027B` 로 죽었다. **빌드 폴더에서는 그 파일들이 옆에
  있어서 멀쩡히 떴다** - 배포본을 실제로 세워 보지 않았으면 못 봤을 자리다. 비패키지로
  배포하더라도 이 스위치는 켜 둔다.
  **확인한 것.** 스크래치패드에 위 모양대로 설치본을 세우고(런처는 publish 산출물, 엔진은
  `Editor/v0.1.0`), 그 런처가 정상으로 떴다. 테스트는 가짜 설치본을 세워 ① 실행 파일이 있는
  폴더만 찾고 ② 버전이 폴더 이름이 아니라 실행 파일에서 오며 ③ 없는 루트에서 터지지 않는
  것을 잰다. **화면을 눌러 본 확인은 아직 없다** - 시작 메뉴에 없는 앱이라 화면 조작 권한을
  받지 못했다.

- **D-104. `jbroc` 은 라이브러리와 실행 파일로 나누고, 괄호 안의 줄바꿈은 문장을 끝내지 않는다.** (2026-09-17)
  (`Updates` jbroc-rules §2·§3.3, jbroscript-syntax §2)
  렉서·파서를 시작하기 전에 빡대리에게 넷을 물어 정했다.
  **모듈.** `JBroScriptCompiler`(정적 라이브러리, Tier E, `<JBro/ScriptCompiler/...>`)에 렉서·파서와 이후의
  타입체커·이미터를 두고, `JBroc`(실행 파일)은 명령줄만 맡는다. 에디터(`JBroEditor` + `JBroEditorHost`)와 같은
  모양이고, `JBroTests` 가 라이브러리를 직접 테스트할 수 있다. 실행 파일 하나에 모두 넣으면 테스트가 그 코드에
  닿으려고 소스를 따로 끌어와야 한다.
  **줄바꿈.** 문장 끝은 줄바꿈이지만 **`( )` 와 `[ ]` 안의 줄바꿈은 문장을 끝내지 않는다.** 긴 호출
  (`Raycast(from,⏎ down, 1.0, ref hit)`)을 나눠 쓸 수 있게 하기 위해서다. `{ }` 는 블록이라 해당하지 않는다.
  Python·Kotlin 과 같은 규칙이다. 버린 안은 "줄바꿈은 예외 없이 문장 끝" 이다(단순하지만 긴 호출을 나눌 수 없다).
  **진단 번역.** `jbroc` 전용 파일 `Localization/jbroc/<로케일>.yaml` 을 두고 JBroCore 의 `Yaml.h` 로 `jbroc` 이
  직접 읽는다. 파일 모양과 로케일 이름(`ko-KR`·`en-US`)은 에디터의 것과 같다. 에디터의 `LocalizationTable` 은
  `JBroEditor` 모듈 안에 있어 `jbroc` 이 기댈 수 없고, 그것을 공용 모듈로 내리는 리팩터링은 지금 할 이유가 없다.
  **[제안] 문법.** 문법 문서의 [제안] 항목(예약어 목록, `switch`/`case`, 생성자 모양, `is not null`, `for` 의 세 모양)은
  **제안대로 파싱한다.** 문법 강조도 이미 제안대로 칠하고 있어 둘이 같아진다. 제안이 바뀌면 파서를 고친다.
  **보충(2026-09-18, 빡대리 확인): 파서는 한 번에 읽고 선언과 식은 모양으로 가른다.** jbroc-rules §2 가 확정으로 적은
  "두 번 훑는다(타입 이름을 먼저 모은다)" 를 바꾼다. 스크립트 파일에서 모은 타입 이름으로는 엔진 타입(`Collision2D`)을
  알 수 없어 `Collision2D hit` 를 가르지 못하기 때문이다. 이 언어의 식에는 이름 두 개가 나란히 오는 모양이 없으므로
  "타입 + 이름" 으로 시작하는 문장은 선언이다. 모든 파일의 타입 이름을 모으는 일은 타입체커의 이름 해석으로 옮긴다.
  파일 하나만으로 파싱되므로 편집기(`jbroc --lsp`)에도 맞다. 구현과 검증은 jbroc-rules §11.2.

- **D-105. `JBroc` 은 진단을 MSVC 모양으로 내고, 번호는 코드마다 고정한다.** (2026-09-18)
  `jbroc` 의 명령줄 실행 파일(`Modules/JBroc`, D-104)의 계약이다. 편집기의 빌드 태스크와 빌드 스크립트가 이것에 기댄다.
  **출력.** 진단 한 줄은 `<절대 경로>(<줄>,<열>): error JBC<번호>: <메시지>` 이고 표준 출력으로 간다. VS Code 의
  `$msCompile` 매처가 그대로 읽는 모양이다. 그 매처는 경로를 절대 경로로만 받으므로(upstream `problemMatcher.ts` 의
  `fileLocation: Absolute`) 상대 경로를 받아도 절대 경로로 바꿔 낸다. 명령줄과 파일의 문제는 표준 에러로 간다.
  **번호.** 렉서는 1000 번대, 파서는 2000 번대이고 **코드마다 적어 고정한다.** 열거형 순서에서 뽑으면 코드를 하나 끼워
  넣을 때 이미 내보낸 번호가 밀린다.
  **종료 코드.** 0 에러 없음, 1 소스에 에러, 2 명령줄이나 파일 문제(1 보다 우선), 3 `JBroc` 자신의 결함.
  **언어.** 기본 `ko-KR`, 폴백 `en-US`, `--locale` 로 고른다. 번역 표는 실행 파일 옆 `Localization\jbroc` 에서 읽는다.
  표가 없으면 메시지를 키로 내되 종료 코드는 그대로다.
  **사람 없이 부르는 도구다.** 단언은 대화상자가 아니라 표준 에러로 가고, 잡히지 않은 예외도 알리고 끝난다(D-69 와 같은 이유).
  구현 세부와 검증, 만들며 잡은 결함 둘(Debug 단언 대화상자로 멈춤, 한글 경로를 코드 페이지 949 로 읽어 난 예외)은 jbroc-rules §11.3.
  **뮤테이션(2026-09-18).** 변이 16개 중 15개를 테스트가 잡았다. 남은 하나(`lexically_normal` 을 뺌)는 MSVC 의 `absolute` 가
  `GetFullPathNameW` 로 이미 경로를 정리해서 생긴 동치라, 테스트를 지어내지 않고 그 호출을 지웠다(jbroc-rules §11.3).

- **D-106. 3D 는 2D 와 같은 뼈대로 세우고, 월드 캐시는 분해된 값이며, 깊이는 메시가 있는 뷰에만 단다.** (2026-09-18)
  사용자 지시("3D 프레임워크 검토 및 2D 와 맞물리게 병렬 구현")로 시작했고 계획과 상태는
  `tasks/framework3d-plan.md` 에 있다. 이 결정은 1단계에서 정한 것이다.
  - **컴포넌트**: `Transform3D` 에 월드 캐시(`worldPosition`·`worldRotation`·`worldScale`·`worldValid`,
    `NoSerialize | ReadOnly | Category("World cache")`). **행렬이 아니라 분해된 값이다** - `Matrix4x4` 는
    `JBroGraphics` 소유(§10.1)라 컴포넌트 라이브러리가 들 수 없고, 스크립트 프렐류드에 렌더러 타입이 새면
    안 된다(§5). 대가는 비균등 스케일 아래 회전의 전단이 자식에게 안 가는 것(Unity 와 같다). `Camera3D` 는
    2D 와 같은 이름(`projection`·`orthographicSize`·`nearPlane`·`farPlane`·`clearColor`·`primary`) +
    `verticalFieldOfView`. `MeshRenderer3D` 에 `tint`·`visible`.
  - **수학**: `Math3D.h` 는 hot-path inline 만(벡터·사원수). 행렬 함수는 `Framework3DSystem/Math3DMatrix.h`.
    규약은 렌더러와 같다 - 열 벡터, `values[row*4+col]`, 오른손, 카메라는 -Z, 깊이 0..1. 사원수 곱은
    해밀턴이고 `Rotate(Multiply(a, b), v) == Rotate(a, Rotate(b, v))`. 오일러는 Z→X→Y(Unity 순서).
  - **시스템**: `Transform3DSystem`(100)·`Camera3DSystem`(300)·`MeshRender3DSystem`(400), `RenderWorld3D`,
    `RenderBridge3D`. 2D 와 실행 순서 번호까지 같다. 부모 트랜스폼이 꺼져 있으면 자식은 뿌리가 되지 않는다
    (A4 의 함정을 처음부터 피했다).
  - **메시 자원**: `Renderer::RegisterMesh(vertices, indices) -> AssetHandle`, `UnregisterMesh`.
    핸들 모양이 `AssetHandle` 인 것은 `MeshSubmit` 이 그 타입이기 때문이고 발급자가 렌더러라는 것은
    `MeshLibrary`(Framework3DSystem, `AssetId → AssetHandle`)만 안다. 빌트인 정육면체가 `builtin/cube`
    (`MakeStableTypeId` 해시) 로 팔린다. `[가정]` `AssetSystem` 이 실제로 로드하게 되면 그쪽으로 옮긴다.
    `MeshRender3DSystem` 이 빈 핸들을 `meshId` 로 매 프레임 해석해 컴포넌트에 써 둔다.
  - **렌더러**: 메시 파이프라인(인스턴스 = 월드 4x4 행 넷 + tint, 푸시 상수 = 뷰·투영, 램버트 하나 + 앰비언트,
    깊이 `LESS_EQUAL` 쓰기, 뒷면 컬링, 화면에서 시계 방향이 앞면 - 처음 "CCW 가 앞면" 이라 적고 정육면체를 그렇게
    감았던 것은 틀렸고 D-108 의 뮤테이션이 잡아 고쳤다). 셰이더 `BuiltinMesh.hlsl` 을 `Compile.ps1` 에 더했다.
    **깊이 텍스처는 `BeginFrame` 이 타깃 크기로 미리 확보한다**(백버퍼용·프레임 타깃용 둘) - 디바이스가
    프레임 안에서 자원을 만들지 않기 때문이다. **깊이 첨부는 메시가 있는 뷰에만 단다** - 스프라이트만
    있는 2D 프레임은 전과 같은 패스다. `[가정]` 한 뷰에 스프라이트와 메시가 함께 오면 깊이가 붙은 패스에
    깊이 없는 스프라이트 PSO 가 그려진다. 2D·3D 프로젝트가 배타적이라 그 뷰는 지금 없다.
  - **D3D12**: `BeginRenderPass` 가 깊이 첨부를 받는다(`ResolveDepthStencil`, `DEPTH_WRITE` 전이, 네이티브
    렌더 패스의 깊이 설명자, 비네이티브 경로의 `ClearDepthStencilView`). D32Float 라 스텐실은 `NO_ACCESS`.
  - **검증**: framework3d-plan §2.6. 뮤테이션 MUT3D_RESULT.
  - **없는 것**: 물리 3D 시스템, 재질 해석, 3D 스크립트 서비스, 씬 파일의 3D 저장 확인. 뒤의 것은 2D 와 같은
    `ReflectedYaml` 길이라 될 것이지만 재지 않았다 - `[열림]`.

- **D-107. D3D11 백엔드는 즉시 컨텍스트로 같은 RHI 계약을 채우고, 셰이더는 API 마다 다른 바이트코드를 받는다.**
  (2026-09-18, framework3d-plan 2단계) `JBroD3D11RHI` 모듈. 슬롯·세대 핸들은 D3D12 와 같은 모양이고 프레임
  슬롯은 하나, 펜스·디스크립터 힙·은퇴 펜스는 없다(참조 계수가 수명을 지킨다). 백버퍼는 제시 직전에 사본을 떠서
  되읽는다(플립 모델). 푸시 상수는 파이프라인마다 b0 상수 버퍼 하나. `GraphicsApi::D3D11` 은 enum 끝에 더해
  저장된 숫자가 밀리지 않는다. **바이트코드**: 같은 HLSL 을 dxc(DXIL)와 fxc(SM 5.0 DXBC)로 함께 굽고 렌더러와
  에디터 UI 가 `GraphicsApi` 로 고른다(`PickShader`). fxc 헤더의 `BYTE` 는 `JBro::Sm5` 네임스페이스 안에서만
  준다. `.hlsl` 은 ASCII 로 쓴다(fxc 가 BOM 을, dxc 가 BOM 없는 한글을 거절한다 - §14 BOM 규칙의 예외).
  에디터와 게임 호스트는 `graphicsApi` 설정으로 모듈을 고른다. 테스트: 스프라이트·메시 픽셀 테스트를 두
  백엔드에 템플릿으로 돌리고 D3D11 스모크(클리어·제시·크기 바꾸기·되읽기·프레임 안 자원 거절·검증 0)를 더했다.
  **함정 둘을 문서에 남겼다**(framework3d-plan §2.7): 플립 모델의 되읽기, 그리고 `%TEMP%` 아래 워크트리에서
  MSBuild 가 헤더 의존을 기록하지 않아 헤더 뮤테이션이 헛도는 것 - 워크트리를 `F:\AI\wt` 로 옮겼다.
  뮤테이션 10/13(`F:\AI\wt` 로 옮긴 뒤 헤더 변이 둘도 죽었다). 살아남은 것: `Present` 의 VSync 인자(관측할
  손잡이 없음), 알파 블렌드 끄기(픽셀 테스트가 반투명을 그리지 않는다 - `[열림]`), 그리고 "프레임 안 텍스처 생성"
  변이는 패턴이 안 맞아 적용되지 않았다(스모크 테스트가 그 경로를 직접 본다).
- **D-108. Vulkan 백엔드는 1.3 동적 렌더링으로 같은 RHI 계약을 채우고, 셰이더는 SPIR-V 를 세 번째 바이트코드로 받는다.**
  (2026-09-18, framework3d-plan 3단계) `JBroVulkanRHI` 모듈. 슬롯·세대 핸들은 D3D12 와 같은 모양이고 프레임
  슬롯은 스왑체인의 `maxFramesInFlight`(상한 3)다. 슬롯마다 명령 버퍼·펜스·획득 세마포어·디스크립터 풀이 있고,
  파기는 은퇴 목록에 넣어 슬롯 펜스가 끝난 뒤 지운다. `vulkan-1.dll` 은 실행 시간에 열어 실행 파일이 SDK 를 링크하지
  않는다. 좌표는 높이 음수 뷰포트로 D3D 와 맞추고 앞면은 `CLOCKWISE` 다. 스왑체인 이미지는 표면 크기로 만들되
  계약의 크기는 요청값으로 남긴다. 되읽기는 제시 직전 사본(D-107 과 같다). 검증 오류는 `VK_EXT_debug_utils` 의
  ERROR 메시지 수다. **바이트코드**: 세 `Compile.ps1` 이 Vulkan SDK 의 dxc 로 `*_SPV.generated.h` 를 더 굽고
  (`-fvk-t-shift 8 0 -fvk-s-shift 16 0`), 푸시 상수 b0 은 `JBRO_SPIRV` 매크로로 두 표기를 나눈다 - DXIL·DXBC 는
  바이트 하나도 바뀌지 않았다. `PickShader` 와 `EditorUI::Initialize` 가 `GraphicsApi::Vulkan` 에 SPIR-V 를 준다.
  에디터·게임 호스트는 `graphicsApi` 설정으로 세 모듈 중 하나를 고른다. 테스트: 스프라이트·메시 픽셀과 텍스처
  바인딩(고의 실수는 Vulkan 에서 너비 0 뷰포트)과 에디터 화면 테스트를 Vulkan 에도 돌리고 Vulkan 스모크를 더했다.
  실측·가정은 framework3d-plan §2.8 에 있다. Vulkan 헤더는 `ThirdParty/Vulkan-Headers`(SDK 1.4.350.0, Apache-2.0)에
  넣어 클론이 SDK 없이 빌드된다. 뮤테이션 14/15 - 살아남은 것은 미룬 파기를 바로 지우는 변이(관측 불가, `[열림]`).
  살아남았던 앞면 규약 변이가 **1단계의 정육면체 감김 결함**을 드러냈다(바깥 면이 컬링되고 있었다, §2.8) - 시계 방향으로
  고쳤고, 반투명 스프라이트 픽셀 테스트를 더해 알파 블렌드 변이도 세 백엔드에서 죽였다.
- **D-109. 트랜스폼 기즈모는 카메라 행렬만 아는 수학 위에 서고, 끌기 하나는 커맨드 하나다.**
  (2026-09-18, framework3d-plan 4단계) `GizmoModel`(JBroEditor 공개 헤더, ImGui 를 모름)이 뷰-투영과 화면 사각형으로
  손잡이 픽셀 좌표·집기·끌기를 낸다. 이동은 축 직선과 마우스 광선의 최근접점, 자유 이동은 화면 평면 교점, 회전은
  화면 각도(부호는 축을 조금 돌려 본 투영으로 잰다), 크기는 축 위치의 비율. `Widget::Gizmo` 가 ImGui 로 그리고 끌며
  손잡이마다 hovered/active Id 를 둔다. `GameViewPanel` 이 렌더러의 지난 프레임 카메라(`GetLastViewCamera`)로
  게임 그림 위에 얹고, 끌기를 `GizmoEditing` 이 편집으로 옮긴다: 끄는 동안 필드에 직접 쓰고 놓으면 편집 전 값으로
  되돌린 뒤 `SetPropertyCommand` 묶음 하나를 실행한다(인스펙터 드래그와 같은 길, §11.3). 대상은 맨 위 선택들이고
  주된 것의 월드 델타를 각자의 부모 좌표계로 돌린다. 3D(`Transform3D`)와 2D(`Transform2D`, `planar`)가 같은 뼈대다.
  모드는 단추 줄(로컬라이징 키 `gizmo.*`)과 W·E·R. 테스트: 수학 테스트와 에디터 끌기 테스트(이동·되돌리기·회전·크기).
  실측·가정·열린 것은 framework3d-plan §2.9·§3. 뮤테이션 9/11 - 살아남은 둘은 동치 변이(§2.9).
- **D-110. 렌더러 성능은 벤치마크로 재고, 메시는 종류마다 드로우 하나며, 백엔드는 프레임 안에서 디스크립터를 다시 쓴다.**
  (2026-09-18) `JBRO_BENCH=1` 로 `JBroTests.exe` 를 실행하면 테스트 대신 벤치마크가 돈다(`Tests/RendererBenchmark.cpp`,
  세 백엔드 같은 장면, Release 로 잰다). 그것으로 찾아 고친 셋: (1) 업로드가 뷰 안에서 메시를 슬롯별로 모아
  (계수 정렬) 종류마다 드로우 하나(`MeshRun`) - 16000 개 정육면체가 드로우 하나, 프레임 0.95 → 0.43ms(D3D12);
  (2) D3D12 가 드로우마다 디스크립터를 복사해 512 개째에서 나머지 드로우를 조용히 버리던 것 - 프레임 안에서
  스테이징한 테이블 16 개를 기억해 다시 걸고 텍스처 몫을 4096 으로, Vulkan 도 set 16 개를 같은 식으로; (3) 인스턴스
  배열을 항목마다 `Add` 하던 0.3ms - 한 번에 크기를 잡고 자리에 쓴다. 전후 표와 계측·되돌린 시도는
  framework3d-plan §2.10. **렌더러·백엔드의 성능 변경은 이 벤치마크의 전후 숫자를 문서에 남긴다.**
  이어진 그래픽스 리뷰(§2.11)에서 스프라이트가 깊이 패스 위에 있을 때의 파이프라인 포맷 위반, D3D12 되읽기의 펜스
  값 충돌과 `AbortFrame` 상태 어긋남, D3D11 의 느린 상수 버퍼 길과 일부 쓰기의 0 채움 등을 고쳤다. RHI 파이프라인에
  `depthTest`·`depthWrite` 가 생겼다.
- **D-111. 에셋 시스템은 `tasks/asset-plan.md` 의 설계로 세운다 - 이진 UUID, 타입별 풀, GPU 는 프레임워크가 든다.**
  (2026-09-18) 기존 엔진의 에셋 시스템과 그쪽 후속 문서를 읽고 다시 설계했다(asset-plan §1). 사용자가 확정한 것:
  (1) 128 비트 식별자는 JBroCore 의 `Uuid { uint64 high; uint64 low; }` 하나이고 `AssetId` 는 그 별칭이다
  (`using`, 별개 타입 없음 - 아이디 역할에 더 가질 것이 없다). `Generate` 는 버전 4 난수, `FromName` 은 버전 8 이름
  해시라 둘이 겹치지 않는다. 텍스트는 파일에 적을 때만 만든다 - 기존 엔진은 문자열 GUID 위에 `Guid128` 을 덧붙여
  두 벌이 됐다. 캔버스 파일의 `spriteId:` 는 이제 32 자리 16 진수다(이전 파일은 없다). (2) 이미지 파일 하나는 **Texture 와 Sprite 두 에셋**으로
  등록된다. Sprite 는 임포트 때 자동으로 생겨 사용자는 파일 하나만 본다. 3D 재질은 Texture 를 참조한다.
  (3) 에셋 폴더는 `Contents/Assets` 이고 `.jproject` 의 `AssetDirectory` 키(기본값 `Contents/Assets`)가 정한다.
  `AssetIgnorePatterns` 는 스캔과 파일 감시 둘 다에 적용한다 - 기존 엔진은 감시에만 적용해 숨김 폴더의 파일이
  에셋으로 등록됐다. (4) 재질은 D-33 의 Shader Graph 방향을 유지한다. 자료 모델은 `{ Shader 에셋, 파라미터 블록,
  텍스처 슬롯 }` 이고 첫 구현은 빌트인 셰이더만 Shader 에셋으로 등록한다 - 사용자 셰이더 임포트는 나중에 Shader
  에셋을 만드는 길이 하나 더 생기는 것이라 재질과 렌더러가 바뀌지 않는다. 그 외 설계(타입별 풀과 index+generation
  핸들, 에셋은 CPU 자료만이고 GPU 는 `SpriteLibrary`·`MeshLibrary` 가 드는 것, 캔버스 단위 참조 수, 프레임 경로에
  조회 없음)는 asset-plan §2. `[열림]` 이미지 디코더 `stb_image` 도입, `SpriteSubmit` 의 UV 사각형(D-32 ABI).
  **1 단계(레지스트리·메타·스캔·`.jproject` 키)가 섰다**(`ffdddb3`·`ade7e2a`, asset-plan §3-1). 메타 파일은 경로를
  적지 않고(옮겨도 아이디가 산다), 게임 실행은 메타를 만들지 않는다(`createMissingMeta` 는 에디터만 참).
  이미지 디코더는 `stb_image` 로 확정했다(2026-09-18, 임포트 경로만). `SpriteSubmit`·GPU 인스턴스의 UV 사각형도
  확정했다(2026-09-18) - 3 단계에서 D-32 ABI 를 고칠 때 Decision 으로 적는다.
  **2 단계(타입별 풀·텍스처와 스프라이트 로드·해석 패스·호스트와 에디터 배선)가 섰다**(`931998d`, asset-plan §3-2).
  `AssetSystem` 의 `LoadTexture/LoadSprite/LoadMesh/LoadMaterial/LoadShader` 는 없다 - 타입은 레지스트리가 알고 결과
  핸들의 상위 4 비트가 타입을 말한다.
- **D-112. 파일 시스템은 플랫폼이 관리한다.** (2026-09-18) 사용자 결정: 플랫폼마다 읽는 길이 다르다(Windows 는 파일,
  Android 는 APK 에셋, Web 은 가상 파일 시스템). `IPlatform` 에 `ReadWholeFile`·`WriteWholeFile`·`FileExists`·
  `DirectoryExists`·`EnumerateDirectory`(방문자, 폴더에 거짓을 돌려주면 내려가지 않음)가 있고 경로는 UTF-8 이다. 기본
  구현은 "파일 시스템이 없다"(거짓) - 테스트의 가짜 플랫폼과 아직 붙이지 않은 Web·Android 가 그것이다. Windows 는
  `filesystem::path` 의 UTF-8 생성자를 거쳐 와이드로 연다(`fopen_s` 는 ANSI 라 한글 폴더에서 조용히 실패한다).
  **엔진 모듈은 파일을 직접 열지 않고 이것을 거친다** - `AssetRegistry`·`AssetMetaFile` 이 첫 사용자다(JBroAsset →
  JBroPlatform 의존이 생겼다). **이전 완료**(2026-09-18): `YamlDocument::Load`·`YamlWriter::Save` 를 없앴다(Tier S 는
  플랫폼을 볼 수 없어 부르는 쪽이 읽어 `Parse` 한다), `LoadCanvasFile`·`SaveCanvasFile` 을 없애고 에디터가 플랫폼으로
  읽고 써서 `ReadCanvasText`·`WriteCanvasText` 에 넘긴다(Canvas 모듈은 플랫폼을 보지 않는다), `LoadProjectFile` 과
  `LocalizationTable::Load` 는 `IPlatform&` 을 받는다(에디터는 플랫폼을 만든 뒤에 로케일을 읽는다). **남긴 예외 둘**:
  `EditorTheme.cpp` 의 아이콘 글꼴은 런처 인자가 ANSI 라(D-97) C 런타임으로 연다 - 인자 인코딩이 UTF-8 로 정리되면
  옮긴다. `JBroScriptCompiler` 의 진단 메시지 파일은 컴파일러 도구(`jbroc`)의 것이라 엔진 모듈 규칙 밖으로 본다.
  **실측**: 플랫폼의 경로는 UTF-8 이므로 `USERPROFILE` 같은 ANSI 환경 변수는 와이드로 받아 UTF-8 로 바꿔 넘긴다.
  UTF-8 이 아닌 바이트는 변환이 던지는데 Windows 플랫폼은 그것을 잡아 빈 경로(= 거짓)로 만든다.
  테스트 `Tests/PlatformFileTests.cpp`.
- **D-113. 스프라이트는 텍스처와 UV 사각형을 들고 텍스처가 같은 이웃을 드로우 하나로 묶는다.** Updates: D-32, D-54.
  (2026-09-19) `SpriteSubmit` 은 `sprite` 대신 렌더러가 `RegisterTexture` 로 발급한 `texture`(비면 1x1 흰색 = 틴트만),
  `float uvRect[4]`(uMin, vMin, uScale, vScale, 기본 전체), `SpriteFilter filter`(기본 Nearest)를 든다. GPU 인스턴스는
  ATTRIBUTE4 로 UV 사각형을 받아 **60B** 다(4x4 시절 80B 보다 여전히 작다). 셰이더는 `t0`/`s0` 를 샘플링하고
  `uv = (x + 0.5, 0.5 - y) * zw + xy` 다(정점 y 는 위, 텍스처 행은 아래로). 렌더러는 제출 순서를 바꾸지 않고 텍스처·샘플러가
  같은 이웃만 `SpriteRun` 으로 묶어 드로우 하나로 낸다 - 정렬은 프레임워크의 일이다. 죽은 텍스처 핸들은 흰색으로 그리되
  `staleTextureSpriteCount` 로 센다. `Renderer::RegisterTexture/UpdateTexture/UnregisterTexture` 는 `RegisterMesh` 와 같은
  규약(프레임 밖, index+generation)이다. **GPU 텍스처는 `SpriteLibrary`(Framework2DSystem)가 든다**(asset-plan §2.5):
  스프라이트 에셋 핸들의 슬롯으로 찍는 배열이라 프레임 경로에 조회가 없고, 텍스처는 처음 만날 때 한 번 올리며
  `pixelGeneration` 이 바뀌면 같은 핸들에 다시 올린다. 해석은 렌더 추출(Update) 단계에서 한다 - 렌더러 프레임 밖이라
  업로드가 허용되는 자리다. `SpriteRenderer2D` 에 `frameIndex` 가 생겼다(넘치면 마지막 칸). `[열림]` `size`·`pivot` 은
  저작 값 그대로다 - 프레임 픽셀 / PPU 로 크기를 정하는 것(기존 엔진 방식)은 정하지 않았다.
  벤치마크(Release, RTX 2080): **회귀가 있었고 절반을 되찾았다.** 같은 기계 상태에서 3 단계 이전 커밋(A)과 잇달아 재어 소음을 갈랐다(메시 장면은
  둘이 같다). 스프라이트 60000, avg ms(제출/끝):
  A `661366a`: D3D12 0.80(0.31/0.49), D3D11 0.59~0.85(0.21~0.36/0.38~0.49), Vulkan 0.96~1.12(0.21~0.29/0.75~0.83).
  B `3432ed0`(두 번 지나감): D3D12 1.44~1.85(0.47~0.58/0.96~1.27), D3D11 1.34~1.50(0.48~0.54/0.87~0.96), Vulkan 1.89~1.94(0.45/1.43~1.49).
  C 한 번 지나감(이 커밋): D3D12 1.29~1.31(0.54~0.55/0.74~0.77), D3D11 1.20~1.49(0.52~0.67/0.68~0.83), Vulkan 1.57~1.69(0.46~0.51/1.11~1.18);
  텍스처 둘·묶음 600: D3D12 1.29~1.52, D3D11 1.25~1.28, Vulkan 1.74~1.77(묶음 600 개의 값은 0.1ms 안이다).
  남은 차이의 원인은 크기다: 패킷이 60B → 80B(`texture`·`uvRect`·`filter`), 인스턴스가 44B → 60B 라 제출의 memcpy 와
  업로드 힙(write-combined)으로의 memcpy 가 각각 1/3 늘었고, 픽셀 셰이더가 텍스처를 샘플링한다. `[진행 예정]` 인스턴스를
  40B 로 줄인다: 틴트를 `UByte4Norm`(4B), UV 사각형을 16 비트 정규화 넷(8B, 세 백엔드에 `UShort4Norm` 정점 형식 추가).
  그러면 3 단계 이전(44B)보다 작아진다. 패킷 쪽은 `material` 이 아직 읽히지 않으므로 그대로 둔다. → D-114 에서 했다.
  뮤테이션: 6 개 중 5 죽음(묶음을 절대 합치지 않음, 죽은 핸들 안 셈, uMin 안 옮김, 라이브러리 UV 의 x 를 y 에서, 라이브러리가 매번
  다시 올림; 19 분). 살아남은 하나(`RegisterTexture` 의 바이트 수 검사 제거)는 **동치**다 - 백엔드의 `WriteTexture` 가 같은
  크기 오류를 이미 거절해 결과가 같다. 렌더러의 검사는 텍스처를 만들고 버리는 낭비를 막는 것뿐이라 그대로 둔다.
- **D-114. 스프라이트 GPU 인스턴스는 40 바이트다 - 틴트는 바이트 넷, UV 사각형은 16 비트 정규화 넷.** Updates: D-113.
  (2026-09-20, `5caaa94`) RHI 에 `VertexFormat::UShort4Norm`(D3D `R16G16B16A16_UNORM`, Vulkan `R16G16B16A16_UNORM`)이
  생겼다. 셰이더는 정규화 형식을 0..1 의 float4 로 받으므로 HLSL 과 바이트코드는 바뀌지 않았다. 틴트와 UV 는 0..1 로
  잘리고 반올림된다(틴트 0.5 → 128 → 0.502, 픽셀 테스트의 오차 0.02 안). 8K 텍스처에서도 UV 정밀도는 1/8 텍셀이다.
  60000 개의 인스턴스 업로드가 3.6MB → 2.4MB 다. 벤치마크(Release, RTX 2080, 같은 기계 상태의 A/B): 40B(이 커밋, 조용한 기계): D3D12 1.03~1.09(제출 0.33~0.38/끝 0.70~0.72), D3D11 1.26~1.29(0.56~0.57/0.71), Vulkan 1.30~1.49(0.34~0.48/0.96~1.01); 텍스처 둘·묶음 600: D3D12 1.14~1.18, D3D11 1.56~1.63, Vulkan 1.35~1.69. 60B 한 번 지나감(앞 실측, D-113): D3D12 1.29~1.31, D3D11 1.20~1.49, Vulkan 1.57~1.69. 3 단계 이전: D3D12 0.80, D3D11 0.59~0.85, Vulkan 0.96~1.12. 즉 D3D12·Vulkan 은 회귀의 절반을 더 되찾았고 D3D11 은 거의 그대로다. 남은 +0.2ms 는 패킷 80B 의 제출 memcpy 와 픽셀 셰이더의 샘플링이다(같은 세션의 A 측 재측정은 다른 세션의 빌드가 겹쳐 메시 장면까지 두 배로 나와 버렸다).
  뮤테이션: 6/6 죽음(세 백엔드의 `UShort4Norm` 을 바이트 형식으로, UV 를 255 로 접음, 알파 항상 불투명, 틴트 자르기 제거 - 마지막 것은 처음에 살아남아 1.5·-1 틴트를 되읽는 픽셀 검사를 더한 뒤 죽였다). 뮤테이션 러너의 첫 회차는 A/B 스크립트가 워크트리 체크아웃 뒤 `tasks/*.md` 를 LF 로 얹지 않아 33 초 만에 가짜 '전부 죽음' 이 나왔고, 얹은 뒤 다시 돌렸다(전체 스위트는 조용한 기계에서 91 초).
  `[열림]` 틴트가 1 을 넘는 HDR 틴트는 이 형식으로 표현할 수 없다 - 필요해지면 패킷의 `filter` 옆에 가산 모드 같은 것으로
  따로 정한다.
- **D-115. 캔버스의 에셋 해석은 프레임워크가 하고, 게임 호스트는 프로젝트 파일과 시작 캔버스를 받는다.** (2026-09-20, `be2a6c6`)
  `IFramework::BindCanvasAssets()`(기본 no-op) 가 캔버스의 모든 컴포넌트를 `ForEachReflectedComponent`(JBroCanvas, 캔버스
  파일과 같은 걸음)로 돌며 `AssetSystem::BindComponentAssets` 로 `xxxId` → `xxx` 를 채운다. 잡은 핸들은 프레임워크가
  들고 다음 해석과 종료 때 놓는다 - 에디터가 따로 들던 목록은 없앴다. 호스트 계층이 `Canvas` 를 보지 않아야 하므로(D-42)
  이 자리가 프레임워크다. 게임 호스트의 인자는 `--project <경로>`·`--canvas <경로>` 둘이고(에디터 D-97 과 같은 모양),
  `wmain` 으로 받아 UTF-8 로 바꾼다. 프로젝트 없이 실행하면 빈 프로젝트로 뜬다(지금까지의 동작). 프로젝트가 있으면
  `OpenProjectFile` → 시작 캔버스(`--canvas` 가 이기고 없으면 `Build.StartupCanvas`, 상대경로는 프로젝트 폴더 기준)를
  플랫폼으로 읽어 `ReadCanvasText` → `BindCanvasAssets`. 캔버스를 못 읽으면 표준 출력에 알리고 빈 캔버스로 뜬다. 모르는
  인자·값 없는 인자는 종료 코드 5 다. 두 게임 구성(`Debug_Game2D`·`Debug_Game3D`) 모두 빌드했고 인자 오류와 없는 프로젝트의
  종료 코드(5·3)를 실행으로 확인했다. 테스트 `Tests/GameHostArgumentTests.cpp`, `AssetSystemTests` 의 프레임워크 해석 검사.
  뮤테이션: 5/5 죽음(다시 풀 때 앞 것을 안 놓음, 종료 때 안 놓음, 표 없는 컴포넌트를 걸음, 모르는 인자 무시, 프로젝트의 시작 캔버스가 --canvas 를 이김; 10 분). 셋째는 처음 살아남아 표를 등록하지 않은 컴포넌트를 캔버스에 붙인 검사를 더한 뒤 죽였다.
  `[열림]` `MeshRenderer3D::meshId` 는 빌트인 정육면체(`FromName`)라 레지스트리에 없어 해석 패스가 핸들을 비우고,
  `MeshRender3DSystem` 이 매 Update 에 `MeshLibrary` 로 다시 푼다 - 메시 에셋이 레지스트리에 들어오면 정리한다.
- **D-116. 남은 일은 공용·2D·3D 로 나눠 적고, 에셋 필드는 공용 드롭다운 위젯이며, 에셋 브라우저 패널을 둔다.** (2026-09-20)
  사용자 결정: `tasks/todo.md` 는 공용 남은 일과 Decisions, `tasks/todo-2d.md`·`tasks/todo-3d.md` 가 차원별 남은 일이다.
  Updated by: D-388(차원 사이 순서 - 지금은 3D 가 먼저다).
  3D 는 2D 뒤의 순서라 재질(D-33 첫 구현)·`materialId` 해석·물리 3D·3D 스크립트 서비스·3D 기즈모 항목은 3D 쪽으로 옮겼다.
  에셋 4 단계(에디터)의 결정: (1) 인스펙터의 에셋 필드는 **드롭다운**이다 - 기존 엔진의 `ImFilterCombo`(검색 달린 목록)·
  `ImAssetField` 처럼 **공용 위젯**(`Widget::FilterCombo` → `Widget::AssetField`)으로 만들고, ImGui 를 직접 부르는 컴포넌트
  추가 팝업 등 같은 자리에 **일괄 적용**한다. (2) **에셋 브라우저 패널**을 넣는다(폴더 트리·파일 목록·선택하면 인스펙터에
  임포트 옵션). (3) 파일 감시는 `[논의]` - 기존 엔진은 mtime 폴링이었고, 비동기 감시(`ReadDirectoryChangesW`) 를
  `IPlatform` 뒤에 두는 안을 todo-2d 에 적었다. 스프라이트 크기 정책과 샘플러 선택의 자리도 `[논의]` 로 todo-2d 에 있다.
  이번에는 작업하지 않고 문서만 정리했다.
- **D-117. 파일 감시는 OS 감시를 플랫폼 뒤에, 스프라이트 크기는 에셋의 PPU 로, 샘플러는 프로젝트 기본 + 텍스처 옵션.** (2026-09-20)
  사용자 결정 셋(todo-2d 의 `[논의]` 종결). (1) **파일 감시**: `IPlatform::WatchDirectory` 가 OS 감시(Windows 는
  `ReadDirectoryChangesW`)를 워커에서 돌리고, 이벤트는 경로 문자열만 든 POD 로 메인 스레드 큐에 넘긴다. 메인 스레드가 프레임
  밖에서 꺼내 원본 변경은 `ReloadInPlace`, `.jmeta` 변경은 무시, 이동은 경로만, 삭제는 참조 수 0 까지 유지. 게임 실행에는
  감시가 없다. 폴링(기존 엔진)은 쓰지 않는다. (2) **스프라이트 크기**: `.jproject` 의 `PixelsPerUnit` 을 없애고 PPU 는 에셋
  단위(`SpriteImportOptions.pixelsPerUnit`, 기본 100)다. 크기 = 프레임 픽셀 / 에셋 PPU. `SpriteRenderer2D` 에 `sizeMode
  { FromSprite, Custom }` 을 두되 이번엔 `FromSprite` 만 구현하고 `size` 는 `Custom` 용으로 남긴다. 피벗은 프레임의 값이
  기본이고 컴포넌트의 `pivot` 은 덮어쓰기다. 프로젝트 키는 지금 파싱만 되고 아무 데서도 읽지 않으므로 없애도 옛 파일은
  열린다(모르는 키는 건너뛴다). (3) **샘플러**: `.jproject` 에 `TextureFilter: Nearest|Linear`(기본 Nearest) 를 두고 텍스처의
  임포트 옵션이 덮어쓴다. 컴포넌트에는 두지 않는다. (4) 미리 읽기 워커는 공용 todo 의 `[열림]` 그대로다.
- **D-118. 목록에서 하나를 고르는 칸은 `Widget::FilterCombo` 이고, `AssetId` 필드는 그 위의 `AssetField` 다.** (2026-09-20, `be2e7cd`·`00c0b90`)
  D-116 의 구현. 검색 칸 달린 드롭다운 하나(`FilterCombo`)가 몸이고 `EnumCombo`·`AssetField`·인스펙터의 컴포넌트 추가가 그
  위에 선다 - 검색·빈 글·Enter 동작을 한 곳에서 고친다. `AssetField` 는 이름 뷰와 아이디 뷰를 받고 레지스트리를 보지 않는다
  (위젯 계층이 에셋 모듈의 표를 모르게). 인스펙터가 에셋 필드를 알아보는 규칙은 해석 패스(D-115)와 같다: `JBro.Uuid` 이고
  이름이 `Id` 로 끝나면 에셋이고, 앞부분이 타입 이름이면 그 타입만 보인다(모르는 앞부분은 전부). 편집 뒤 해석은 커맨드를
  골라내지 않고 **커맨드 판번호**를 본다 - `EditorApplication::Tick` 이 UI 프레임 뒤에 판이 움직였으면 `BindCanvasAssets` 를
  다시 부른다. 되돌리기·다시 실행·붙여넣기도 아이디를 바꾸므로 커맨드 종류로 가르면 빠진다. 비용은 캔버스의 컴포넌트를 한 번
  걷고 풀을 조회하는 것이라 에디터에서는 문제가 아니고, 게임 실행에는 커맨드가 없다. 원소 안의 `AssetId`(목록 원소 편집 경로)는
  아직 글자 칸이다. 뮤테이션: FilterCombo 6/6 잡힘(처음엔 짧은 enum 에 검색 칸을 늘 그리는 변이가 살아 "활성 입력 칸 없음"
  검사를 더했다), AssetField 8/8 잡힘.
- **D-119. 스프라이트의 크기·피벗은 에셋이 정하고, 샘플러는 프로젝트 기본을 에셋 시스템이 로드 때 적용한다.** (2026-09-20, `805ef60`·`0e71bd8`)
  D-117 의 구현. (1) `SpriteRenderer2D::sizeMode { FromSprite, Custom }`, 기본 `FromSprite`: 크기 = 칸 픽셀 / 에셋 PPU,
  피벗 = 칸의 피벗. `Custom` 과 풀리지 않은 스프라이트만 저작 `size`·`pivot` 이다 - 텍스처 없는 스프라이트(기존 캔버스·
  테스트)가 그대로 그려지도록. 피벗 덮어쓰기는 따로 두지 않고 `Custom` 이 크기와 피벗을 함께 맡는다(D-117 의 "컴포넌트
  피벗은 덮어쓰기" 를 이 스위치로 읽었다). `SpriteImportOptions.pixelsPerUnit` 기본 100, 0 이하는 100. `.jproject` 의
  `PixelsPerUnit` 은 없앴고 옛 파일의 키는 모르는 키로 건너뛴다. (2) `TextureFilter { Default, Nearest, Linear }` 는
  AssetTypes 에 있고 `.jproject` 의 `TextureFilter`(Nearest|Linear, 기본 Nearest)와 메타의 `Texture.ImportOptions.filter`
  (기본 `Default`) 가 쓴다. **프로젝트 기본은 `AssetSystem` 이 로드·재로드 때 한 번 적용한다**(`SetDefaultTextureFilter`,
  `TextureData::filter`) - 그리는 쪽(라이브러리·시스템·브리지)이 프로젝트를 묻지 않고 `Default` 를 보지 않는다. 엔진은
  프로젝트 파일을 읽은 뒤 `Bind` 전에 넘긴다. 컴포넌트에는 두지 않는다. 뮤테이션: 크기 6 개 중 5 잡힘(높이가 너비를 쓰는 변이가 살아 2x1 칸 검사를 ④ 에 더해 잡았다). 샘플러 10/10 잡힘(프로젝트 기본 미적용, 메타 필터 무시, 틀린 옵션 허용, Default 기본 유지, 프로젝트 키 무시, 라이브러리·시스템·브리지가 필터를 버림, 엔진이 기본을 안 넘김 - 마지막 것은 처음 살아 엔진 호스트 검사를 더해 잡았다).
- **D-120. 메타는 임포트 옵션 블록을 왕복하고, 에셋 편집은 메타 글자 전체를 되살릴 값으로 든다.** (2026-09-20, `e6d3e96`)
  D-116 의 구현(에셋 브라우저·옵션 편집). `AssetMetaFile` 이 `Texture.ImportOptions`·`Sprite.ImportOptions` 를 리플렉션
  표로 읽고 쓴다 - 있는 블록만 적고, 있으면 전부 읽혀야 한다(모르는 키·틀린 enum 이름은 파일 전체의 실패). 에셋 시스템의
  옵션 읽기도 이 파서 하나다. 에디터의 옵션 편집은 `SetAssetMetaCommand` 로 가고 **되살릴 값은 메타 파일의 글자 전체**다 -
  옵션 블록만 뜨면 나머지 키를 잃을 길이 생긴다. 실행은 새 글자를 쓰고 로드된 텍스처·스프라이트를 `ReloadInPlace` 하므로
  핸들이 살아 캔버스가 그 자리에서 새 칸을 본다. 에셋 선택은 오브젝트 선택과 배타이고 인스펙터는 하나만 보인다. 브라우저는
  디스크가 아니라 레지스트리를 보이며, 이미지는 한 줄(Texture 레코드)이다. 인스펙터의 에셋 블록은 컴포넌트와 같은 Id 사슬
  (`슬롯 → ##import → 필드 → ##value`)이라 테스트가 같은 길로 찾는다.
- **D-121. 에셋 폴더 감시는 `IPlatform` 뒤의 OS 감시이고, 적용은 엔진이 프레임 밖에서 한다.** (2026-09-20, `0bea257`)
  D-117 (1) 의 구현. `WatchDirectory`/`StopWatching`/`TakeFileEvents` 와 POD `FileEvent`(경로 글자만, 고정 1024 바이트).
  Windows 는 `ReadDirectoryChangesW` + 워커 스레드 + 고정 고리 버퍼(256, 뮤텍스)다 - 워커는 할당도 `SafePtr` 도 만지지
  않는다. **첫 요청은 워커를 띄우기 전에 건다**(안 그러면 감시 직후의 변경을 놓친다 - 처음 테스트가 그렇게 실패했다).
  넘침(OS 가 버림, 고리가 참, 경로가 김)은 쌓인 것을 다 꺼낸 뒤 `Overflow` 하나로 알린다. `EngineInstance::PollAssetChanges`
  가 적용한다(원본 → 재로드, 이름 → `Rename`, 삭제 → `Unregister`, 생성·모르는 삭제·넘침 → 다시 스캔, `.jmeta` 무시).
  `EngineConfig::watchAssetDirectory` 는 에디터만 참이라 게임 실행에는 감시가 없다. 에디터는 `Tick` 첫머리에서 꺼내고
  다시 스캔했으면 `BindCanvasAssets` 를 돌린다. Web·Android 는 기본(거짓)이다.
- **D-122. 네트워크는 별도 프로젝트로 엔진 없이 먼저 세우고, 기존 엔진의 WS + Reliable UDP 하이브리드를 전용 컨테이너로 잇고,
  동기화는 컴포넌트 풀 스냅숏 델타까지 엔진이 맡는다.** (2026-09-20, [network-plan.md](./network-plan.md))
  지금 엔진에는 네트워크 모듈도 서비스도 없다. 기존 엔진(`Engine/Core/Network`)은 전 플랫폼 WebSocket 기준선 위에 네이티브
  UDP 를 덧대고 그 위에 Reliable UDP(ACK·재전송·RTO·재정렬·프래그먼트·AIMD·피기백)를 끝까지 만들었으나, 오브젝트 복제는 없었고
  웹 호스트도 없었다(§1). 정한 것: (1) `source/JBroNetwork/` 별도 VS 프로젝트. 엔진은 협업 중이므로 **부착 단계 전까지
  `source/JBroEngine/` 아래 파일은 바뀌지 않는다.** 네트워크가 무엇을 참조하는지는 제약이 아니다(엔진 모듈 참조는 엔진 파일을
  바꾸지 않는다). 부착 단계에 엔진에 생기는 것은 `IPlatform` 소켓·`JBroNetworkSystem`·`EngineInstance` 블록 병합·프렐류드 한 줄이다.
  소켓과 시계는 주입받는다.
  (2) 메인 스레드 폴링으로 시작하되 트랜스포트 밖 경계는 전부 POD 큐 꺼내 가기(`TakeEvents`/`TakeMessages`)다 - 콜백을 두지
  않는다. 워커로 옮겨도 서비스 API 가 바뀌지 않게 하기 위해서다. (3) STL 컨테이너 대신 `Array`/`Table`/`String`, 매 틱 경로는
  고정 원형 배열. (4) 동기화는 별도 동기화 컴포넌트 없이 **컴포넌트 타입 단위로 풀을 등록해 스냅숏 델타**를 보낸다. 식별자는
  컴포넌트가 아니라 시스템의 `InstanceId ↔ NetworkObjectId` 표다. 스폰·소멸은 신뢰 채널, 상태는 `UnreliableSequenced`.
  (5) WebRTC DataChannel 을 범위에 넣어 웹끼리 P2P 호스트를 허용한다. 기존 규약 "웹은 서버 불가" 는 "웹은 WebSocket 을 받을 수
  없다" 로 고친다. 시그널링 서버가 필요하고, 네이티브 ↔ 웹 P2P 는 열어 둔다. (6) 검증은 테스트 프로젝트 안에서 호스트 둘을 루프백으로
  잇고, 유실은 기존 `CLossyUdpSocket` 데코레이터를 옮겨 주입한다. **2026-09-20 에 1~5 단계가 섰다**(계획서 §3): 트랜스포트·WS·
  Reliable UDP·복제·부착. 부착에서 엔진에 생긴 것은 `IPlatform::CreateSocketProvider`, 모듈 `JBroNetworkSystem`(`NetworkHost`·
  `CanvasPoolAdapter`·수신/송신 시스템), `Transform2DReplication`, `FrameworkContext::network`·`EngineConfig::networkEnabled`·
  `EngineInstance` 의 네트워크 소유와 블록 병합, 프렐류드 한 줄, 빌드 파일이다. 6 단계(WebRTC)는 피어형 연결·시그널링 서버/클라이언트를
  인메모리 피어로 검증했고, 브라우저 접착(`Web/WebSocketProvider`, Emscripten 전용)은 작성만 했다 - 이 저장소에 웹 도구가 없어
  컴파일도 확인하지 못했다(계획서 §3-6·§3-11). **자원을 잡는 때는 D-125 가 고쳤다** - 캔버스를 묶는 것만으로 복제가 서지 않고,
  게임이 켤 때 선다. 스크립트 경계는 D-37 확장 블록이고 `JBroRuntime::ServiceContext` 에는 넣지 않는다(D-43 과 같은 이유).
- **D-123. 에셋 4 단계 전수 검수(2026-09-20, `2de9f0a`): 감시는 소멸자가 정리하고 죽음을 알리며, 변경 적용은 조용해진 뒤에 하고, 메타는 적히지 않는 값을 쓰지 않는다.**
  세 갈래로 나눠 검수했다(감시·엔진 적용 / 에디터 위젯·패널 / 에셋·스프라이트 파이프라인). 고친 것: (1) `FileWatcher` 는
  소멸자가 멈춤 → 합류 → 핸들 닫기를 한다 - `Shutdown` 없이 파괴되면 joinable 스레드로 `std::terminate` 였다. 워커의
  비정상 종료(대기·읽기 실패)는 로그와 함께 `Overflow` 하나로 알리고 `IsWatching` 이 거짓이 된다. 넘침 때 이름 바꾸기의
  앞 조각을 버린다(무관한 다음 이름 바꾸기와 짝지어졌다). 알림 항목의 경계를 검사한다. 경로 버퍼는 512 바이트다.
  (2) 엔진은 이벤트 뒤 **조용한 프레임 셋**이 지나야 재로드·다시 스캔을 돌린다 - 저장 프로그램은 쓰기가 끝나기 전에도
  알리고 여러 번 알리며, 대량 복사는 하나로 묶인다. 실패한 재로드는 다섯 번까지 다시 한다. 다시 스캔은 새 표에 하고
  폴더를 못 읽으면 전 표를 둔다(`rescanFailed`) - 한 프레임의 실패로 모든 참조가 풀리지 않게. `Overflow` 는 로드된 것
  전부를 재로드한다(다시 스캔만으로는 화면이 옛 그림에 머문다). 이름 바꾸기는 `.jmeta` 를 새 자리에 같이 써 아이디가
  다음 스캔에도 산다. 한쪽만 메타인 이름 바꾸기는 다시 스캔한다. 이벤트 버퍼는 멤버다(스택 128 KB 를 프레임마다 비웠다).
  (3) `FormatAssetMetaFile` 은 옵션 블록이 적히지 않거나 이미지에 스프라이트 아이디가 없으면 글자를 내지 않는다 -
  전에는 빈 `Texture: {}` 를 적어 다음 읽기가 기본값으로 대신했고 옵션이 조용히 사라졌다. `Version` 은 1 만 읽는다.
  메타를 먼저 보고 디코드한다. 표에 있는데 자리가 없는 핸들은 새로 싣는다. 풀이 차서 스프라이트를 못 넣으면 잡은
  텍스처를 놓는다. 0 이하·비유한 PPU 는 로드 때 `DefaultPixelsPerUnit`(AssetTypes 한 곳)으로 바로잡는다. 메타 읽기
  실패는 경로와 줄을 로그에 남긴다. `SpriteLibrary` 는 올리기 실패를 픽셀 세대로 기억해 스프라이트마다 프레임마다
  다시 올리려 들지 않는다. 프로젝트의 `TextureFilter` 오류는 무엇이 되는지 말한다. (4) 에디터: 레지스트리에 판번호를
  두고 에셋 브라우저와 인스펙터의 에셋 목록은 판이 움직였을 때만 다시 모은다(전에는 프레임마다 전부 걸었다).
  `FilterCombo` 는 가장 긴 이름을 항목 수가 바뀔 때만 잰다. `ClearSelection` 이 에셋 선택도 비운다.
  **고치지 않고 남긴 것**(아래 2D 남은 일): 이미지 로드마다 메타를 세 번 파싱하는 것, 메타 오류의 줄 번호가 늘 1 인 것,
  메타 저장이 원자적이지 않은 것(임시 파일 + 바꿔치기가 플랫폼에 없다), `recordsAt` 의 "이미지 하나에 스프라이트 하나"
  가정과 O(N) 걷기, `Custom` 이 크기와 피벗을 함께 맡아 "에셋 크기 + 저작 피벗" 조합이 없는 것. 뮤테이션: 6 개 중 5 잡힘(메타 안 옮김, PPU 안 고침, 판 검사 없음, 빈 스프라이트 아이디 씀, 판번호 안 움직임). 살아남은 것: 다시 스캔 실패 때 전 레지스트리를 비우는 변이 - 감시 중에 에셋 폴더가 사라지는 상황을 테스트가 만들지 못했다(감시 핸들이 폴더를 붙들어 지울 수 없다). 다음에 `ScanAssets` 를 시험 가능한 자리로 빼면 잰다.
- **D-124. 검수에서 남겼던 여섯을 닫았다: 메타는 이미지마다 한 번 파싱하고, 오류는 줄을 말하고, 저장은 바꿔치기이며, 피벗은 크기와 따로 고른다.** (2026-09-20, `d9bf243`)
  D-123 의 "고치지 않고 남긴 것" 을 사용자가 전부 고치라 했다. (1) `YamlDocument` 노드가 시작 줄을 들고(`GetLine`),
  메타 오류는 실패한 키·블록의 줄을 말한다. (2) `IPlatform::MoveFileTo`(Windows `MoveFileExW`, 덮어쓰기·write-through)
  를 두고 `SaveAssetMetaFile` 은 `<meta>.tmp` 에 쓴 뒤 바꿔치기한다 - 쓰다 만 메타로 아이디를 잃지 않는다. 이름 바꾸기의
  메타도 복사가 아니라 옮겨 고아가 없다. 감시는 `.jmeta.tmp` 를 메타처럼 무시한다. (3) 레지스트리에 주인 색인
  (`CollectOwned`)을 두어 주인을 빼면 가리키던 것이 다 빠지고, 엔진은 이벤트마다 레지스트리를 걷지도 "이미지 하나에
  Sprite 하나" 를 가정하지도 않는다. (4) 에셋 시스템은 메타를 이미지마다 한 번 파싱해 주인(Texture) 아이디로 캐시한다.
  `ReloadInPlace`(로드 여부와 무관)와 내리기가 캐시를 비워, 편집한 옵션은 다음 로드가 보고 손으로 고친 메타는 내렸다
  올리면 보인다. (5) `SpriteRenderer2D::pivotMode { FromSprite, Custom }` 이 피벗을 크기와 따로 고른다 - D-117 이 말한
  "컴포넌트 피벗은 덮어쓰기" 그대로이고 D-119 의 결합 해석은 이것으로 대체된다(필드 13). (6) `EngineInstance::RescanAssets`
  로 다시 스캔을 시험할 수 있게 했고(감시 중인 폴더는 지울 수 없지만 이름은 바꿀 수 있어 그렇게 실패를 만든다), 에셋
  브라우저가 감시가 꺼져 있으면 경고 배지를 보인다. 뮤테이션: 7/7 잡힘(다시 스캔 실패 때 비움 - D-123 의 생존 변이가 이번에 잡혔다, 내린 뒤 캐시 유지, 재로드 뒤 캐시 유지, 주인 색인 비움, 피벗이 크기 모드를 따름, 오류 줄 잃음, 임시 파일 남김).

- **D-125. 네트워크는 게임이 켤 때 자원을 잡고 끌 때 돌려준다. 엔진이 호스트를 세우는 것은 스크립트가 켤 대상을 두는 일까지다.**
  (2026-09-20, [network-plan.md](./network-plan.md) §2.4·§3-5)
  D-122 의 부착 단계는 `EngineInstance` 가 `NetworkHost` 를, 프레임워크가 캔버스를 묶으며 복제 서버·클라이언트를 **무조건**
  세우게 했다. 그래서 네트워크를 쓰지 않는 에디터와 단일 플레이도 트랜스포트 1250050 B 와 복제 약 40 MB(기본 설정 계산값)를
  물었고, 그 사실은 어느 문서에도 없었다. 정한 것: (1) 엔진은 `NetworkHost` 를 계속 세운다 - 값 서비스
  (`NetworkSessionService::StartServer` / `Connect` / `Disconnect`)가 부를 대상이 있어야 스크립트가 켜고 끌 수 있다.
  (2) 트랜스포트의 공용 버퍼는 역할을 잡을 때(`Listen`·`Connect`·`HostPeers`·`ConnectPeer`) 잡고 `Close` 가 돌려준다.
  이벤트 큐만은 `Close` 가 방금 넣은 `Disconnected` 를 게임이 다음 프레임에 꺼내 가야 하므로 소멸자까지 산다.
  (3) 복제는 역할이 생긴 뒤에, 그 역할이 쓰는 쪽만 선다(서버 아니면 클라이언트). 캔버스를 묶는 일은 풀의 **등록 순서**를
  기억하는 데까지이고, 복제가 설 때 같은 순서로 넘긴다 - 순서가 곧 타입 번호이므로 양쪽이 같아야 한다.
  (4) `EngineConfig::networkEnabled` 는 남기되 뜻이 "호스트 객체와 스크립트 서비스를 두는가" 로 좁아진다. 켜져 있어도
  자원은 잡지 않으므로 기본값 참을 유지한다. 테스트 둘이 이것을 지킨다(계획서 §3-5의 검증 절). **D-122 의 부착 서술 가운데
  "캔버스를 묶으면 복제가 선다" 는 이것으로 대체된다.**

- **D-126. 네트워크 전수 검수: 상대가 보낸 바이트를 믿던 네 자리를 막고, 꺼져 있던 보간을 켜고, 클라이언트 수에 비례하던
  델타 인코드를 기준별 한 번으로 줄였다.** (2026-09-20, 계획서 §3-8)
  D-122 의 여섯 단계가 테스트를 통과한 뒤, 신뢰할 수 없는 입력이 들어오는 자리와 매 프레임 도는 자리를 다시 읽었다.
  고친 것: (1) `UnreliableSequenced` 의 최근 순번 표가 **상대가 고르는 메시지 ID** 로 자랐다 - 고정 슬롯 64 개로 바꿨다.
  (2) 데이터그램의 채널 바이트를 `UdpProto::Decode` 가 검증한다. (3) 마지막이 아닌 조각은 꽉 차 있어야 한다 - 짧은 중간
  조각을 받으면 조립 버퍼에 앞 메시지의 잔여 바이트가 남은 채 올라왔다. (4) 순번 비교는 부호 있는 거리다 - 32 비트 랩을
  건너는 역전 도착이 중복으로 보이지 않는다. (5) WS 제어 프레임의 FIN·125 바이트 상한을 검사하고, 스크래치를 넘는 시스템
  메시지는 잘라 해석하지 않고 끊는다. (6) 보간: 수신 시스템이 `alpha` 를 1 로 고정해 보간이 꺼져 있었고 `m_dirty` 는 읽히지
  않았다 - 이제 복제가 스냅숏 간격을 재어 계수를 정하고, 간격을 모르면 1 이며, 새 스냅숏도 보간할 것도 없으면 일하지 않는다.
  (7) 델타는 기준마다 한 번만 인코드한다 - 클라이언트 수에 비례하던 비용이 서로 다른 기준의 수에 비례한다.
  (8) `Broadcast` 는 연결을 다시 찾지 않는다. (9) `StartServer` / `Connect` 가 예외를 잡아 거짓으로 돌린다 - D-125 로 그 두
  자리가 예산을 잡는 자리가 되었으므로, 예외가 스크립트 DLL 경계를 넘지 않게 한다.
  **실측 조건을 바로잡았다**: D-122·§3-4 의 스텝당 1.86 ms 는 **클라이언트가 하나일 때**의 값이다.
  `[열림]` `Array` 의 기본 할당자는 실패할 때 `nullptr` 을 돌려주고 `Reallocate` 가 그대로 쓴다 - 진짜 OOM 은 예외가 아니라
  널 역참조이고, 이것은 JBroCore 전체의 정책 문제라 네트워크에서 고치지 않았다.

- **D-127. 기존 엔진의 경로는 `C:\Users\박주형\source\repos\JBroEngine` 이고, 규칙에 적어 둔다.**
  (2026-09-21, `ProjectRule.md` §11.0, [editor-parity-plan.md](./editor-parity-plan.md))
  에디터를 띄운 사용자가 짚었다. 규칙은 §11 내내 "기존 엔진의 `Application/Editor/ImItem/`" 처럼 **상대 경로**로만
  가리켰고, 그 트리가 디스크 어디에 있는지는 어디에도 없었다. 그래서 세션마다 찾아 헤매거나 못 찾은 채로
  "기존에 없다" 고 적었다. 경로를 규칙과 `CLAUDE.md` 에 박고, 화면과 맞닿는 디렉터리 목록을 함께 적었다.
  **경로를 몰라 못 읽은 것과 거기에 없는 것은 다르다** - 이 구분이 §11.4 의 "나란히 놓고 다른 점을 적는다" 를
  지킬 수 있게 하는 전제다.

- **D-128. 뿌리 오브젝트에도 보이는 차례가 있고, 계층의 끌어 놓기는 행을 세 구역으로 나눈다.**
  (2026-09-21, 계획서 §3 단계 1·2)
  사용자가 "하이어라키 뷰에서 순서 바꾸고 자식 부모 해제하는 게 제대로 안 되어 있다" 고 짚었다. 읽어 보니 셋이었다.
  **(1) 뿌리끼리 순서를 바꿀 수 없었다.** 자식은 부모가 `m_children` 으로 차례를 들고 있는데 뿌리는 들 자리가 없어
  풀 순회 순서를 그대로 보여 주었다. `Canvas::GetRootObjects`/`FindRootIndex`/`SetRootIndex` 를 두었다 - 목록은
  **물어볼 때 풀과 맞춘다**(부모가 바뀌는 것은 `GameObject` 안에서 일어나고 Canvas 는 그 자리를 보지 못한다).
  `.jcanvas` 저장도 이 순서로 적는다 - 풀 순서로 적으면 끌어 옮긴 차례가 저장에서 사라진다.
  **(2) 부모 해제가 아예 되지 않았다.** 빈자리에 떨어뜨리는 자리를 `ImGui::Dummy(ImVec2(-FLT_MIN, ...))` 로 만들었는데,
  `Dummy` 는 넘긴 크기를 **그대로** 쓴다(위젯의 음수 폭 규칙이 없다) - 사각형이 뒤집혀 받는 자리가 생기지 않았다.
  `InvisibleButton` 으로 바꾸고 남은 높이가 0 이어도 한 줄은 보장한다. 우클릭 메뉴에도 `부모 해제` 를 두었다
  (기존 엔진 `CLayerTool` 과 같은 자리다).
  **(3) 놓을 자리가 둘뿐이었다.** 줄 사이의 4 픽셀 틈과 줄 자체였다. 기존 엔진처럼 **행 위 25 % = 앞에,
  가운데 50 % = 자식으로, 아래 25 % = 뒤에** 로 바꾸고, 선과 테두리로 무엇이 될지 먼저 보인다.
  곁들여 고친 것: 선택은 누를 때가 아니라 **뗄 때** 한다(누르는 순간 고르면 끌기를 시작하자마자 대상이 바뀐다),
  줄에 대한 판단은 이름을 그리기 **전에** 한다(그 뒤에는 ImGui 의 "마지막 항목" 이 글자라 줄의 빈 곳이 안 눌렸다),
  옮긴 뒤에는 그것을 고르고 **조상을 펼쳐 보여 준다**(접힌 부모 안으로 넣으면 사라진 것처럼 보였다).
  `EditorApplicationTests` 가 실제 마우스 메시지로 세 손짓을 모두 재고, 명령 쪽 계약은 `EditorObjectCommandTests` 가 잰다.

- **D-129. 도크 노드가 스스로 그리는 닫기·창 메뉴 단추를 끈다.** (2026-09-21, `ProjectRule.md` §11.3)
  사용자가 "우측 상단 X 표시도 원래 없어야 한다" 고 짚었다. 탭마다 붙는 X 와 별개로, ImGui 는 도크 노드
  오른쪽 위에 **그 칸의 창을 통째로 닫는 X** 를 그린다. 탭 하나를 닫으려다 그 칸을 전부 닫게 되는 단추다.
  기존 엔진은 `CImDockWindow` 의 기본값(`ImGuiDockNodeFlags_NoWindowMenuButton | ImGuiDockNodeFlags_NoCloseButton`)
  으로 둘 다 꺼 두었고, 같은 값을 `DockSpace` 와 `DockBuilderAddNode` 에 넘긴다. 창마다 고르는 쪽은
  `EditorPanel::HasCloseButton` 이고 그대로다.

- **D-130. 뷰마다 타깃을 가질 수 있게 하고, 그 위에 캔버스 뷰를 세웠다.**
  (2026-09-21, 계획서 §3 단계 5)
  사용자가 "게임 뷰가 왜 기즈모가 뜨고 에디팅이 되느냐, 게임 뷰는 시뮬레이션 뷰이고 유니티의 씬 뷰에 해당하는
  것은 기존 엔진에서 캔버스 뷰였다" 고 짚었다. 맞다 - 기존 `CGameViewTool`(210줄)은 그림을 붙이고 상태만 얹고,
  편집은 전부 `CCanvasViewTool`(1,645줄)의 일이었다. 우리는 캔버스 뷰가 **아예 없어서** 편집을 게임 화면 위에
  얹고 있었다.
  **막고 있던 것은 "한 프레임에 타깃이 하나" 였다.** `Renderer::BeginFrame(FrameTarget)` 이 프레임 전체의
  타깃을 정해 모든 뷰가 거기로 갔다. `CameraParams` 에 `target`·`targetExtent` 를 두어 **뷰마다** 갈 곳을
  고르게 했다. 지우는 것은 "첫 뷰" 가 아니라 **"그 타깃의 첫 뷰"** 이고, 그 목록은 고정 길이 여덟이다 -
  이 경로는 힙 할당이 금지되어 있고(`RendererContractTests` 가 잰다) 처음엔 `Array` 로 썼다가 그 테스트에
  잡혔다. `GetLastViewCamera` 와 게임 뷰의 매 프레임 opt-in(D-63)은 **자기 타깃을 든 뷰를 건너뛴다** -
  둘 다 "게임이 보는 화면" 에 대한 것이라, 게임 뷰를 닫아 두었다고 편집 화면까지 멈추면 안 된다.
  그 위에 `IFramework::RenderEditorView(EditorViewDesc)` 를 두었다. 2D 는 **같은 프레임에 모아 둔 그릴
  것을 그대로** 편집 카메라로 한 번 더 낸다 - 게임 카메라를 빌리지 않으므로 카메라가 하나도 없는 캔버스도 보인다.
  `CanvasViewPanel` 은 팬(오른쪽·가운데 끌기)·줌(마우스 아래 점을 붙잡는다)·격자(배율에 따라 1·2·5·10 으로
  올라가고 열 칸마다 진하다)·원점 두 축·선택 테두리(주된 것이 더 밝다)·피킹(작은 것이 이긴다)·기즈모·
  맥락 메뉴·`맞춤`(고른 것, 없으면 캔버스 전체)을 가진다. 텍스처는 **패널 크기**로 잡되 64 의 배수로
  올려 잡아 패널을 끌 때마다 다시 만들지 않는다.
  `[열림]` 3D 의 캔버스 뷰는 비어 있다(기본 구현이 아무것도 하지 않는다). 기존 엔진이 2D 전용이었으므로
  이식이 덜 된 것이 아니라 아직 없는 것이다. 상자 선택과 폴리곤 버텍스 편집도 남았다(계획서 §4).

- **D-131. 게임 뷰는 시뮬레이션 화면이고, 재생·정지는 재생 전의 캔버스로 되돌린다.**
  (2026-09-21, 계획서 §3 단계 3·4)
  D-130 으로 편집할 자리가 생겼으므로 게임 뷰에서 기즈모와 편집을 뗐다. 남은 것은 그림·레터박스·상태 표시
  (`실행 중`/`정지됨`/`열린 캔버스가 없습니다`/`카메라가 없습니다`)이고, 기존 `CGameViewTool` 과 같다.
  **시뮬레이션 개념 자체가 없었다.** `EngineInstance::Tick` 이 언제나 게임을 돌렸고, 그래서 에디터 화면이 곧
  돌아가는 게임이었다 - 방금 놓은 값이 다음 프레임에 스크립트에 덮어써지는 자리다. 이제 에디터는 **멈춘 채로
  뜨고** F5 로 재생·정지, F6 으로 일시정지한다(기존 엔진과 같은 키).
  **멈춘다는 것은 `Update` 를 건너뛰는 것이 아니다.** 처음엔 그렇게 했다가 게임 화면이 통째로 빈 화면이 됐다 -
  그릴 목록은 `Update` 안의 추출이 만들기 때문이다. `IFramework::SetSimulationEnabled` 가 **스크립트·물리·
  네트워크 시스템만** 세우고(`GameSystem::SetEnabled`), 트랜스폼·카메라·스프라이트 추출은 그대로 돈다.
  고정 스텝은 돌지 않고 `Update` 의 dt 는 0 이다.
  **되살릴 값을 먼저 뜨지 못하면 재생하지 않는다**(§11.5). 재생은 캔버스를 통째로 글자로 뜨고
  (`WriteCanvasText`), 정지는 캔버스를 비운 뒤 그 글자를 다시 읽는다. 오브젝트가 새로 만들어지므로 선택·
  오브젝트 번호·되돌리기 스택을 함께 비운다 - 그러지 않으면 Ctrl+Z 가 이제 없는 오브젝트를 가리킨다.

- **D-132. 단축키와 오브젝트 동작을 각각 한 벌로 모았다.** (2026-09-21, 계획서 §3 단계 8·9)
  사용자가 "에디터 관련 유틸 함수들 전부 함수화해서 재사용해, 일관성 있게" 라고 했다. 두 자리가 갈려 있었다.
  **(1) 단축키.** 누르는 자리(`EditorApplication` 안에 흩어진 `ImGui::Shortcut`)와 메뉴에 보이는 글자
  (`"Ctrl+Z"` 를 손으로 적었다)와 할 수 있는지 재는 자리가 셋으로 갈려 있었다. `EditorShortcuts` 가 표 하나로
  들고, 메뉴 항목은 그 표에서 이름·조합키 글자·회색 여부를 받는다. 기본 조합은 기존 엔진 그대로다
  (F5·F6 포함). `Describe` 는 키 이름을 ImGui 에게 묻는다 - 우리가 표를 또 만들면 둘이 갈린다.
  **`ShortcutPanel`** 이 같은 표를 무리별로 늘어놓는다(기존 `CShortcutReferenceTool`). 손으로 적은 목록을
  따로 두면 키를 바꿨을 때 그 창만 옛 글자로 남아 없느니만 못하다.
  **(2) 오브젝트 동작.** 오브젝트 추가·복사·붙여넣기·삭제·부모 해제를 계층 패널이 자기 안에 전부 들고
  있었고, 캔버스 뷰를 만들며 한 벌을 더 쓸 뻔했다. `EditorActions`(기존 `EditorGuiActions` 자리)가 그 한 벌이고
  **회색으로 보이는 규칙까지** 거기 있다. 빈자리 메뉴는 계층과 캔버스 뷰가 같은 것을 쓴다.
  곁들여 `Widget::MouseWasDragged`(뗄 때 고르는 자리가 묻는다)와 `Widget::ToolBarSeparator` 를 공용 위젯으로
  올렸다 - 둘 다 두 군데 이상에서 같은 값으로 쓰던 것이다.

- **D-133. 엔진이 하는 말을 고리 버퍼에 남기고 로그 창으로 보인다.** (2026-09-21, 계획서 §3 단계 10)
  지금까지 알림과 경고는 `std::printf` 로 콘솔에 갔다. **창으로 띄운 에디터에는 그 콘솔이 없다** - 에셋을
  못 읽었다거나 감시가 서지 않았다는 말이 그대로 사라졌고, 사용자는 왜 안 되는지를 화면 어디에서도 볼 수 없었다.
  기존 엔진에는 `CLogTool` 과 `CLogger` 가 있었으므로 이식이 덜 된 자리다.
  `JBro/Core/Log.h` 는 **고정 512줄 고리 버퍼 하나**다(오래된 것부터 밀린다). 등급·갈래·일련번호·판번호를 들고,
  콘솔로도 내보낼지는 켜고 끌 수 있다(테스트가 조용히 돌리는 자리다). 잘린 줄은 `...` 로 끝난다 - 조용히
  자르면 뒷말이 없어진 줄을 원문으로 읽게 된다. **메인 스레드 전용**이고 잠금을 두지 않는다.
  `LogPanel` 은 등급 토글·검색·지우기·자동 스크롤을 가지며, 판번호가 그대로면 스크롤을 건드리지 않는다 -
  매 프레임 바닥으로 끌면 위로 올려 읽을 수 없다. 엔진의 `note:`/`warning:` 열네 자리를 이 길로 옮겼다.

- **D-134. 도크는 두 겹이고, 메뉴도 그 결을 따라 나뉜다.** (2026-09-21, 계획서 §3 단계 6·7)
  사용자가 "기존 엔진의 루트독-메인독 구조를 안 띠고, 메뉴도 제대로 이식하지 않았다" 고 짚었다.
  우리는 도크 공간 하나에 모든 패널을 붙이고 메뉴 막대 하나에 전부 늘어놓았다.
  이제 **도크 뿌리**(`CRootDockWindow` 자리)가 창 전체를 덮고 그 안에 **메인 도크** 하나만 붙는다.
  도구 창은 메인 도크의 도크 공간에 붙는다. 뿌리 노드에는 이름표(`ImGuiWindowClass`)를 달아
  도구 창이 거기 붙지 못하게 한다 - 붙으면 메뉴 막대와 나란히 서고 다시 넣을 방법이 화면에 없다.
  **안쪽 도크에는 이름표를 달지 않았다.** 달았더니 배치를 잡는 첫 프레임에 패널들이 전부 떠 있는
  창이 됐다 - 패널의 이름표는 그 패널이 처음 그려질 때에야 정해지는데, 노드는 그 전에 이름표가
  다른 창을 뱉어 낸다. 바깥만 막아도 목적은 같다.
  **배치는 도크 공간을 내기 전에 잡는다.** 내고 나서 잡으면 그 프레임의 노드가 이미 빈 채로 굳어,
  패널이 떠 있는 창으로 서고 다음 프레임부터 그 자리를 자기 자리로 기억한다. 전에는 도크가 한 겹이라
  드러나지 않던 순서 문제다.
  메뉴는 기존 엔진과 같은 결로 나뉜다: **프로젝트에 대한 것**(프로젝트 열기·캔버스 저장·종료,
  오른쪽 끝의 `저장되지 않음`)은 뿌리, **지금 연 캔버스에 대한 것**(시뮬레이션·편집·창)은 메인 도크다.
  `창 > 에디터` 는 기존처럼 한 겹 더 들어간다.
  `프로젝트 열기` 는 저장과 같은 길이다 - **막히는 대화상자라 프레임 밖에서** 하고(D-93), 열기 전에
  고른 것·오브젝트 번호·되돌리기·시뮬레이션을 먼저 놓는다.
  `[열림]` 새 프로젝트·빌드·설정·디버그 메뉴와 임포터 창은 그 기능 자체가 없어 넣지 않았다.
  `[열림]` 메인 도크의 수명은 기존과 다르다 - 기존은 프로젝트를 열어야 생겼고 우리는 늘 있다(계획서 §3-6).

- **D-135. 레이어를 계층 창에 들였다.** (2026-09-21, 계획서 §3 단계 10-1)
  기존 엔진과 나란히 놓다가 찾았다(§11.4). **엔진에는 레이어가 있고**(`Canvas::CreateLayer`·
  `MoveLayer`·`SetObjectLayer`, `Layer::IsVisible`) **`.jcanvas` 도 레이어를 적는데, 에디터에는
  레이어를 다루는 길이 하나도 없었다** - 만들 수도, 이름을 바꿀 수도, 숨길 수도, 오브젝트를
  옮길 수도 없었다. 기존 엔진 `CLayerTool` 이 계층 창에 두었으므로 같은 자리에 둔다.
  계층 창은 이제 **레이어를 머리로 두고 그 아래에 뿌리 오브젝트**를 묶는다. **위가 앞**이다 -
  캔버스가 든 차례는 0 이 맨 뒤이므로 역순으로 그린다(포토샵과 같은 쪽이다). 줄 오른쪽 끝에
  눈 표시가 있고, 레이어 줄을 끌면 합성 차례가, 오브젝트를 레이어 줄에 떨어뜨리면 그 레이어로 간다.
  **오브젝트를 레이어에 놓는 것은 두 가지 일을 한 손짓으로 한다** - 뿌리로 올리고 레이어를 바꾼다.
  자식인 채로 레이어만 바꾸면 부모와 다른 칸에 놓여 화면에서 사라진 것처럼 되므로,
  `CompoundCommand` 로 묶어 되돌리기 한 번이 둘 다 되돌린다. 레이어는 **부분 트리 전체**가
  함께 간다(기존 엔진의 "자식은 부모 레이어" 불변식).
  커맨드는 여섯이다: 만들기·지우기·자리·이름·보임·오브젝트 옮기기. **레이어 아이디는 되살아나지
  않는다** - `CreateLayer` 가 늘 새 번호를 주므로, 지운 레이어를 되돌리면 같은 이름·자리·
  오브젝트를 가진 새 번호의 레이어가 선다. 화면에서 보이는 것은 같고, 번호를 들고 있던
  오브젝트는 그 커맨드가 다시 잇는다. 마지막 한 장은 지우지 못한다.
  곁들여 찾은 것: `Widget::TreeBegin` 이 연 마디는 **열렸으면 늘 닫아야** 한다 - 레이어가
  그 사이에 지워져도 ImGui 의 짝은 맞춰야 하고, 안 맞으면 그 뒤가 한 칸씩 들여써진다.

- **D-136. 캔버스 뷰에 상자 선택을 넣고, 3D 에서는 궤도 카메라로 세웠다.** (2026-09-21, 계획서 §4)
  기존 엔진 `CCanvasViewTool` 에 있는데 우리에게 없던 둘이다.
  **상자 선택**: 빈 곳에서 끌면 상자가 따라오고, 놓으면 그 상자에 **닿은** 것을 모두 고른다
  (완전히 들어온 것만 고르는 쪽보다 2D 편집에서 손에 붙고, 기존도 겹침 기준이다).
  **끌기 임계값을 넘어야 시작한다** - 넘기 전에 시작하면 그냥 클릭한 것도 빈 상자가 되어,
  무언가를 고르려던 손짓이 선택을 푸는 손짓이 된다. 누르기 시작한 자리에 무언가 있었으면
  그것을 끌려던 것이므로 상자를 만들지 않는다.
  **3D 의 캔버스 뷰**: `Framework3D::RenderEditorView` 가 섰다. 평면을 밀고 당기는 것으로는
  3D 의 뒤를 볼 수 없으므로 **바라보는 점 둘레를 도는** 궤도 카메라다 - 오른쪽 끌기가 각을,
  휠이 거리를 바꾸고, 투영은 원근이다(깊이가 보여야 한다). 세로 각은 수직을 넘지 않는다.
  `[열림]` **3D 의 기즈모·격자·선택 윤곽**은 넣지 않았다. 화면 좌표와 월드를 잇는 것이 2D 처럼
  나눗셈 하나가 아니라 이번 프레임의 뷰-투영이 필요한데, 렌더러가 **편집 카메라를 내주는 길이
  없다**. 여기서 같은 행렬을 한 번 더 세우면 엔진이 세우는 것과 둘로 갈려, 한쪽만 고쳐졌을 때
  손잡이가 그림과 다른 자리에 선다 - 그래서 짐작으로 세우지 않고 열어 둔다.

- **D-137. 프로젝트 설정 창을 세우면서 `.jproject` 에 쓰는 길을 만들었다. 쓰기는 원문을 타고 간다.**
  (2026-09-21, 계획서 §3 단계 11-1)
  기존 엔진 `CProjectSettingsWindow` 자리인데 우리에겐 **읽기만 있고 쓰기가 아예 없었다**.
  값을 보여 주기만 하는 창은 없느니만 못하므로 `WriteProjectFileText`·`SaveProjectFile` 을 먼저 두었다.
  **통째로 다시 쓰지 않는다.** 파서는 모르는 키와 그 블록을 조용히 건너뛰도록 되어 있어,
  읽고 다시 쓰는 것만으로 **남의 설정이 사라진다**. 에셋 메타에서 이미 한 번 겪은 자리다(D-123·D-124).
  그래서 원문의 줄을 타고 가며 **아는 키의 값만** 바꾼다 - 주석도, 모르는 키도, 시퀀스도 제자리다.
  아는 키가 원문에 없으면 뒤에 더하고, `Build:` 아래의 키는 그 블록 끝에 넣는다. 시퀀스 키
  (`AssetIgnorePatterns`·`BuildCanvases`)는 손대지 않는다 - 값이 여러 줄이라 한 줄 바꿔치기로 다룰 수 없다.
  **쓴 것을 도로 읽어 본 뒤에 파일로 보낸다.** 읽히지 않는 글자를 남기면 그 프로젝트는 다음에
  열리지 않는다. 파일에 가는 것은 `<파일>.tmp` 에 쓰고 옮기는 바꿔치기다(D-124).
  창은 **저장을 누르기 전까지 파일에 손대지 않는다**. 되돌리기 스택에는 올리지 않는다 - 에디터의
  Ctrl+Z 는 씬 편집을 되돌리는 것이고, 프로젝트 설정은 파일에 적히는 순간 그 파일이 정본이다.
  엔진 판과 차원은 보여만 준다(런처가 고르는 값이고, 차원은 열린 프레임워크와 어긋나게 할 수 없다).
  `[열림]` 저장한 값 중 **지금 적용되는 것은 에셋의 기본 샘플러뿐이다.** 해상도·에셋 폴더·스크립트
  경로는 프로젝트를 열 때 한 번 읽는 값이라 다시 열어야 반영된다. 몰래 다시 적용하면 열려 있는
  캔버스와 파일이 반쯤 다른 프로젝트가 된다.

- **D-138. 프레임을 구간으로 나눠 재고 그것을 창으로 보인다.** (2026-09-21, 계획서 §3 단계 11-3)
  기존 엔진에는 `CCpuProfilerWindow` 와 `Engine.CpuProfiler` 가 있었고 우리에겐 **계측 자체가 없었다**.
  통계 창은 프레임 시간 하나만 말하는데, 느려졌을 때 **어디가** 느린지는 그 숫자로 알 수 없다.
  `JBro/Core/Profiler.h` 는 고정 칸(구간 128, 겹 16)이다. **매 프레임 도는 경로라 힙 할당도
  문자열 비교도 하지 않는다**(§7) - 이름은 리터럴만 받아 주소로 견주고, 같은 이름·같은 겹은
  한 줄로 합쳐 횟수를 센다. 겹이나 칸이 넘치면 그 구간은 세지 않는다(재려다 프레임을 늘리지 않는다).
  **짝은 넘쳐도 맞춘다** - 어긋나면 그 뒤의 모든 구간이 엉뚱한 겹에 들어간다.
  쌓는 자리와 읽는 자리를 나눈다. 창이 반쯤 찬 목록을 그리지 않는다.
  엔진의 프레임을 `Platform`·`Network`·`Update`(안에 `FixedSteps`·`Systems`)·`Submit`·`Render` 로 나눴다.
  `ProfilerPanel` 은 **창이 열려 있을 때만 켠다** - 재는 것 자체가 프레임에 얹히는 일이다.
  화면을 보다 고친 것: 숫자를 누를 때 **첫 값은 누르지 않는다.** 0 에서 눌러 가면 처음 열 프레임 동안
  프레임 시간이 실제보다 작게 나오고, 구간의 비중이 100 을 훌쩍 넘어 보인다(실제로 `Frame 192.9%` 가 나왔다).
  `[열림]` GPU 프로파일러는 RHI 에 타임스탬프 질의가 없어 세우지 않았다.

- **D-139. 에셋 브라우저가 파일을 다룬다. `.jmeta` 는 늘 함께 움직인다.** (2026-09-21, 계획서 §3 단계 12)
  기존 `CAssetBrowserTool`(2,652줄)에 견줘 우리 것(210줄)은 **보여 주기만** 했다 - 폴더를 만들 수도,
  이름을 바꿀 수도, 옮길 수도, 지울 수도 없었다.
  먼저 플랫폼에 없던 것을 세웠다: `CreateDirectoryAt`·`DeleteFileAt`·`DeleteDirectoryAt`·
  `RevealInFileBrowser`. 폴더 만들기는 **이미 있으면 참**이다 - 부르는 쪽이 "있는가" 를 먼저 묻고
  만들면 그 사이에 생긴 경우를 다루지 못한다. 파일 지우기는 없으면 **거짓**이다 - "지웠다" 와
  "없었다" 를 같게 보면 부르는 쪽이 지워졌다고 믿는다.
  그 위에 `EditorApplication` 의 `CreateAssetFolder`·`RenameAsset`·`MoveAsset`·`DeleteAsset`·
  `RevealAsset`·`RescanAssets` 가 선다. **`.jmeta` 가 늘 함께 간다** - 짝을 잃으면 그 에셋의 아이디가
  사라지고 그것을 가리키던 컴포넌트의 참조가 전부 풀린다(D-111). **덮어쓰지 않는다**: 같은 이름이
  이미 있으면 거절한다. 어느 것이든 성공하면 레지스트리를 다시 훑고 캔버스의 참조를 다시 잇는다.
  화면은 **두 칸**이다(기존과 같다): 왼쪽 폴더 나무, 오른쪽 그 폴더의 내용. 한 나무에 전부 펼치면
  폴더가 깊어질수록 파일이 오른쪽으로 밀려 이름이 보이지 않는다. 길잡이 줄, 검색(찾는 중에는
  폴더를 가리지 않는다), 파일을 끌어 폴더에 놓기(자기 안으로는 못 들어간다), 삭제 확인이 있다.
  꾸러미에는 레코드 포인터가 아니라 **상대경로**를 담는다 - 포인터는 다시 훑으면 다른 것을 가리킨다.
  다중 선택은 D-141 에서, 아이콘 보기는 D-147 에서 섰다.
- **D-140. 렌더러가 이번 프레임에 쓴 편집 카메라를 내준다. 3D 의 기즈모는 그것으로 선다.**
  (2026-09-21, 계획서 §4)
  3D 의 캔버스 뷰(D-136)는 그림만 있고 손잡이가 없었다. 화면 좌표와 월드를 잇는 것이 2D 처럼
  나눗셈 하나가 아니라 이번 프레임의 뷰·투영 행렬이라서다. 에디터가 같은 궤도 행렬을 한 번 더
  세우는 길도 있었지만, **같은 값을 두 곳에서 세우면 한쪽만 고쳐졌을 때 손잡이가 그림과 다른
  자리에 선다** - 그래서 그린 쪽이 쓴 것을 그대로 내주기로 했다.
  `Renderer::GetLastEditorViewCamera` 다. `GetLastViewCamera` 가 게임 카메라를 내주듯 이쪽은
  **자기 타깃을 든 뷰**의 카메라를 내준다(D-130 이 나눈 그 기준이다).
  기록 조건은 게임 쪽과 다르다: 게임 뷰가 닫혀 `FrameTarget::recordViews` 가 꺼진 프레임에도
  편집 화면은 그려지므로(`RecordViews` 가 자기 타깃을 든 뷰는 그 깃발과 무관하게 통과시킨다),
  편집 카메라도 그 깃발을 보지 않는다. 보지 않게 하지 않으면 게임 뷰를 닫는 순간 손잡이가 사라진다.
  `CanvasViewPanel::MakeGizmoCamera` 가 2D 와 3D 를 한 자리에서 가른다: 2D 는 우리가 카메라를
  다 아니 직교 행렬을 세우고, 3D 는 렌더러가 내준 것을 쓴다. NDC 가 앉는 사각형은 패널이 아니라
  **편집 화면 텍스처의 크기**다 - 텍스처는 64 의 배수로 잡고 패널 크기만큼 잘라 붙이므로,
  그 왼쪽 위가 그림의 왼쪽 위와 같다.
  고르기와 선택 표시도 이 카메라를 거친다. 다만 3D 는 **화면에서 가까운 것**을 고르고
  점 하나로 표시한다 - 메시의 실제 크기를 에디터가 알 길이 아직 없어서, 짐작한 상자로 두르면
  맞지 않는 테두리가 된다. 맞지 않는 테두리는 없는 것보다 나쁘다.
  같은 카메라로 **바닥 격자**도 깐다(y=0 평면). 카메라의 높이에 맞춰 띄우면 무엇이 바닥인지
  알 수 없어 오브젝트를 놓을 기준이 사라진다. 간격은 2D 와 같은 눈금(1·2·5·10 …)을 쓰되
  배율은 **바라보는 점에서 한 단위가 몇 픽셀로 보이는지**로 잰다 - 원근에서는 거리가 배율이다.
  선은 토막 내어 잇는다: 양 끝만 투영하면 선이 카메라 평면을 가로지를 때 한쪽 끝이 뒤에 있어
  선 전체가 사라진다. 평면은 지평선까지 이어지지만 바라보는 점 둘레의 스무 칸만 그린다 -
  먼 쪽까지 그으면 한 덩어리로 뭉쳐 잡음이 된다.
  `[열림]` 진짜 선택 윤곽은 메시의 경계 상자를 에디터가 얻는 길이 먼저 있어야 한다.
- **D-141. 에셋 브라우저에서 파일 여러 개를 고른다.** (2026-09-21, 계획서 §3 단계 12)
  기존 `CAssetBrowserTool` 은 여러 파일을 골라 한 번에 옮기고 지웠는데 우리 것은 하나씩이었다.
  파일을 백 개 정리하는 일은 하나씩 하는 일이 아니다.
  고른 것은 **상대경로**로 기억한다 - 레코드 포인터는 다시 훑으면 다른 것을 가리킨다(D-139 와 같은 이유).
  Ctrl 은 하나를 더하고 빼며, Shift 는 닻에서 누른 줄까지다. 범위는 **이번 프레임에 그려진 차례**로
  센다 - 레지스트리의 차례로 세면 걸러 낸 줄이 사이에 끼어 사람이 고른 것과 결과가 갈린다.
  닻이 화면에 없으면(폴더를 옮겼거나 걸러졌다) 누른 것 하나만 고른다.
  **오른쪽 누름은 고른 것을 뒤엎지 않는다.** 여럿을 골라 놓고 그중 하나에 대고 메뉴를 열었을 때
  선택이 하나로 줄면, 여럿에 하려던 일이 하나에만 간다. 고르지 않은 줄에 대고 열면 그것만 고른다.
  끌기는 고른 것을 줄바꿈으로 이어 한 꾸러미에 담는다. 한도(8 KiB)를 넘으면 여럿을 담지 않고
  끄는 것 하나만 담는다 - 잘린 묶음을 놓으면 일부만 움직이고 어디까지 갔는지 화면에 없다.
  삭제는 무엇이 사라지는지 한 줄씩 보여 주고 묻는다. 개수만으로는 잘못 고른 것을 알 수 없다.
  지우는 도중에 레지스트리가 다시 훑이므로 고른 것을 먼저 베껴 두고 그 사본으로 돈다.
  폴더는 하나씩만 고른다 - 폴더와 파일을 섞으면 "이 폴더와 그 안의 것" 이 무엇을 뜻하는지 흐려진다.
  인스펙터는 마지막에 누른 하나를 본다. 여럿의 임포트 옵션을 겹쳐 보이면 어느 값이 어느 파일의
  것인지 알 수 없다.
  `[열림]` 아이콘 보기는 남았다. 텍스처 썸네일을 에디터가 얻는 길이 먼저 있어야 한다.
- **D-142. 인스펙터의 머리가 이름을 고치고, 활성과 사용은 커맨드를 거친다.** (2026-09-21, 계획서 §4)
  기존 인스펙터(3,068줄)와 우리 것(1,183줄)의 차이를 재다 세 가지가 드러났다.
  **오브젝트의 이름을 고칠 길이 에디터에 하나도 없었다.** 만든 오브젝트는 `GameObject` 라는 이름으로
  굳었고 계층 창에도 인스펙터에도 고치는 자리가 없었다. 기존 엔진은 인스펙터 머리에 이름 칸을 둔다
  (계층 창에는 없다 - 그쪽도 인스펙터에서만 고친다). 이름은 태그다(D-51).
  **활성과 사용 토글이 커맨드가 아니었다.** 인스펙터가 `SetActive` · `SetEnabled` 를 그대로 불러
  되돌릴 수 없었다 - 에디터의 편집은 커맨드로만 한다(§11.5).
  활성은 **고른 것이 다 따라간다**. 여럿을 골라 놓고 하나만 꺼지면 나머지는 화면에서 그대로라
  무엇이 바뀌었는지 알 수 없다. 되돌릴 값은 오브젝트마다 따로 뜬다 - 여럿을 골랐을 때 하나는
  켜져 있고 하나는 꺼져 있을 수 있고, 되돌리면 각자 제 값으로 가야 한다.
  이름은 **편집이 끝날 때 한 번** 커맨드가 된다. 커맨드 병합은 마우스를 누른 채일 때만 일어나
  타이핑에는 걸리지 않으므로, 글자마다 커맨드를 만들면 되돌리기가 글자 수만큼 필요해진다.
  그 길로 공용 위젯에 `TextField::CommitOnFinish` 가 섰다: 글자는 치는 대로 들어가되 참을
  돌려주는 시점만 편집이 끝나는 프레임으로 미룬다. 칸은 **치는 중이 아니면 늘 오브젝트의
  이름을 다시 든다** - 고른 것이 바뀔 때만 읽으면 되돌린 뒤에도 옛 글자가 남는다.
  `[열림]` 기존 인스펙터에 있고 우리에게 없는 나머지:
  ~~**캔버스·레이어 인스펙터**(우리 `Layer` 는 이름·순서·보임뿐이라 보여 줄 것이 계층 창과 겹친다.
  기존의 합성 속성 - 공간·배율 방식·시차·자기 텍스처 - 은 엔진에 없다)~~ → 캔버스는 D-186, 레이어는 D-279(공간·맞춤 방식은 D-237,
  블렌드·불투명도는 D-279 에서 엔진에 생겼다. 시차·자기 텍스처는 아직 없다),
  **물리·카메라 디버그 표시**(접촉점·강체 상태·콜라이더 모양을 인스펙터에 그린다),
  **애니메이션 클립 편집기**와 오디오·재질·폰트 임포트 옵션(그 에셋 타입이 없다),
  **인스펙터의 필드 편집을 고른 것 전체에 델타로**(기즈모 쪽은 이미 그렇게 한다 - D-109).
- **D-143. 캔버스 뷰가 콜라이더의 모양을 그린다.** (2026-09-21, 계획서 §4)
  기존 엔진의 캔버스 뷰는 캔버스 안의 콜라이더를 모두 그렸다(서클·폴리곤, 선택한 것은 두껍게).
  우리 것은 그리지 않았다. **물리는 눈에 보이지 않아서**, 충돌 칸이 그림과 어긋나 있어도
  화면에 아무 표시가 없고 부딪혀 보고 나서야 안다.
  `Component::Collider2D` 의 `shape` · `offset` · `size` · `radius` 를 월드 트랜스폼에 얹어 그린다.
  상자는 **돌면 기울어진다** - 외접 사각형으로 그리면 돌려 놓은 오브젝트의 충돌 칸이 실제보다
  커 보인다. 원은 한 축으로만 커져도 원으로 남으므로(물리가 그렇게 다룬다) **더 큰 쪽**으로 잰다.
  트리거는 색을 달리한다 - 막는 것이 아니라 알리는 것이라, 같은 색이면 왜 통과하는지 알 수 없다.
  툴바에 **보임 토글**을 두었다(기존은 늘 그렸다). 늘 그리면 그림을 다듬는 동안 녹색 선이
  방해가 된다. 3D 에는 그 단추를 두지 않는다 - 그릴 콜라이더가 없는데 단추가 있으면
  무엇이 되는 것인지 흐려진다.
  테스트가 켠 프레임과 끈 프레임의 백버퍼를 견줘 500 픽셀이 달라지는 것을 확인한다.
- **D-144. 격자의 눈금에 숫자가 붙는다.** (2026-09-21, 계획서 §4)
  기존 캔버스 뷰는 격자 선마다 좌표를 적었다. 우리 것은 선만 있어 몇 번째 칸인지 세어야 했고,
  배율이 바뀌면 그 셈이 다시 시작됐다. X 는 아래, Y 는 왼쪽 - 기존과 같은 자리다.
  숫자끼리 겹치면 건너뛴다. 겹친 숫자는 둘 다 못 읽는다. 닿을 듯 말 듯 붙은 것도 읽기 어려워
  X 는 24 픽셀, Y 는 글자 높이의 두 배쯤 띄운다.
  `[열림]` 기존의 **픽셀 표시 토글**(유닛 대신 픽셀로 적기)은 넣지 않았다. 픽셀로 적으려면
  한 유닛이 몇 픽셀인지 알아야 하는데, 우리는 그 값이 **스프라이트마다** 있고(에셋의
  `pixelsPerUnit`) 프로젝트 전체를 대표하는 값이 없다. 없는 값을 지어내 적으면 그 숫자를
  믿고 그린 그림이 게임에서 다른 크기로 나온다.
- **D-145. 통계 창이 캔버스의 쓰임새를 보인다. 캔버스가 풀의 쓰임새를 내준다.**
  (2026-09-21, 계획서 §4)
  기존 엔진의 CPU 프로파일러는 프레임 시간 말고도 오브젝트 수·풀 사용량·선택 수·되돌리기
  상태를 냈다. 우리 통계 창에는 프레임 시간과 렌더 통계뿐이었다.
  그 숫자를 내려면 캔버스가 먼저 말해 주어야 해서 `Canvas::ForEachComponentPool` 과
  `GetObjectPoolUsage` 를 더했다. **풀이 언제 늘어났는지는 화면에 나오지 않으면 알 수 없고**,
  늘어나는 그 순간이 프레임을 늘어지게 만드는 자리다.
  만들어지지 않은 풀은 들르지 않는다 - 붙인 적 없는 타입을 0 으로 늘어놓으면 목록이
  타입 목록이 되지 쓰임새가 아니다. 풀의 자리는 오브젝트가 떠나도 **줄지 않는다**(풀의 성질이고,
  그래서 "몇 / 몇" 이 뜻이 있다).
  창에는 오브젝트 수와 풀 크기, 레이어 수, 고른 것의 수, 되돌리기·다시 실행의 수,
  저장되지 않은 변경이 있는지가 줄로 선다.
  `[열림]` 기존의 **스크립트 풀·코루틴** 항목은 그 기능이 아직 없어 두지 않았다.
- **D-146. 에디터 세션이 프로젝트 파일에 남는다. 에디터 언어를 고를 수 있다.**
  (2026-09-21, 계획서 §4)
  기존 엔진은 보던 캔버스·편집 카메라·에디터 언어를 프로젝트에 적었고(`EditorSessionPersistence`),
  다시 열면 그 자리에서 이어서 일할 수 있었다. 우리는 `LastOpenedCanvasPath` 키가 **있기만 하고
  아무도 쓰지 않았다** - 프로젝트를 다시 열면 늘 빈 캔버스였고, 언어를 바꿀 길도 없었다.
  `.jproject` 에 `EditorLocale` · `CanvasViewCameraX` · `CanvasViewCameraY` · `CanvasViewCameraSize`
  가 섰다. 값이 사는 곳을 프로젝트로 잡은 것은 기존과 같은 이유다: 사람마다 다른 값이지만
  프로젝트를 옮겨 다니며 쓰는 것이 한 사람이고, 따로 두면 그 파일의 자리를 또 정해야 한다.
  캔버스 경로는 **에셋 폴더 기준 상대경로에 슬래시**로 적는다 - 절대경로는 프로젝트를 옮기면
  가리키는 곳이 없고, 역슬래시는 다른 플랫폼에서 구분자가 아니라 글자다.
  보던 캔버스가 없거나 깨졌으면 **로그만 남기고 빈 캔버스로 연다** - 지워진 파일 하나 때문에
  프로젝트가 열리지 않으면 고칠 방법도 없다.
  카메라는 패널이 만들어질 때 가져간다. 프로젝트를 여는 시점에는 패널이 아직 없을 수 있다.
  `size` 가 0 이면 적힌 적이 없다는 뜻이다(화면 세로 절반이 담는 월드 길이라 0 일 수 없다).
  언어는 설정 창의 목록에서 고르고 **고르는 즉시 바뀐다** - 글자가 바뀌는 것을 보고 고르는
  일이라 저장한 뒤에야 바뀌면 무엇을 고른 것인지 알 수 없다. 목록은 글자 표 폴더의
  `<로케일>.yaml` 이 그대로 된다. 읽지 못하면 지금 언어를 지킨다 - 표가 반쯤 바뀌면
  화면의 절반이 키로 나온다.
  **창 배치**는 `<프로젝트파일>.layout.ini` 에 ImGui 의 형식 그대로 적는다. `.jproject` 안에
  넣으면(기존이 그랬다) 여러 줄짜리 덩어리가 YAML 한가운데 앉아 손으로 고치기 어려워진다.
  읽은 배치가 **기본 배치를 이긴다**: 첫 프레임의 `DockBuilder`(D-134)는 노드를 지우고 다시
  만들므로, 둘 다 돌면 사람이 옮겨 둔 자리가 매 실행 지워진다. 적힌 것을 읽었으면
  그 프레임의 기본 배치는 건너뛴다. 뮤테이션으로 확인했다 - 읽는 줄을 빼면 테스트가 죽는다.
- **D-147. 에디터가 에셋의 작은 그림을 만들어 든다. 아이콘 보기와 인스펙터 미리보기가 선다.**
  (2026-09-21, 계획서 §3 단계 12, §4)
  전에는 "텍스처 썸네일을 에디터가 얻는 길이 없다" 로 미뤄 두었다(D-139). 다시 재어 보니
  길이 없는 것이 아니라 **에디터가 자기 것을 만들지 않았을 뿐**이었다. 에셋은 CPU 픽셀을
  들고 있고(`TextureData::pixels`), 에디터는 RHI 장치를 들고 있고, UI 는 **RHI 프레임 밖**에서
  만들어진다(`EditorApplication::Tick`) - 텍스처를 올릴 수 있는 자리가 이미 있었다.
  스프라이트를 그리는 쪽이 드는 렌더러 핸들은 ImGui 가 받는 것이 아니라 쓸 수 없다.
  `EditorThumbnails` 다. **줄여서 든다**: 긴 변이 128 을 넘으면 정수 배로 건너뛴다.
  가중 평균이 아니라 건너뛰기인 것은 픽셀 아트의 또렷한 가장자리가 평균에 뭉개지면
  그림을 알아보기 어려워지기 때문이다. 4096 짜리 스무 장을 원본으로 들면 목록을 여는 것만으로
  수백 MB 가 올라간다.
  **한 프레임에 네 개까지만 만든다.** 폴더를 열자마자 백 장을 올리면 그 프레임이 눈에 띄게
  멈춘다. 나머지는 다음 프레임에 채워지고, 기다리는 칸은 테두리만 그린다 - 빈 칸이 접히면
  목록이 프레임마다 움직인다. 실패도 기억한다: 기억하지 않으면 같은 파일을 프레임마다 다시 읽는다.
  에셋은 **잠깐만 든다**. 그림을 만들고 나면 픽셀은 GPU 에 있으므로 계속 잡고 있으면
  `CollectUnused` 가 영영 내리지 못한다. 제자리 재로드로 `pixelGeneration` 이 오르면 다시 만든다.
  그 위에 **아이콘 보기**(기존 `CAssetBrowserTool` 의 두 보기)와 **인스펙터 미리보기**
  (기존 `AssetInspectorPreview` 자리)가 섰다. 스프라이트 아이디를 물으면 짝 텍스처의 그림을 준다 -
  그림을 가진 것은 텍스처 쪽이고 목록에서 사람이 가리키는 것은 대개 스프라이트다.
  고르기·끌기·메뉴는 두 보기가 **같은 함수**를 쓴다. 보기를 바꿨다고 고르는 법이 달라지면
  같은 창이 둘로 나뉜다.
- **D-148. 캔버스 뷰가 집는 칸이 에셋이 정한 크기를 따른다.** (2026-09-21, 계획서 §4)
  `SpriteRenderer2D::sizeMode` 가 `FromSprite` 면 실제 크기는 스프라이트 칸의 픽셀을 그 에셋의
  PPU 로 나눈 값이고(D-117), 그리는 쪽도 그렇게 푼다. 그런데 에디터는 **선언된 `size`** 를 썼다 -
  기본값 1x1 이라, 2 픽셀짜리 그림을 100 배로 키운 오브젝트의 집는 칸이 100 유닛이었다.
  그림 밖 빈 곳을 눌러도 잡히고, 그림 가장자리를 눌러도 놓친다.
  전에는 "에디터가 그 결과를 볼 길이 없다" 로 적어 두었는데, 다시 재어 보니 `AssetSystem::GetSprite`
  하나면 되는 일이었다 - 해석된 핸들은 컴포넌트가 이미 들고 있다(D-115). 피벗도 같은 자리에서
  온다. 칸 번호가 넘치면 마지막 칸을 쓴다 - 그리는 쪽(`SpriteLibrary::Resolve`)과 같은 규칙이다.
  뮤테이션으로 확인했다: 에셋 크기를 쓰지 않게 하면 "그림 밖 두 유닛" 을 누른 테스트가 죽는다.
- **D-149. 선택 테두리가 스프라이트의 실제 모양을 두른다.** (2026-09-21, 계획서 §4)
  기존 엔진의 `CCanvasViewContour`(408줄) 자리다. 사각형으로만 두르면 그림이 칸의 한 귀퉁이에만
  있을 때 빈자리까지 테두리가 둘러쳐져, 무엇을 골랐는지 화면에서 알기 어렵다.
  `EditorSpriteContours` 는 **폴리곤을 잇지 않고 선분을 모은다.** 불투명한 픽셀의 네 변 중
  이웃이 투명한 쪽만 남기면 그것이 곧 경계다. 선분을 하나의 고리로 잇는 일은 구멍이 있거나
  그림이 여러 덩어리로 갈린 경우를 따로 다뤄야 하는데, 화면에 그리는 데에는 이을 필요가 없다.
  좌표는 **칸 안의 비율**이다 - 같은 그림을 쓰는 오브젝트가 저마다 다른 크기로 서기 때문에,
  크기·피벗·회전은 그리는 쪽이 얹는다.
  경계를 재는 해상도는 96 으로 막는다. 1024 짜리 그림의 픽셀 경계를 그대로 그리면 선분이
  수천 개가 되고 화면에서는 굵은 띠로 뭉친다. 알파 8 미만은 없는 것으로 본다 - 0 으로 두면
  눈에 보이지 않는 잔여 알파까지 경계가 되어 윤곽이 그림보다 한 겹 크게 나온다.
  칸이 통째로 투명하면 **칸의 네 변**을 준다. 아무것도 그리지 않으면 선택이 사라진 것처럼 보인다.
  캐시의 열쇠는 아이디가 아니라 **로드된 핸들**이다 - 부르는 쪽의 스프라이트가 이미 그 텍스처를
  참조 수로 잡고 있어, 아이디로 받으면 여기서 다시 로드해 참조 수를 올렸다 내려야 한다.

- **D-150. 캔버스 뷰의 겹쳐 그리기는 패널이 아니라 그린 화면의 크기로 센다.**
  (2026-09-21, 계획서 §4)
  **2D 캔버스 뷰의 겹쳐 그리기가 전부 조금씩 어긋나 있었다.** 격자도, 선택 테두리도, 기즈모도,
  집는 칸도.
  편집 화면 텍스처는 패널보다 크게 잡힌다(64 의 배수로 올림, `RequestCanvasView`). 엔진은
  **그 텍스처 전체**를 화면으로 보고 그리므로 월드 원점은 텍스처 한가운데다. 패널은 그 텍스처의
  왼쪽 위만 잘라 붙이므로, 겹쳐 그리는 쪽이 패널 크기로 좌표를 세면 원점을 패널 한가운데로
  잡는다. 그 차이(실측 13 픽셀, 2 유닛짜리 그림의 18%)만큼 전부 어긋난다.
  **그리는 쪽과 재는 쪽이 같은 셈을 쓰기 때문에 코드로는 드러나지 않았다** - 집어 보면 집히고,
  끌어 보면 끌린다. 화면을 읽어 그림과 테두리의 사각형을 견주고 나서야 보였다.
  3D 는 D-140 에서 이미 텍스처 크기를 쓰고 있었다. 2D 만 남아 있었다.
  `ViewRect` 에 `drawWidth` · `drawHeight` 가 생겼고, `WorldToScreen` · `ScreenToWorld` ·
  팬 · 격자 간격 · 2D 기즈모 카메라가 그것을 쓴다.
  회귀는 **화면 픽셀**로 잡는다(`TestPickingFollowsTheSpriteAssetSize`): 그림의 순색 픽셀과
  테두리 색 픽셀의 사각형이 5 픽셀 안에서 겹쳐야 한다. 패널 크기로 되돌리면 이 검사가 죽는다.
- **D-151. 메뉴에 프로젝트 저장·설정·디버그가 선다.** (2026-09-22, 계획서 §3 단계 7)
  기존 엔진의 메뉴(`RootDockWindow`·`MainDockWindow`)를 다시 대 보니 우리에게 기능은 있는데
  메뉴에 없는 것이 셋이었다. **파일 → 프로젝트 저장**: 캔버스를 저장하고, 그것이 되면 세션
  (D-146)도 프로젝트 파일에 적는다. 캔버스를 저장하지 못했으면 세션도 적지 않는다 - 저장되지
  않은 캔버스를 "마지막으로 연 것" 으로 적으면 다음에 열 때 그 파일이 없거나 옛 것이다.
  **설정 → 프로젝트 설정**, **디버그 → CPU 프로파일러·통계·로그**: 같은 창이 창 메뉴에도 있지만
  설정을 찾는 사람은 "설정" 을 먼저 연다. 창 목록을 훑게 하면 있는 기능도 없는 것처럼 보인다.
  차례는 기존과 같다(파일 · 시뮬레이션 · 편집 · 설정 · 디버그 · 창). 패널이 없으면 항목을 잠근다.
  `[열림]` 새 프로젝트(런처가 맡는다, D-97), 빌드·빌드 설정, GPU 프로파일링, 임포터 메뉴는 그
  기능이 없어 두지 않았다.
- **D-152. 패널의 글자·단추·메뉴·팝업·콤보는 공용 위젯을 거친다. 소스 검사가 그것을 지킨다.**
  (2026-09-22, ProjectRule §11.1)
  세어 보니 패널들이 `ImGui::` 원시 위젯을 **백 번 넘게** 곧장 부르고 있었다. 같은 "흐린 안내 글자" 가
  `TextDisabled("%s", …)` 와 `TextDisabled(…)`(글자를 서식으로 읽어 `%` 가 든 파일 이름에서 깨진다)로
  갈렸고, 메뉴의 잠금·팝업의 크기 처리도 패널마다 달랐다. 기존 엔진은 `ImText`·`ImTextButton`·팝업
  계층(`Application/Editor/ImItem/`)을 거쳤다.
  `Widget/Basic.h` 가 섰다: `Text`·`TextF`·`HintText`·`SeverityTextF`, `Button`·`HitArea`,
  `MenuItem`·`MenuToggle`, `Begin/EndContextMenu`·`Open/Begin/Close/EndModal`, `CollapsingSection`·
  `FoldNode`·`TreePop`, `Image`. 로그 창의 체크박스는 이름표를 위젯에 넘기지 않게 바꿨고(번역이 바뀌면
  Id 가 바뀌어 상태가 풀린다), 설정 창의 언어 목록은 `FilterCombo` 로 갔다(D-118).
  **새 패널이 다시 원시 호출을 들이지 않게** `TestPanelsGoThroughTheWidgetLayer` 가 패널 소스를 읽어
  금지 목록의 호출을 찾는다. 하나를 도로 넣으면 그 파일과 호출 이름을 말하며 죽는 것을 확인했다.
  배치(`SameLine`·`Separator`)와 그리기 목록은 위젯이 아니라 목록에 없다.
- **D-153. 재생 중에는 캔버스를 파일로 쓰지 않는다.** (2026-09-22, 기존 `EditorSimulationGuard`)
  기존 에디터의 파일을 하나씩 대 보다 찾았다. 단축키는 재생 중 저장을 막았지만(`EditorShortcuts`)
  **쓰는 길 자체는 열려 있어**, 메뉴의 프로젝트 저장(D-151) 같은 다른 길로 게임이 움직여 놓은 상태가
  파일이 될 수 있었다 - 정지로 되돌린 뒤에도 파일에 남는다. `SaveCanvas` 한 곳에서 막고, 프로젝트
  저장 메뉴도 재생 중에는 잠근다.
- **D-154. 에셋을 끌어 인스펙터의 에셋 칸에 놓으면 고른다.** (2026-09-22, 기존 `EditorDragDrop`·`ImAssetField::AllowDrop`)
  기존 에디터는 에셋 브라우저에서 끈 것을 에셋 칸이 받았다. 우리는 폴더로 옮기는 것만 됐다.
  꾸러미는 하나(`Widget/AssetDrag.h`)이고 **두 받는 쪽이 필요한 것을 함께 싣는다**: 폴더는 상대경로
  묶음을, 칸은 아이디를 본다. 아이디는 둘이다 - 그림 파일은 Texture·Sprite 두 레코드로 서고 목록의
  줄은 Texture 를 가리키는데 스프라이트 칸이 받는 것은 Sprite 라, 짝을 싣지 않으면 드롭이 조용히
  무시된다. 칸은 **자기 목록에 있는 것만** 받는다 - 목록이 곧 받을 수 있는 타입이다.
  만들다 드러난 것: 에셋 브라우저가 **누르는 순간** 에셋을 골라, 끌기를 시작하자마자 인스펙터가 그
  에셋의 화면으로 바뀌어 놓을 칸이 사라졌다. 이제 **끌지 않고 뗄 때** 고른다.
  테스트가 브라우저의 줄을 인스펙터의 `spriteId` 칸으로 실제로 끌어 놓고, 커맨드 하나로 들어가
  되돌려지는 것까지 본다.
- **D-155. 스프라이트 뷰어가 메인 도크와 나란히 뿌리에 붙는다.** (2026-09-22, 기존 `CSpriteViewerDockWindow`·`SpriteViewerWindow`)
  사용자가 짚은 "루트독-메인독, 그 외 임포터들 독" 구조의 빠진 쪽이다. 기존 엔진은 도구 창(패널)을 메인
  도크 안에, **파일을 여는 창**을 뿌리에 붙여 메인 도크와 탭으로 세웠다. 전에는 "임포터 창 자체가 없다"
  로 미뤘는데, 오디오 임포터만 막혔지 스프라이트 쪽은 막힌 것이 아니었다.
  `SpriteViewerWindow` 는 파일마다 탭 하나이고, 왼쪽에 시트와 칸 테두리(누르면 그 칸을 고른다), 오른쪽에
  칸 미리보기·재생(초당 프레임)·**인스펙터와 같은 함수로 그린 임포트 옵션**(`InspectorPanel::DrawAssetOptions`)이
  선다. 기존도 `SpriteImportOptionsEditor` 하나를 두 창이 나눠 썼다 - 각자 그리면 한쪽의 편집이 다른 쪽에서
  사라진다. 그래서 앞에 있는 탭의 그림이 곧 고른 에셋이고, 다른 것을 골라 두었으면 옵션 대신 "선택" 단추가
  선다. 탭은 스프라이트를 잡고 있다가 닫힐 때 놓는다. 여는 길은 에셋 브라우저의 두 번 누르기·우클릭
  "스프라이트 뷰어에서 열기"·창 → 임포터 → 스프라이트 뷰어다.
  **만들다 드러난 결함**: 뿌리에 창이 둘이 되어 탭 줄이 서자, 뷰어 탭이 앞에 오는 프레임에 메인 도크가
  그려지지 않았고, 그 프레임에 안쪽 도크 공간을 내지 않아 **붙어 있던 패널이 전부 떠 있는 창(닫기 X 달린)
  으로 흩어졌다.** 가려진 프레임에도 `KeepAliveOnly` 로 도크 공간을 살려 둔다. 테스트가 뷰어가 앞에 있는
  동안 패널마다 붙어 있는지 보고, 살려 두는 줄을 빼면 죽는 것을 확인했다. 뿌리 탭에 원래 식별자
  `MainDock` 이 그대로 보이던 것도 `메인###MainDock` 으로 고쳤다.
  시트의 격자와 칸 누르기는 칸이 여럿인 시트에서 사람이 보고 확인할 몫이 남았다 - 테스트 그림은 칸 하나다.
- **D-156. 밖의 그림을 에셋 폴더로 가져온다.** (2026-09-22, 기존 `SpriteImporterWindow`·`ImporterWindowBase`)
  기존 임포터는 밖의 파일을 골라 에셋 폴더 아래로 복사하고 `.jmeta` 를 떨어뜨렸다. 우리는 탐색기에서
  손으로 넣는 길뿐이었다. `ImportAssetFile` 이 **복사**하고 다시 훑어 등록한다 - 메타는 스캔이 만든다
  (에디터는 메타를 만드는 쪽으로 훑는다). 같은 이름이 있으면 **덮어쓰지 않는다**: 그 파일은 아이디를 들고
  있고 그 아이디를 가리키는 컴포넌트가 있어, 내용을 바꿔치면 모르는 사이에 다른 그림을 그린다. 엔진이
  모르는 확장자도 거절한다 - 복사는 되는데 목록에 나오지 않으면 가져온 것이 사라진 것처럼 보인다.
  기존 임포터는 가져오기 전에 옵션 창을 보였다. 우리는 **가져온 뒤 곧장 스프라이트 뷰어를 연다**(D-155) -
  같은 옵션을 같은 자리에서 고치고, 창을 하나 덜 만든다. 여는 길은 에셋 브라우저 빈자리의 "가져오기..."
  (지금 연 폴더로)와 창 → 임포터 → 스프라이트 가져오기(뿌리로)다.
- **D-157. 캔버스 뷰에서 누르면 맨 위 부모를 고르고, 두 번 누르면 그 안으로 들어간다.**
  (2026-09-22, 기존 `CCanvasViewEditContext`)
  기존 캔버스 뷰는 누른 자리의 **맨 위 조상**을 골랐고, 오브젝트를 두 번 누르면 그 안으로 들어가 직계 자식을
  고르는 단위로 삼았으며, 빈 곳을 두 번 누르면 한 층 나왔다. 우리는 가장 작은 것을 바로 골라, 몸통·팔·무기로
  된 오브젝트의 팔을 누르면 팔만 골라졌다 - 통째로 옮기려는 손짓이 조각 하나를 떼어 낸다.
  `CanvasViewPanel::MapToLevel` 이 걸린 오브젝트를 **지금 층**으로 올린다: 뿌리에서는 맨 위 조상, 들어가 있으면
  그 오브젝트의 직계 자식(또는 그 자신), 그 밖이면 없음. 클릭·상자 선택·3D 고르기가 모두 이것을 거친다 - 상자에
  한 부모의 조각 여럿이 걸려도 부모는 한 번만 든다. 들어가 있는 오브젝트는 **번호로** 든다(지워져도 안전하다).
  들어가 있으면 화면 위에 "○○ 안에서 고르는 중 - 빈 곳을 두 번 누르면 나옵니다" 가 선다 - 모르면 왜 부모가 안
  잡히는지 알 수 없다. 계층 창의 고르기는 그대로다(거기서는 줄이 곧 오브젝트다).
  테스트를 만들다 한 가지를 알았다: 몸을 고르면 기즈모 손잡이가 몸의 오른쪽·위로 서서, 그 자리의 오브젝트를
  누르면 손잡이가 누름을 가져간다. 테스트의 팔은 왼쪽 아래에 둔다.
- **D-158. 실제 에디터를 띄워 보고 고친 것들.** (2026-09-22)
  테스트 창이 아니라 **실제 에디터 실행 파일**(`JBroEditorHost`)을 띄워 조작해 보니 넷이 드러났다.
  1. **에디터 실행 파일이 빌드되지 않고 있었다**(5168bb2 부터). 공개 헤더 `EditorApplication.h` 가 단축키 헤더를
     통해 `imgui.h` 를 끌어오는데, 에디터 호스트는 ImGui 경로를 모른다. 테스트 프로젝트는 그 경로를 가져
     통과했고, 그래서 디스크의 에디터는 9월 20일 것에 머물렀다 - **사용자가 켠 에디터에는 이번 작업이 하나도
     없었다.** 열거형만 앞선언해 끊었다. 앞으로 검증은 테스트 프로젝트가 아니라 **솔루션 전체**를 빌드한다.
  2. **새 오브젝트에 트랜스폼이 없었다.** 메뉴로 만든 오브젝트가 캔버스 뷰에 보이지도 않고 옮길 수도 없었다.
     기존 엔진은 트랜스폼이 오브젝트의 멤버였다. `CreateObjectCommand` 가 붙일 컴포넌트의 등록 이름을 받고,
     에디터는 프레임워크의 트랜스폼을 준다(되돌렸다 다시 해도 붙는다).
  3. **마우스를 붙잡지 않았다.** 누를 때 `SetCapture` 를 하지 않아, 끌다가 창 밖에서 떼면 뗌이 다른 창으로
     가서 끌기가 끝나지 않았다(ImGui 공식 Win32 백엔드가 붙잡는 이유다). 누를 때 붙잡고 마지막 버튼을 뗄 때
     놓으며, 붙잡음을 빼앗기면(`WM_CAPTURECHANGED`) 눌린 버튼을 모두 뗀 것으로 알린다.
  4. **에셋 브라우저가 누르지 않은 줄을 골랐다**(D-154 가 들인 결함). 뗄 때 고르기로 바꾸면서 뗀 자리만 보아,
     오른쪽 칸에서 폴더를 눌러 열면 같은 자리에 나타난 파일이 골라졌다. 누른 줄을 기억해 같은 줄에서 뗐을
     때만 고른다. 회귀 테스트의 첫 판은 누름과 뗌 사이에 한 프레임만 두어 **결함을 되돌려도 통과했다** -
     사람처럼 몇 프레임 누르고 떼게 고친 뒤에야 뮤테이션이 죽는다.
  실제 에디터에서 확인한 것: 계층 창의 끌어서 부모 삼기·빈자리에 놓아 부모 해제·위로 끌어 순서 바꾸기가
  되풀이해도 되고, 게임 뷰에는 기즈모도 편집도 없으며, 뿌리 도크 노드의 X 는 없다. 탭에 마우스를 올리면 뜨는
  닫기 X 는 기존 엔진과 같다(`ImWindow` 도 도구 창에는 두고 메인 도크에서만 껐다).

- **D-159. 실제 에디터에서 스프라이트 뷰어를 끝까지 써 보고 고친 것들.** (2026-09-22) Updates D-147·D-155.
  walk.png(128×32, 원 넷)에 CellCount·열 4 를 주고 격자·칸 누르기·재생을 실제 에디터에서 확인했다. 둘이 드러났다.
  1. **인스펙터 미리보기가 그림을 정사각형으로 늘였다**(D-147 의 결함). 에셋 브라우저의 아이콘 칸도 같았다.
     `Widget::FitInside(너비, 높이, 칸)` 을 공용 위젯에 두고 미리보기·아이콘·뷰어 미리보기가 모두 쓴다
     (뷰어는 따로 셈을 들고 있었다). 원본 크기를 아직 모르면 칸 그대로다.
  2. **뷰어가 이미 떠 있으면 그림을 두 번 눌러도 아무 일도 없는 것처럼 보였다.** 뷰어가 메인 탭 뒤에 가려지면
     `Begin` 이 거짓이라 새 탭을 고르지도 못하고, 창도 앞으로 나오지 않았다. 열 것이 있는 프레임에
     `SetNextWindowFocus` 로 창을 앞으로 꺼낸다. 처음 여는 뷰어는 새로 붙는 창이라 우연히 앞에 섰기에 첫 확인에서
     놓쳤다.
  회귀 테스트: 폴더 안 그림 줄을 사람처럼(누름마다 몇 프레임, 두 번째는 `WM_LBUTTONDBLCLK`) 두 번 누르면 탭이
  생기고, 메인 탭을 앞으로 낸 뒤 다시 열면 뷰어가 보인다. 두 수정을 각각 되돌리면 각 테스트가 죽는다.
  테스트 하네스의 함정 둘을 기록한다. `ImGui::GetHoveredID()` 는 이 프레임에 호버가 없으면 **앞 프레임의 것**을
  주어, 줄 찾기의 첫 자리가 창 맨 위로 잘못 잡혔다 - 줄 찾기는 `HoveredId` 를 본다. 뮤테이션을 되돌릴 때
  `Copy-Item` 은 원본의 수정 시각을 지켜 MSBuild 가 다시 컴파일하지 않았다 - 되돌린 뒤 시각을 새로 찍는다.
  크게 키운 작은 그림이 흐린 것(ImGui 선형 샘플러)은 기존 엔진도 같아 이번에 바꾸지 않았다. 픽셀 아트용 점 샘플링은
  남은 일이다.

- **D-160. 파일 → 새 프로젝트, 그리고 켜자마자 꺼지던 에디터.** (2026-09-22) Updates D-97·D-151.
  1. **새 프로젝트를 만들 길이 어디에도 없었다.** 기존 루트 도크의 파일 메뉴 첫 항목이 `새 프로젝트` 였는데 우리는
     "런처가 맡는다(D-97)" 며 넣지 않았고, 런처의 L3(새 프로젝트)도 미착수였다. 기존과 같이 폴더를 고르고
     (`FileDialogDesc::pickFolder`, 기존 `ShowOpenFolderDialog`) 팝업(`NewProjectPopup`)이 이름을 받는다. 우리 파일은
     2D/3D 를 적어야 열리므로(D-99) 프레임워크도 거기서 고른다. `CreateProjectFile`(JBroHost)이 `<폴더>/<이름>/` 에
     `<이름>.jproject` 와 에셋 폴더를 세우고 다시 읽어 열리는 것까지 확인한다. **있는 폴더 위에는 세우지 않고**
     파일 이름이 될 수 없는 이름은 거절한다. 실패 까닭은 코드(`ProjectCreateFailure`)로 와서 팝업이 번역된 문장을
     보이고, 엔진의 영어 문장은 로그에 남는다. 만든 뒤에는 열기와 같은 길(`SwitchToProject`)로 넘어간다 - 팝업은
     프레임 안이라 프레임이 끝난 뒤에 넘어간다. 엔진 버전은 `JBro.Common.props` 한 곳에서 `JBRO_VERSION_*` 로 넘겨
     `JBro/Core/Version.h` 가 글자로 바꾼다(D-101 을 지킨다).
  2. **팝업의 폭.** 기존 `InitSize(400, 0)` 처럼 폭만 정하고 높이는 내용에 맞추는 모양을 받는다(한 축이 0 이면
     ImGui 가 그 축을 맞춘다). 처음 그렇게 하자 첫 프레임에 높이를 몰라 팝업이 화면 맨 위에 붙었다 - 크기가
     서는 몇 프레임 동안 가운데에 붙든다. 긴 경로는 `Widget::WrappedText` 로 줄을 바꾼다.
  3. **에디터가 켜지자마자 꺼지는 일이 서른 번에 세 번꼴로 있었다.** 호스트는 첫 프레임의 시간을
     `now - previous` 로 재는데 시계가 넘어가지 않으면 0 이고, `EditorUI::BeginFrame` 은 ImGui 단언을 막으려 0 을
     거절한다. 그것이 `Tick` 거짓 → 루프 끝으로 이어졌다. 시간이 흐르지 않은 프레임은 실패가 아니므로 에디터가
     아주 작은 시간을 준다(음수와 NaN 은 여전히 잘못이다). **호스트는 끝날 때 마지막 프레임 상태를, 엔진은 창이 닫혀
     멈추는지 끝내기 요청으로 멈추는지를 남긴다** - 이 결함은 "0 프레임" 이라는 한 줄밖에 없어 찾는 데 오래 걸렸다.
  4. 빈 원문에 프로젝트 파일을 쓰면 첫 줄이 빈 줄이었다(빈 원문을 빈 줄 하나로 셌다).
  실제 에디터: 파일 메뉴가 `새 프로젝트 · 구분선 · 프로젝트 열기 · 캔버스 저장 · 프로젝트 저장 · 종료` 로 서고,
  진짜 폴더 대화상자("프로젝트를 만들 폴더 선택")를 거쳐 팝업이 가운데에 뜨며, 이름을 치고 Enter 로 만들면 그 프로젝트가
  열린다. 같은 이름은 "이 폴더에 같은 이름이 이미 있습니다" 로 거절된다. 서른 번 띄워 한 번도 꺼지지 않았다.
  회귀 테스트와 뮤테이션: 있는 폴더 거절·만든 뒤 넘어가기·팝업 가운데·빈 첫 줄·0 초 프레임 - 각각 되돌리면 죽는다.

- **D-161. 도구 창 이름을 기존 엔진의 이름에 맞춘다.** (2026-09-22) Updates D-91.
  기존 `window.*` 키와 우리 `panel.*` 을 하나씩 맞대니 셋이 달랐다. 둘은 결정에 걸린 것이 없어 기존 이름으로 바꿨다:
  `에셋` → **에셋 브라우저**(Asset Browser), `단축키` → **단축키 안내**(Shortcut Reference). 창의 정체는 `###` 뒤의 영어
  이름이라 도킹 자리와 테스트는 그대로다. 캔버스 뷰·게임 뷰·인스펙터·로그는 기존과 같다.
  **계층 창은 `레이어`(Layers)다.** 기존 `CLayerTool` 의 이름이고, 이 창은 레이어를 머리로 두고 오브젝트를 묶어
  보이므로 내용과도 맞다. D-91 이 번역체를 고치며 `계층 구조` 로 정했던 것을 사용자 확인(2026-09-22)을 받아 바꿨다. 메뉴의 나머지(파일·시뮬레이션·편집·창→에디터/임포터)는 실제 에디터에서 열어
  기존 항목과 맞댔다 - 편집의 `삭제` 는 기존에 없던 항목이고 모자란 것은 없다.

- **D-162. 캔버스 뷰 눈금 숫자가 0 을 `-2.98e-08` 로 적었다.** (2026-09-22) Updates D-144.
  사용자가 처음 지적한 것들(레이어 창의 부모 삼기·빈자리에 놓아 해제·위로 끌어 순서 바꾸기, 게임 뷰에 기즈모도 편집도
  없음)을 지금 빌드의 실제 에디터에서 다시 해 보다가 드러났다 - 그것들은 그대로 된다. 눈금을 `x += step` 으로 더해 가서
  오차가 쌓였다. 선마다 번호에 간격을 곱하도록 바꿔 0 은 정확히 0 이고, 열 칸마다의 진한 선도 번호로 가른다. 왼쪽 아래
  구석에서 Y 숫자가 X 숫자 줄과 포개지던 것도 건너뛴다. 확인은 실제 에디터 화면으로 했다(간격 0.2 에서 `0`).
  드라이버가 끄는 동안 마우스를 붙잡고 있어 사용자의 실제 마우스가 섞여 들 수 있다 - 한 번씩 본 확대·도크 경계 이동은
  되풀이되지 않아 그것으로 본다.

- **D-163. 레이어 창의 오브젝트 줄에 눈 표시 - 캔버스 뷰에서만 감춘다.** (2026-09-23)
  기존 `ImEditor` 의 공개 기능을 하나씩 맞대다 찾았다(`SetCanvasViewHidden`). 기존 레이어 창은 **오브젝트마다** 눈이
  있어 누르면 그 오브젝트가 캔버스 뷰에서만 사라지고(`ObjectFlag_EditorHidden`), 캔버스 뷰의 집기·상자 선택에서도 빠졌다.
  게임과 게임 뷰는 그 비트를 보지 않았다. 우리는 레이어 줄에만 눈이 있었다.
  - **어디에 남기나(사용자 결정 2026-09-23): 캔버스 파일에 남기고 패킹할 땐 뺀다.** 오브젝트의 `m_flags`(쓰이지 않던
    자리)에 `ObjectFlagEditorHidden` 을 두고 `.jcanvas` 에 `Flags:` 로 적는다(0 이면 적지 않는다). `WriteCanvasText` 에
    `CanvasWriteMode::Package` 를 두어 `EditorOnlyObjectFlags` 를 지우고 적는다 - 패킹이 서면 이것으로 적는다(빌드 시스템은
    아직 없다).
  - **그리기**: 추출한 항목에 이미 `owner` 가 있어, 캔버스 뷰 제출(`SubmitEditorView2D`·`3D`)만 감춘 것을 건너뛴다.
    게임 뷰 제출은 그대로다.
  - **집기**: 캔버스 뷰의 2D 집기·상자 선택·3D 집기와 콜라이더 그리기가 감춘 것을 건너뛴다. 고른 것의 기즈모는 남는다 -
    레이어 창에서 골라 옮길 수 있어야 한다.
  - **편집은 커맨드다**: `SetObjectEditorHiddenCommand`. 활성 토글과 모양이 같아 둘의 몸을 `ObjectToggleCommand` 한 벌로
    묶었다(되살릴 값 먼저 뜨기·바뀌는 것이 없으면 쌓지 않기·오브젝트마다 제 값으로 되돌리기). 지웠다 되돌려도 감춘 채이도록
    오브젝트 스냅숏이 플래그를 뜬다(전에는 플래그 자체를 뜨지 않았다).
  - **위젯 하나로 그린다**: `Widget::RowEyeToggle` - 레이어 줄과 오브젝트 줄이 같은 자리·크기의 눈을 쓴다.
  회귀 테스트: 줄의 눈을 누르면 한 커맨드로 감추고, 캔버스 뷰에서 빨간 스프라이트 픽셀이 사라지며, 가운데를 눌러도
  고르지 않고, 되돌리면 같은 누름이 고르며, 지웠다 되돌려도 감춘 채고, 게임 뷰에는 그려진다. 캔버스 파일은 `Flags: 1` 로
  남고 `Package` 는 뺀다. 그리기 건너뛰기·집기 건너뛰기·패킹 빼기·스냅숏 플래그를 각각 되돌리면 각 검사가 죽는다.
  실제 에디터에서 오브젝트 줄에 눈과 툴팁("캔버스 뷰에서 이 오브젝트를 보이거나 감춥니다")이 서고 누르면 가린 눈이 된다.
  `ImEditor` 의 나머지 공개 기능 대조: 창 만들기·찾기(패널), 미룬 일(`Perform*` 요청), 팝업(같은 API), 캔버스·게임 뷰 타깃,
  캔버스 뷰 선택·들어가기 표시는 있다. ~~레이어 썸네일은 레이어가 자기 텍스처를 갖지 않아 해당 없음(D-142)~~ → D-288(그 레이어만 따로 그린다), 카메라 컬링
  통계와 GPU 프로파일러 미리보기는 렌더러에 그 수치가 없어 열림이다.

- **D-468. 리타기팅 1 차: 다른 뼈대의 메시·클립을 애니메이터 뼈대에 잇는다. 이름이 맞으면 이름으로, 아니면 두 뼈대 메타의 휴머노이드 대응표(`BoneMap`, Godot 의 56 뼈 프로필)로 잇고, 클립은 쉬는 자세를 맞춘 뒤 모델 공간의 회전 변화를 옮긴다. 체인(IK) 리타기터는 IK 작업 때 한다.** (2026-12-04, 사용자: 범위 "공유→이름→보정", 이름 맞추기는 "메타에 대응표", 프로필은 "Godot 휴머노이드")
  Updates: D-451 (리타기팅 첫 단계는 가져올 때 뼈 이름을 바꾸는 것이 아니라 뼈대 메타의 대응표다. §3.2 의 열림이던 프로필 뼈 목록과 빠진 뼈 처리를 정한다), D-453 (애니메이터에 없는 메시 뼈는 바인드 포즈가 아니라 이어진 가장 가까운 조상을 따른다).
  (1) **대응표**: 뼈대 하위 항목의 `BoneMap:`(프로필 뼈 이름 → 이 뼈대의 뼈 이름)이다. 다른 하위 항목에 적으면 메타 읽기가 실패하고, 다시 가져와도 남는다. 원본 뼈 이름은 바꾸지 않는다(소켓·마스크·트랙이 원래 이름을 그대로 쓴다). 실린 뼈대는 `SkeletonData::boneMap` 이다.
  (2) **프로필**: Godot `SkeletonProfileHumanoid` 의 56 뼈를 차례·이름 그대로 쓰고 무리 일곱(몸통·팔·손·다리)으로 나눈다(`HumanoidProfile`). 자동 대응 `AutoMapHumanoid` 은 이름을 낱말로 나누고(대소문자·숫자 경계, `mixamorig:` 같은 이름공간은 뗀다)
  옆(l·left·r·right)과 부위 낱말을 본다. 비틀림·IK·끝·보조 뼈(`twist`·`roll`·`ik`·`pole`·`end`·`nub`·`helper`·`metacarpal`·`weapon` 등)는 고르지 않는다. 척추는 엉덩이와 목(없으면 어깨)의 부모 사이 사슬을 하나면 Spine, 둘이면 Spine·Chest, 셋 이상이면 처음·가운데·끝으로 나누고,
  손가락은 깊이 차례로 세 마디, Root 는 엉덩이의 조상일 때만 잇는다.
  (3) **클립의 원본 뼈대**: `AnimationClipData::skeleton` 은 같은 모델의 뼈대 중 트랙 이름과 가장 많이 맞는 것이다(느슨한 파일은 디코드한 뼈대, 패키지는 `CookedSkeleton` 블롭). 스킨이 없는 모델의 클립은 원본 뼈대가 없어 리타기팅하지 않는다.
  (4) **묶기**: 클립의 원본 뼈대가 애니메이터 뼈대와 다르고, 두 뼈대에 대응표가 있고, 이어지는 뼈가 하나라도 있으면 리타기팅한다. 아니면 전처럼 이름으로 묶는다(D-451). 레이어는 클립 세대나 원본 뼈대의 세대가 바뀌면 다시 묶고, 크로스페이드의 앞 클립도 같다.
  (5) **리타기팅 셈**(`AnimationRetarget`): 묶을 때 대상의 쉬는 자세를 맞춘다 - 이은 뼈를 부모부터 내려가며, 다음 프로필 뼈(팔 → 아래팔, 손 → 가운데 손가락 뿌리 등 방향 규칙 표)로 향하는 방향을 원본 쉬는 자세의 방향으로 최소 회전만큼 돌린다(Unreal 리타기터의 자동 맞춤 자리).
  프레임마다 클립을 원본 뼈대로 뽑아 뼈마다 모델 공간 회전의 변화(애니 x 쉬는 자세의 역)를 맞춘 대상 쉬는 자세에 곱하고, 이미 옮긴 부모로 나눠 로컬로 되돌린다 - 뼈 롤이 달라도 같은 몸짓이다. 위치는 Root·Hips 만 받고, 원본의 이동을 엉덩이 높이 비(대상/원본)로 늘이거나 줄인다.
  다른 뼈는 대상의 뼈 길이를 지킨다. 배열은 묶을 때 잡고 뽑기는 할당하지 않는다. **가정**: 두 모델이 모델 공간에서 같은 쪽을 본다(가져오기가 위쪽만 맞춘다).
  (6) **메시 공유**: 애니메이터와 다른 뼈대의 스킨 메시는 애니메이터마다 팔레트를 둔다(`Animation3DSystem::MeshPalette`). 메시 뼈를 이름으로, 없으면 두 대응표의 같은 프로필 뼈로 애니메이터 뼈에 잇고, 이어지지 않는 뼈는 이어진 가장 가까운 조상에 붙어
  함께 움직인다(조상도 없으면 단위 행렬). 뼈대 세대가 바뀌면 다시 짓고 자세가 바뀐 프레임에만 다시 센다. `MeshRender3DSystem` 이 `FindSkinMatrices(애니메이터, 메시 뼈대)` 로 받는다. 메타에서 "이 뼈대를 쓴다" 를 가리키는 칸은 아직 없다 - 애니메이터의 `skeletonId` 가 다른 모델의 뼈대를 가리키면 된다.
  (7) **에디터**: 모델 에디터 계층의 `휴머노이드` 칸(머리 끝 단추가 자동 대응)에 `뼈 대응표  n / 56` 줄이 있고, 누르면 디테일 칸이 무리마다 접는 칸(손은 접힌 채)과 프로필 뼈마다 뼈 드롭다운을 보인다. 머리 끝 단추는 자동 대응·모두 지우기다.
  한 번 고치기가 창 스택의 메타 커맨드 하나이고, 한 뼈는 한 칸에만 있다(다른 칸에 고르면 앞 칸에서 빠진다). 아이콘은 MDI `human`·`auto-fix` 를 더했다.
  시험: `Animation3D` 의 `TestAutoMapFindsCommonRigNames`(Mixamo 이름 28 뼈, 마네킹 이름의 twist·IK·metacarpal 은 빠진다), `TestRetargetAlignsRestPosesAndCarriesMotion`(T 자세 원본과 뼈를 굴린 A 자세·두 배 크기 대상 - 원본이 쉬면 대상 팔이 수평,
  1 초에 위를 가리키고, 엉덩이가 (2, 2, 0), 뼈 길이는 대상 것, 같은 뼈대끼리는 `SampleClip` 과 같고, 대응표가 없으면 묶지 않는다), `TestAnotherModelsMeshAndClipFollowTheAnimator`(Spine 을 Back 으로 바꾼 다른 모델 - 대응표가 없으면 이름으로 묶여 Back 은 Hip 을 따르고,
  두 메타에 대응표를 쓰고 다시 읽으면 리타기팅이 서서 Spine 이 90° 돌고 Hip 이 y 2, 메시의 Back 이 Spine 을 따른다), `EditorApplication` 의 `TestTheModelEditorEditsTheBoneMap`(자동 대응이 메타에 커맨드 하나, 칸 옮기기, 범위 밖 거절, 지우기와 되돌리기, 다시 읽힌 뼈대의 대응표).
  뮤테이션 넷(쉬는 자세 맞춤 끄기, 높이 비 1, 팔레트의 조상 따르기 끄기, 같은 뼈를 두 칸에 남기기)이 모두 잡혔다. 대응표 화면은 `JBRO_EDITOR_SHOT` 으로 찍어 보았다.
  알려진 한계: 위치는 Root·Hips 만이고 앞쪽은 맞추지 않는다. 방향 규칙의 다음 뼈가 한쪽에 없으면 그 뼈는 맞추지 않는다(손가락 없는 손 등). 확인하지 않은 것: 실제 Mixamo·마네킹 파일끼리 리타기팅한 화면, 체인 리타기터(IK).

- **D-467. FBX 의 스킨·뼈대·애니메이션을 읽는다. 뼈는 스킨 클러스터의 노드와 그 위로 이어지는 뼈 노드이고, 스킨 메시의 정점은 바인드 때의 자리로 옮기며, 애니메이션은 스택마다 `ufbx_bake_anim` 으로 굽는다.** (2026-11-26, 사용자: 다음 3D 차례를 "패키지 굽기 → FBX" 로 골랐다)
  Updates: D-456 (glTF 만 읽던 뼈대·스킨·애니메이션 - FBX 도 같은 `ModelSkeleton`·`ModelMesh::skin`·`ModelAnimation` 을 낸다).
  (1) **뼈대**: 뼈는 클러스터가 가리키는 노드와, 그 위로 끊기지 않고 이어지는 ufbx 의 뼈 노드(`node->bone` 이 있는 LimbNode 따위)다 - 가중치 없는 중간 뼈도 자세가 이어지게 넣는다.
  뿌리 뼈가 같은 뼈들이 뼈대 하나이고, 한 스킨이 두 뿌리를 가리키면 두 무리를 합친다(메시 하나 = 뼈대 하나). 뼈는 깊이 차례라 부모가 앞에 온다. 이름은 노드 이름이고 겹치면 ` (2)` 다. 뼈대 이름은 `Skeleton` 이다.
  뿌리 부모는 첫 뿌리의 바로 위 노드(뼈가 아닌 `Armature` 따위)의 월드 행렬이고, 파일의 뿌리 밑이면 단위 행렬이다. 쉬는 자세는 노드의 로컬 값이다(glTF 와 같이 파일의 노드 자세 - 바인드 자세가 아니다).
  (2) **역바인드는 뼈마다 하나**이고 스킨 메시의 정점·법선·탄젠트는 **메시가 놓인 자리**(첫 인스턴스 노드의 `geometry_to_world`)로 옮겨 둔다. 역바인드는 클러스터의 `geometry_to_bone` x 그 메시 자리의 역이라
  스킨 행렬이 ufbx 의 `geometry_to_world`(뼈 자세 x `geometry_to_bone`)와 같아지고, 같은 뼈대를 쓰는 메시들이 역바인드 하나를 함께 쓴다(클러스터 행렬은 메시 자리까지 들어 메시마다 다르다). glTF 의 스킨 메시가 노드 자리를 보지 않는 것과 같은 뜻이다.
  클러스터의 `bind_to_world` 는 쓰지 않는다 - ufbx 문서가 `geometry_to_bone` 을 권하고, 처음 짠 판(`bind_to_world` 의 역)은 손으로 쓴 시험 파일의 `Transform` 칸을 잘못 적은 것(메시 월드 행렬로 적음 - 파일은 `TransformLink` 의 역 x 메시 자리를 적는다)을 가렸다.
  메시마다 첫 스킨만 본다. 가중치는 ufbx 가 큰 것부터 늘어놓은 앞의 넷이고 glTF 와 같이 합이 1 이 되게 다시 나눈다(가중치 없는 정점은 뼈 0).
  (3) **애니메이션**: 스택마다 `ufbx_bake_anim`(시작을 0 으로 당김, 곡선은 ufbx 기본 30 Hz 로 다시 뜬다)으로 받아 뼈 노드의 위치·회전·크기를 선형 트랙으로 둔다. 바뀌지 않는 채널은 쉬는 자세와 다를 때만 둔다.
  위치는 임포트 배율로 늘린다. 뼈를 움직이지 않는 스택은 클립이 아니다. 축·단위 변환은 지금처럼 ufbx 가 하고(`MODIFY_GEOMETRY` - 뿌리 노드가 축 회전을 든다) 굽힌 로컬 값이 같은 기준이다.
  알려진 한계: 뼈 사이에 뼈가 아닌 노드가 끼어 접은 뼈와 합친 뼈대의 둘째 뿌리는 쉬는 자세를 상대 행렬로 두고 트랙을 받지 않는다(그 노드의 움직임을 모른다). 이중 사원수 스킨·블렌드셰이프는 읽지 않는다.
  시험: `ModelDecoder` 의 `TestAnFbxSkinDecodesIntoSkeletonAndClip` - Z 위·센티미터로 손으로 적은 ASCII FBX(뼈 둘, 메시 노드는 x 50, 정규화하지 않은 가중치 2, 1 초에 Hip 을 x 100 옮기는 스택)를 배율 2 로 읽고
  **런타임의 자세 셈**(`ComputeBoneMatrices`·`ComputeSkinMatrices`)으로 쉬는 자세의 스킨이 모든 정점을 제자리에 두는지, Spine 의 월드 자리(Y 위 2 m), 정점의 바인드 자리(x 1 m), 가중치, 1 초에 Hip 과 스킨 전체가 x 2 m 옮겨지는지 본다.
  뮤테이션 넷(역바인드가 배율을 무시, 정점을 메시 자리에 둠, 위치 트랙이 배율을 무시, 가중치를 다시 나누지 않음)이 모두 잡혔다.
  실측(이 PC 의 Blender 내보내기 FBX 하나, 8.9 MB): 메시 셋·뼈 141·클립 여덟(트랙 51~400)으로 읽히고, 쉬는 자세의 스킨이 정점을 옮기는 최대 거리(1.07·0.97·1.56 cm)가 ufbx 자신의 스킨 셈(`ufbx_get_skin_vertex_matrix`)과
  다섯째 자리까지 같다 - 파일의 노드 자세(손가락 등)가 바인드 자세와 달라 생기는 차이이고 디코더의 어긋남이 아니다. 이 파일은 cm 단위로 적힌 미터 값이라 `convertUnits` 를 켜면 1.8 cm 키로 읽힌다(정적 메시와 같은 동작, 사용자가 옵션을 끈다).
  확인하지 않은 것: Maya·Mixamo 의 FBX, 캐릭터를 에디터에 놓고 재생하는 화면.

- **D-466. 게임 빌드가 스킨 모델을 뼈대·클립과 함께 굽는다. 쿡된 메시는 스킨 깃발 뒤에 뼈대 아이디와 정점마다의 뼈·가중치를 들고, 뼈대·클립은 새 블롭 `CookedSkeleton`(8)·`CookedAnimationClip`(9)이다.** (2026-11-26, 사용자: 다음 3D 차례를 "패키지 굽기 → FBX" 로 골랐다)
  Updates: D-398 (쿡된 메시의 모양 - 깃발 4 번 비트), D-456 (하위 Skeleton·AnimationClip 을 게임이 모델 없이 읽는다).
  고친 까닭: 쿡이 하위 Mesh·Texture·Material 만 모델에서 꺼내고 Skeleton·AnimationClip 은 레코드만 두었으며, 쿡된 메시에 스킨 칸이 없었다. 그래서 패키지로 연 게임은 메시의 스킨·뼈대 아이디를 잃고
  뼈대·클립을 읽으려면 없는 모델 원본을 찾았다(캐릭터가 쉬는 자세로 굳는다). 쿡된 메시로 읽을 때는 메시 소켓(D-460)도 빠졌다.
  (1) **메시**: `CookedMesh` 블롭의 깃발 4 번 비트가 스킨이고, 켜져 있으면 인덱스 뒤에 뼈대의 아이디 16 바이트와 정점마다 `ModelSkinWeights`(32 바이트)가 온다. 쓰는·읽는 함수는 구조체 `CookedMesh` 를 주고받는다.
  옛 패키지(깃발 없음)는 그대로 읽힌다. 게임은 느슨한 파일과 같이 뼈대를 함께 잡고(`skeletonAsset`) 메시 소켓을 패키지에 실린 모델 메타에서 읽는다.
  (2) **뼈대·클립**: 뼈대는 이름·뿌리 부모 행렬·뼈마다 이름·부모·쉬는 자세·역바인드(`WriteCookedSkeleton`, 부모가 앞의 뼈가 아니면 거절), 클립은 **클립 설정을 걸기 전의 원본 애니메이션**(`WriteCookedAnimation`)이다 -
  구간·반복·이벤트와 뼈대의 소켓·마스크는 모델 메타에 있고 메타는 패키지에 실리므로 게임이 느슨한 파일과 같은 함수(`ApplyModelClipSettings`·`ReadSubAssetSockets`)로 건다. 나눈 클립(D-462)은 제 원본을 하나씩 든다
  (같은 원본을 나눈 클립이 여럿이면 원본이 그만큼 겹쳐 실린다 - 잰 크기 문제가 생기면 원본 하나를 가리키게 바꾼다). 쿡된 클립의 이름은 클립 레코드의 이름이다. 길이·개수가 망가진 블롭은 큰 배열을 잡기 전에 거절한다.
  (3) 에셋 시스템은 쿡된 뼈대·클립이 있으면 모델을 디코드하지 않고, 미룬 로드도 하지 않는다(블롭 하나를 읽을 뿐이다). `CookReport` 에 `cookedSkeletons`·`cookedClips` 를 더했다.
  시험: `Package` 의 `TestASkinnedModelShipsWithItsSkeletonAndClips` - 스킨 glTF 의 메타에 뼈대·메시 소켓, 뼈 마스크, 클립 설정(끝 0.75·반복 끔·이벤트), 나눈 클립을 적고 메시 하나로 모아 구운 뒤 원본 폴더를 지우고,
  패키지로 읽은 메시의 스킨(바이트까지)·뼈대 아이디와 함께 잡은 뼈대·메시 소켓, 뼈대의 뼈(이름·부모·자세·역바인드)·뿌리 부모·소켓·마스크, 두 클립의 트랙(바이트까지)·이름·설정이 느슨한 것과 같은지 본다.
  깨진 블롭(짧은 뼈대·제 부모인 뼈·값이 모자란 회전 키·가중치가 모자란 스킨 메시)은 거절된다. 뮤테이션 셋(쿡이 스킨을 버림, 쿡된 클립에 설정을 걸지 않음, 나눈 클립을 제 이름으로 찾음)이 모두 잡혔다.
  확인하지 않은 것: 3D 게임 호스트를 패키지로 띄워 스킨 캐릭터가 움직이는 화면(그리는 길은 느슨한 파일과 같은 `MeshData`·`SkeletonData`·`AnimationClipData` 를 받는다).

- **D-465. 모델 에디터를 계층·미리보기·디테일 세 칸과 아래 시간 축으로 다시 짠다. 그리는 것은 새 공용 위젯 `Widget::Timeline`·`TrailingButtons`·`RowTrailingText`·`DetailHeading`·`EmptyState` 다.** (2026-11-26, 사용자: "레이아웃 진짜 개구리네", "그렇게 다시 짜", "디자인도 별로야. 공용화를 만들고 쓰고 깔끔하게", "유저입장에선 글씨가 많은게 꼭 안좋을 수도 있다")
  Updates: D-461 (창의 배치), D-462 (클립 설정과 이벤트 줄의 자리, 타임라인의 반복 칸을 뺐다), D-463 (소켓 목록의 자리), D-464 (마스크 목록과 폼의 자리).
  고친 까닭(화면으로 본 것): 왼쪽 한 칸에 뼈대·소켓·마스크·클립·이벤트 다섯 가지가 몰려, 고른 항목의 폼이 목록 사이에 끼어 아래를 밀어냈고(마스크 폼과 이벤트 목록이 칸 밑으로 잘렸다), 반복 칸이 둘이었으며,
  타임라인은 눈금 없는 슬라이더 하나였고, 긴 안내문이 자리를 먹었다. 패널이 줄 끝 글자와 이벤트 줄을 손으로 그렸다.
  (1) **배치**: 왼쪽은 계층이다 - 접는 머리 셋(`뼈대`·`뼈 마스크`·`애니메이션`)이고 머리 끝의 아이콘 단추가 더하기다(소켓 추가 `+`, 마스크 추가 `+`, 구간 나누기 가위). 소켓은 제 뼈 아래 잎 줄이고
  (뼈대에 없는 뼈를 가리키는 소켓은 트리 끝), 줄마다 종류 아이콘(뼈·마름모·마스크·클립)이 붙는다. 가운데가 미리보기, 오른쪽이 디테일이다. 두 경계는 끌어 바꾼다(계층 150, 디테일 200, 미리보기 200 픽셀까지).
  (2) **디테일은 마지막으로 고른 것 하나의 폼이다**(뼈·소켓·마스크·클립): 제목 줄(아이콘·이름·흐린 설명)과 줄 끝의 삭제·나누기 아이콘, 그 아래 폼이다. 마스크를 고른 동안에는 뼈를 골라도 마스크 폼에 남아 그 뼈의 가중치를 고친다
  (트리 줄 끝의 가중치와 관절 색도 그대로). 뼈 폼은 부모와 `소켓 추가`, 클립 폼은 이름(나눈 클립)·시작·끝·반복과 접는 `이벤트` 목록(머리 끝 `+` 는 지금 시간에 더한다)이다. 고른 것이 없으면 처음에는 고른 클립을 보인다.
  (3) **시간 축**: 재생 줄(재생·멈춤, 지금 시간, 오른쪽 끝의 속도 `x1.00`)과 `Widget::Timeline` 이다. 눈금 줄은 1·2·5 단위의 큰 눈금(글자 60 픽셀 간격)과 그 다섯 칸 작은 눈금이고, 누르거나 끌면 그 시간으로 가서 멈춘다.
  이벤트 트랙은 줄 이름 칸(깃발 아이콘과 `이벤트`)과 마름모 표식이고, 빈 자리를 두 번 누르면 더하고 표식을 끌어 옮긴다(손을 뗄 때 커맨드 하나). 재생 선이 눈금 줄부터 트랙까지 긋는다. 반복은 클립 설정이라 디테일에만 있다.
  (4) **공용 위젯**(`Widget/Pane.h`·`Widget/Timeline.h`): `TrailingButtons` 는 바로 앞 항목(접는 머리·제목 줄)의 오른쪽 끝에 아이콘 단추를 오른쪽부터 놓는다. `RowTrailingText` 는 앞 줄의 창 오른쪽 끝에 글자를 쓴다(트리 항목 칸은 글자 폭까지라서).
  `DetailHeading` 은 디테일 칸의 제목 줄, `EmptyState` 는 빈 칸 가운데의 흐린 아이콘과 짧은 글이다. `Timeline` 은 자료를 모르고 표식 시간·이름을 받아 이번 프레임의 누름·끌기·놓기·더하기를 돌려준다. 색은 `EditorTheme` 의 것만 쓴다.
  아이콘 여덟(`Bone`·`Socket`·`BoneMask`·`AnimationClip`·`Event`·`Branch`·`Eraser`·`Speed`, MDI 7.4.47 의 글리프 번호를 글꼴의 post 표에서 읽어 확인)을 더했다. 로컬라이징 키 `model_editor.parent`·`model_editor.no_selection` 을 더하고,
  쓰지 않게 된 `model_editor.sockets`·`model_editor.no_sockets` 를 지웠으며, 두 안내문을 줄였다(`모델 파일의 클립`, `이벤트가 없습니다` - 두 번 눌러 더한다는 설명은 이벤트 트랙의 툴팁에 있다).
  (5) 패널의 공개 API(시험이 쓰는 `AddMask`·`SelectBone`·`SetClipRange` 등)는 그대로다. 줄의 글자(아이콘과 이름)는 목록이 바뀔 때만 짓는다(§11.1).
  시험: `EditorApplication` 의 모델 에디터 네 시험이 새 배치에서 돈다. 이벤트 끌기는 시간 칸 폭에 맞춘 시간으로 옮겨지는지 보고(전에는 0.15 초 넘음만 봤다 - 칸이 넓어지자 80 픽셀이 0.15 초에 못 미쳤다),
  표식을 누르기만 하면 커맨드가 서지 않는지, 눈금 줄을 누르면 그 시간에 멈추는지를 더했다. 뮤테이션: 시간 칸의 x→시간 계산이 칸 왼쪽을 무시하면 끌기 시험에 걸린다.
  표식을 놓을 때 값이 같으면 커맨드를 남기지 않는 가드는 넣었다가 뺐다 - `SetAssetFileCommand` 가 같은 글의 커맨드를 이미 거절한다(뮤테이션이 살아남아 알았다).
  스크린숏(1024×768)으로 계층 트리의 소켓 줄, 소켓·마스크·클립·뼈 디테일, 눈금과 이벤트 표식을 보고, 클립 폼 표 안에 이벤트 머리가 들어가 들여 써지던 것과 눈금 줄 끝 글자가 잘리던 것을 고쳤다.
  남은 것: 계층의 우클릭 메뉴(이름 바꾸기·삭제), 이벤트 트랙의 확대·이동, 눈금 줄의 프레임 단위 표시.

- **D-464. 스켈레탈 3d: 뼈 마스크와 애니메이터의 위 레이어 칸. 마스크는 뼈대 메타의 `Masks` 에 뼈 이름마다 가중치로 적고, 모델 에디터에서 만들고 고치며 미리보기에 겹칠 클립으로 본다. 애니메이터는 레이어 1..3 의 클립·가중치·더하기·마스크를 칸으로 든다.** (2026-11-25, 사용자: "3d 진행")
  Updates: D-453 (마스크를 만드는 뿌리·깊이는 편집 도구이고 파일에는 결과만 적는다), D-457 (레이어 1 이상을 스크립트 없이 칸으로 건다), D-459 (핸들에 `UseLayerMask`), D-461 (모델 에디터에 마스크 목록), D-462 (창의 커맨드 스택).
  사용자와 정한 셋(2026-11-25): 레이어가 쓸 마스크는 **애니메이터의 레이어 칸**에서 고르고 스크립트는 마스크 이름으로도 바꾼다, 저장은 **뼈 이름마다 값**(적지 않은 뼈는 0), 미리보기는 **가중치 색칠과 겹칠 클립 재생** 둘 다.
  (1) **형식**: `ModelBoneMask{name, bones}` 와 `ModelMaskBone{bone, weight}`(`AssetTypes`). 모델 `.jmeta` 의 `Skeleton/…` 항목만 `Masks` 를 든다 - 다른 종류에 있으면 읽기·쓰기 모두 실패다. 빈 목록은 적지 않고, 다시 가져와도 같은 키의 뼈대면 지킨다.
  실린 `SkeletonData` 가 `masks` 를 들고 메타를 고치면 소켓처럼 제자리 재로드로 바뀐다. `BuildNamedMaskWeights` 가 이름을 뼈 번호의 가중치로 푼다(0..1 로 자르고, 뼈대에 없는 뼈 이름은 건너뛴다).
  (2) **애니메이터의 위 레이어 칸**: `layer1Clip`·`layer1Weight`(0..1)·`layer1Additive`·`layer1Mask` 가 레이어 1..3 마다 있다(고정 칸 열둘 - 레이어 수가 정해져 있고 구조체 배열 칸은 컴포넌트에 아직 없다).
  마스크 이름은 `TextId` 다(D-51, 붙이기의 `socket` 과 같다 - 떼일 때 칸을 돌려준다). 시스템은 시작할 때 칸을 걸고, 칸이 마지막으로 건 값과 달라질 때만 그 레이어에 다시 건다(글자는 칸의 번호와 판번호로 본다 - 프레임마다 견주지 않는다).
  그 사이 스크립트가 바꾼 것은 칸이 다시 바뀔 때까지 산다. 클립 칸은 처음에는 `playOnStart` 를 따르고, 뒤에 바꾸면 늘 틀며, 비우면 멈춘다. 처음의 빈 클립 칸은 레이어를 건드리지 않는다. 목록 안이지만 아직 실리지 않은 클립은 실릴 때까지 다음 프레임에 다시 본다.
  (3) **이름 마스크의 런타임**: 레이어가 `maskName` 을 든다. `Animation3DSystem::UseLayerMask` 가 이름으로 걸고(빈 이름은 지운다), 뼈대가 바뀌거나 다시 읽히면 `Prepare` 가 이름으로 다시 짓는다 - 모델 에디터에서 마스크를 고치면 캔버스의 애니메이터도 따라간다.
  없는 이름은 어떤 뼈에도 닿지 않는다(모든 뼈 0, 걸 때마다 경고) - 모든 뼈 1(전신 덮어쓰기)보다 덜 놀랍다. 뿌리·깊이(`SetLayerMask`)와 이름은 서로를 지운다. 스크립트는 `Handle::Animator3D::UseLayerMask(layer, name)`(명령 `UseMask`, 이름 63 바이트까지).
  3D 스크립트 약속 판 `Framework3DServiceContextAbiVersion` 이 8 이다(핸들 멤버와 컴포넌트 칸).
  (4) **모델 에디터**: 소켓 아래가 고른 뼈대의 마스크 목록이다. `마스크 추가` 는 고른 뼈(없으면 첫 뼈)와 그 아래를 섞는 깊이만큼 채운 마스크를 겹치지 않는 이름(`Mask`, `Mask 2` …)으로 만든다.
  고른 마스크는 이름·고른 뼈의 가중치(줄 이름이 그 뼈의 이름, 슬라이더를 끄는 동안 초안이고 손을 뗄 때 커맨드 하나, 0 이면 목록에서 뺀다)·섞는 깊이와 `가지 채우기`(고른 뼈의 가지만, 밖은 그대로 - 팔 둘을 겹쳐 채운다)·
  `가중치 지우기`·`마스크 삭제` 를 고친다. 마스크를 고르면 뼈대 트리 줄 끝에 뼈마다 가중치가 보이고(0 은 흐리다) 미리보기의 관절과 뼈 선이 가중치 색이다(0 회색, 1 초록).
  `겹칠 클립` 은 미리보기 전용이다(메타에 적지 않는다): 레이어 1 에 그 클립을 그 마스크로 바탕과 같은 시간부터 틀고, 타임라인을 끌면 둘이 같이 간다. 편집은 창의 커맨드 스택이다(메타 하나, 레지스트리는 다시 훑지 않는다).
  (5) **인스펙터**: 애니메이터의 `layerNMask` 칸은 그 애니메이터가 쓰는 뼈대(시스템이 푼 것)의 마스크 이름에서 고르고, 첫 항목 `(없음)` 이 마스크를 지운다(모든 뼈). 뼈대가 서지 않았거나 마스크가 없으면 글자 칸이다.
  로컬라이징 키 열둘(`model_editor.masks` 등).
  시험: `Animation3D` 의 `TestUpperLayerSettingsAndNamedMasks`(메타 읽기·쓰기·다른 종류의 거절·다시 가져와도 남음, 이름 마스크 풀기, 칸으로 레이어 1 이 마스크 밖의 Hip 을 두고 Spine 만 돌림, 칸 바꾸기의 다시 걸기,
  스크립트가 바꾼 것이 칸이 그대로인 동안 삶, 없는 이름은 아무 뼈에도 안 닿음, 가중치·더하기·클립 칸, 메타를 고쳐 뼈대를 다시 읽으면 이름으로 다시 지음, 캔버스 파일에 칸이 저장되고 읽힘),
  `EditorApplication` 의 `TestTheModelEditorEditsMasks`(실제 에디터에서 고른 뼈로 마스크 추가·창 스택·뼈대 재로드·뼈 가중치·지우기·가지 채우기·겹칠 클립이 미리보기 레이어 1 을 그 마스크로 틂·이름 바꾸기를 미리보기 레이어가 따름·
  삭제와 되돌리기·캔버스 애니메이터의 칸이 뼈대 마스크를 이름으로 고름, 에디터 스택은 그대로). 뮤테이션 다섯(이름 마스크를 풀 때 값을 넣지 않음·마스크 칸의 판번호를 보지 않음·다시 가져올 때 마스크를 버림·미리보기가 겹칠 클립에 마스크를 걸지 않음·가지 채우기가 깊이를 무시)이 모두 시험에 걸렸다.
  스크린숏으로 마스크 목록·폼·관절 색을 보고, 트리 줄 끝의 가중치가 뼈 이름과 겹치던 것(트리 항목의 칸은 글자 폭까지다)을 창 내용의 오른쪽에 붙여 고쳤다.
  남은 것: 인스펙터의 클립 칸(`startClip`·`layerNClip`)을 클립 이름으로 고르기(지금은 번호), 마스크 이름을 바꾸면 그 이름을 쓰던 애니메이터 칸은 따라 바뀌지 않는다(소켓 이름과 같다 - 없는 이름이 되어 경고한다),
  같은 메타를 창의 스택과 에디터의 스택이 함께 고칠 때의 되돌리기 겹침(D-462 의 남은 것), 더하기 레이어의 기준 포즈(아직 쉬는 자세).

- **D-463. 스켈레탈 3c: 모델 에디터의 소켓과 캔버스 뷰의 소켓 표시. 창 안에서 소켓을 달고 고치며 미리보기의 기즈모로 끌어 옮기고, 캔버스 뷰는 고른 애니메이터·붙인 오브젝트의 소켓을 마름모로 보인다.** (2026-11-25, 사용자: "3c 진행")
  Updates: D-460 (소켓을 고치는 곳에 모델 에디터가 더해졌다 - 인스펙터의 소켓 목록은 그대로다), D-461 (미리보기 위의 기즈모), D-462 (창의 커맨드 스택).
  범위는 D-461 에서 사용자와 정한 조각 그대로다(창 안 목록·기즈모로 끌기·캔버스 뷰 표시). 미리보기 전용 붙이기(D-453 의 "미리보기 붙이기")는 이번에 넣지 않았다.
  (1) **창 안 소켓**: 뼈대 트리 아래가 소켓 목록이다 - 고른 뼈대의 소켓 다음 메시마다의 소켓(줄 끝에 메시 이름). `소켓 추가` 는 고른 뼈(없으면 첫 뼈)에 겹치지 않는 이름(`Socket`, `Socket 2` …)의 뼈대 소켓을 달고 다시 읽힌 뒤 그것을 고른다.
  고른 소켓은 이름·뼈(뼈 이름 고르기)·위치·회전(쿼터니언 넷, 인스펙터와 같다)·크기를 고치고 `소켓 삭제` 로 뗀다. 값은 모델 메타의 그 뼈대·메시 항목 `Sockets` 이고 편집은 창의 커맨드다(메타 하나, 레지스트리는 다시 훑지 않고 그 뼈대·메시만 다시 읽는다).
  묶음 칸(위치·회전·크기)은 칸을 여럿 쌓아 마지막 칸만 손을 뗐다고 알리므로, 바뀐 값이 있고 잡은 칸이 없어질 때 확정한다.
  (2) **미리보기**: 소켓은 마름모로 그리고(관절은 원) 누르면 고른다. 고른 소켓에 기즈모(도구 줄의 옮기기·돌리기·크기)가 서고, 끄는 동안은 초안의 오프셋을 뼈 기준으로 되돌려 적다가(뼈 월드의 역 - 위치는 회전을 풀고 크기로 나눈다) 손을 뗄 때 커맨드 하나다.
  자리는 미리보기 애니메이터의 지난 자세 x 초안 오프셋(`ComposeTransform3D`, 붙이기 시스템과 같은 규칙)이다. 기즈모와 마름모가 관절 고르기보다 먼저 마우스를 받는다 - 미리보기의 입력 자리가 겹침을 허락한다.
  (3) **캔버스 뷰**: 고른 오브젝트에 애니메이터가 있으면 그 소켓(뼈대 소켓과 따르는 메시의 소켓, 뼈 이름은 빼고 - `CollectSocketNames` 에 `includeBones` 를 더했다)을, `BoneAttachment3D` 가 있으면 가장 가까운 조상 애니메이터의 소켓을 그리고
  붙인 것이 따르는 소켓(뼈 이름이어도)을 노랗게 강조한다. 이름을 함께 쓴다. 자리는 캔버스의 애니메이터가 마지막으로 셈한 자세다(편집 중에는 시작 자세).
  로컬라이징 키 열(`model_editor.sockets` 등). 스크린숏으로 기즈모·목록·캔버스 뷰의 마름모를 보고, 뼈대 칸이 좁아 소켓 폼이 잘리던 것을 처음 높이 절반으로 키웠다.
  시험: `EditorApplication` 의 `TestTheModelEditorEditsSockets`(실제 에디터에서 고른 뼈에 소켓 달기·창 스택·뼈대 재로드·소켓 자리가 Spine 위·칸으로 오프셋·기즈모의 가운데 손잡이를 마우스로 끌어 손을 뗄 때 커맨드 하나·마름모 누르기·삭제와 되돌리기·
  캔버스 뷰의 애니메이터 소켓과 붙인 오브젝트의 강조, 에디터 스택은 그대로). 뮤테이션 셋(캔버스 뷰 표시를 뺌·기즈모 끌기를 초안에 적지 않음·고른 뼈를 무시)이 모두 시험에 걸렸다.
  남은 것: 미리보기 전용 붙이기(소켓에 메시를 걸어 보기), 캔버스 뷰에서 소켓을 끌어 고치기, 회전을 오일러 각으로 보이기(지금은 인스펙터처럼 쿼터니언), 같은 메타를 창의 스택과 에디터의 스택이 함께 고칠 때의 되돌리기 겹침(D-462 의 남은 것).

- **D-462. 스켈레탈 3b: 클립 설정. 모델 메타의 애니메이션 항목에 구간·반복·이벤트를 적고, 원본에서 구간을 떼어 새 클립을 만든다. 반복은 클립이 정하고, 이벤트는 애니메이터 오브젝트의 스크립트가 `OnAnimationEvent` 로 받는다. 편집은 모델 에디터 창의 커맨드다.** (2026-11-25, 사용자: "3b 진행")
  Updates: D-450 (메타로 서는 것 - 클립의 구간·반복·이벤트), D-457·D-459 (애니메이터의 `loop` 칸과 `Play`·`CrossFade` 의 반복 인자를 걷었다), D-461 (창의 커맨드 스택).
  사용자에게 물어 정한 것(2026-11-25): 구간은 **자르기와 나누기 둘 다**(한 애니메이션에서 구간을 떼어 새 하위 에셋), 반복은 **클립이 정한다**(애니메이터 칸·스크립트 인자를 뺀다, Unity 와 같다), 이벤트는 **지금 스크립트 훅까지** 넣는다.
  (1) **자료**: `ModelClipSettings`(원본 이름·시작·끝·반복·이벤트 목록)와 `ModelClipEvent`(이름·시간)가 모델 `.jmeta` 의 `AnimationClip/…` 항목의 `Clip` 블록이다 - 다른 종류의 항목에 있으면 읽기·쓰기 모두 실패다.
  `source` 가 비면 가져온 애니메이션 그대로(키의 이름이 원본)이고 차 있으면 사용자가 **나눈** 클립이다. 구간은 원본의 초이고 `end` 가 음수면 끝까지다(에디터는 원본 길이에 닿으면 -1 로 적는다). 이벤트 시간은 자른 클립 안의 초다.
  다시 가져오기(`RefreshModelSubAssets`)는 같은 키의 설정을 옮기고, **나눈 클립은 파일에 그 이름이 없어도 남긴다**(키가 가져온 애니메이션과 겹치면 번호를 붙이고 아이디는 지킨다). 원본이 사라진 나눈 클립은 읽을 때 경고하고 서지 않는다.
  에셋 시스템이 클립을 실을 때 메타의 제 항목을 걸어(`ApplyModelClipSettings`·`CropModelAnimation` - 트랙마다 두 끝을 뽑아 키로 두고 사이의 키는 당긴다, 선형 회전은 짧은 쪽 nlerp, 계단은 앞 키) `AnimationClipData` 에
  자른 애니메이션·`loop`·시간 차례의 `events`(구간 밖은 뺀다)·`sourceDuration` 을 둔다. 메타 캐시는 제자리 다시 읽기가 비운다(메타를 쓰는 커맨드가 부른다).
  (2) **반복은 클립이 정한다**: `Animator3D` 의 `loop` 칸을 지웠다 - 옛 캔버스의 `loop:` 는 읽을 때 건너뛴다(카메라의 옛 칸과 같은 표). `Animation3DSystem::Play`·`CrossFade`, 컴포넌트의 명령, 스크립트 핸들 `Handle::Animator3D::Play`·`CrossFade` 가 반복 인자를 잃었다.
  레이어의 `loop`·`fromLoop` 도 지우고 셈·돌려 적기가 클립 자료의 `loop` 를 본다.
  (3) **이벤트**: 자세 셈(350)에서 레이어의 시간이 앞으로 갈 때 지난 이벤트를 모으고(`CollectEvents` - `(앞, 뒤]`, 재생을 시작한 첫 걸음은 0 초를 넣고, 반복은 끝까지 훑고 다음 바퀴를 훑되 한 프레임에 한 바퀴까지, 앞 프레임이 꼭 끝에 닿았으면 새 바퀴로 0 초를 넣는다,
  한 번 재생은 끝까지만), 갱신 끝에 애니메이터 오브젝트의 켜진 스크립트에 `GameScript3D::OnAnimationEvent(const AnimationEvent3D&)` 로 부른다(이름·시간·레이어·클립 번호, 이름은 훅 동안만 산다, `ScriptCallGuard`, 보내는 동안 파괴를 미룬다).
  덮어쓰는 레이어는 가중치가 0 보다 클 때만, 크로스페이드로 빠져나가는 클립은 부르지 않고, 시간을 놓으면(`SetLayerTime`) 지난 것으로 보지 않는다. 한 갱신에 256 개까지 들고 넘치면 버리고 경고한다(프레임 경로라 늘리지 않는다).
  시간이 흐르지 않은 갱신(멈춘 첫 프레임)이 "0 초부터" 표시를 지워 처음 이벤트를 빠뜨리던 것을 시험이 잡아 고쳤다. `Framework3DServiceContextAbiVersion` 6 → 7.
  (4) **에디터**: 모델 에디터 왼쪽 아래(애니메이션 목록 밑)가 고른 클립의 설정이다 - `구간 나누기`(같은 원본·구간으로 새 클립, 이름은 `원본 2` 꼴, 선 뒤 그것을 고른다), 나눈 클립만 이름 바꾸기·`클립 삭제`, 시작·끝·반복, 이벤트 목록(이름·시간·삭제, `이벤트 추가` 는 지금 시간).
  타임라인의 반복 칸도 클립 설정이다. 시간 막대 아래 **이벤트 줄**에 표식이 서고, 줄을 두 번 누르면 그 시간에 더하며 표식을 끌어 옮긴다. 끄는 칸(구간·이벤트 시간·표식)은 창 안 초안을 고치고 **손을 뗄 때** 메타 커맨드 하나로 남긴다 -
  끄는 프레임마다 모델 메타를 쓰면 다시 읽기가 매 프레임 돈다. 값만 바꾸는 편집은 레지스트리를 다시 훑지 않고 키를 바꾸는 편집(나누기·이름·삭제)만 훑는다. 편집은 **창의 커맨드 스택**이고(`model_editor.undo`·`redo`, 포커스가 있을 때 Ctrl+Z/Y),
  에디터의 스택에는 쌓이지 않는다. 대상은 `EditorApplication::DescribeAssetMeta`(고른 에셋이 아니어도 되는 메타 대상, `DescribeSelectedAssetMeta` 가 이것을 부른다). 커맨드를 실행하면 초안 배열이 다시 잡히므로 줄을 그리는 중에는 실행하지 않고 뒤로 미룬다(시험의 접근 위반으로 찾았다).
  인스펙터에서 애니메이션 하위 에셋을 고르면 안내 한 줄과 `모델 에디터 열기` 단추다. 로컬라이징 키 열일곱. 스크린숏으로 클립 설정·이벤트 줄을 보고, 폼 칸 안에서 낱말마다 접히던 안내를 폼 밖으로 옮기고 뼈대 트리의 처음 높이를 줄였다.
  시험: `Animation3D` 의 `TestClipSettingsCropLoopAndEvents`(메타 왕복·뼈대 항목의 클립 블록 거절·자르기를 자세 셈으로 견줌·계단 트랙·다시 가져오기의 설정과 나눈 클립·나눈 클립의 레코드와 읽기·이벤트의 처음·가운데·끝·다음 바퀴·한 바퀴 넘는 걸음·끌어 옮김·
  가중치 0 의 레이어·꺼진 스크립트·한 번 재생·옛 캔버스의 `loop`), `EditorApplication` 의 `TestTheModelEditorEditsClips`(실제 에디터에서 구간·창 스택의 되돌리기와 다시 하기·이벤트 더하기·표식을 마우스로 끌기·줄 두 번 누르기·나누기·이름·삭제와 되돌리기, 에디터 스택은 그대로),
  `TestTheModelEditorPreviewsAndPlays` 의 한 번 재생을 클립 설정으로, 기존 애니메이션·소켓·스킨 픽셀 시험의 한 번 재생을 메타로 옮겼다. 뮤테이션 넷(옛 `loop` 칸 건너뛰기·나눈 클립 지키기·새 바퀴의 0 초·표식 끌기)이 모두 시험에 걸렸다.
  남은 것: 같은 모델 메타를 창의 스택과 에디터의 스택(인스펙터의 소켓)이 함께 고치면 한쪽의 되돌리기가 다른 쪽의 뒤 편집을 덮는다(메타 커맨드는 파일 글자 전체를 되살린다), 게임 패키지에 클립 굽기(D-456 의 남은 것), 크로스페이드 앞 클립의 이벤트, 이벤트 표식의 여럿 고르기.

- **D-461. 스켈레탈 3a: 모델 에디터 창과 미리보기 캔버스. 모델마다 여는 비고유 패널이고, 미리보기는 3D 프레임워크가 창마다 드는 제 캔버스를 게임과 같은 애니메이터·스키닝 경로로 그린다. 3a 는 뼈대 트리·클립 재생·타임라인까지다.** (2026-11-25, 사용자: "3단계 진행")
  Updates: D-456 4 (미리보기 캔버스가 실제로 서는 자리), D-457 (애니메이션 시스템에 레이어 시간 놓기).
  사용자에게 물어 정한 것(2026-11-25): 3 단계를 **3a 뼈대·재생 → 3b 클립 설정(메타) → 3c 소켓(창 안 목록·기즈모·캔버스 뷰 표시) → 3d 레이어 뼈 마스크** 로 나눠 조각마다 커밋한다,
  미리보기는 **3D 프레임워크 안**에 둔다(프레임워크를 하나 더 띄우지 않는다 - 메시·재질·셰이더 캐시가 두 벌이 된다), 창은 에셋 브라우저의 **두 번 누르기와 우클릭 메뉴**로 연다. 기존 엔진에는 같은 화면이 없다(스프라이트 뷰어뿐, 파일 목록으로 확인).
  (1) **미리보기 캔버스**: `Framework3D::CreatePreview`·`DestroyPreview`·`GetPreviewCanvas`·`GetPreviewAnimation`·`BindPreviewAssets`·`AdvancePreview`·`GetPreviewCamera`. 미리보기마다 제 `Canvas` 와 `RenderWorld3D` 를 들고,
  시스템은 트랜스폼·메시 추출·라이트·애니메이션·붙이기뿐이다(스크립트·물리·소리·UI 없음). 메시·재질 라이브러리와 렌더러는 열린 캔버스와 함께 쓴다. 갱신은 열린 캔버스의 갱신 뒤(`UpdatePreviews`)이고 시간은 창이 `AdvancePreview` 로 준 만큼만 흐른다(에디터의 재생·멈춤과 무관).
  에셋은 열린 캔버스의 `BindCanvasAssets` 와 같은 리플렉션 길로 푼다. 번호는 프로세스에서 겹치지 않는다 - 프로젝트를 다시 열어 프레임워크가 새로 서도 창이 든 옛 번호가 남의 미리보기를 가리키지 않는다.
  (2) **그리기**: `IFramework::RenderPreviewView(PreviewViewDesc)` 와 `EngineInstance::RequestPreviewView`(한 프레임 넷까지, 편집 화면 뒤·레이어 썸네일 앞, 요청은 한 프레임짜리). 렌더 브리지의 `SubmitPreviewView3D` 는 캔버스 뷰와 같은 궤도 카메라(`MakeOrbitCamera3D` 로 묶었다)로 그리되
  **렌더러의 편집 카메라 기록(D-140)을 건드리지 않는다**(`editorView` 거짓) - 건드리면 캔버스 뷰의 기즈모가 미리보기 카메라로 선다. 쓴 카메라는 프레임워크가 들고 창이 뼈를 그 카메라로 투영한다. 하늘·후처리는 없다.
  (3) **창**(`ModelEditorPanel`, 도크 `ModelEditor`): 모델이든 하위 에셋(뼈대·애니메이션·메시)이든 받아 그 모델의 창을 열고(`EditorApplication::OpenModelEditor`), 뼈대면 그 뼈대로, 애니메이션이면 그 클립을 처음부터 튼다. 3D 프로젝트가 아니면 열리지 않는다(두 번 누르기는 OS 로 넘기고, 우클릭 항목은 까닭과 함께 회색).
  미리보기에는 애니메이터 오브젝트 하나(`skeletonId` 는 고른 뼈대, 클립 목록은 모델의 애니메이션 전부)와 메시마다 자식 하나를 세운다 - 메시는 노드 자리 없이 원점이다(노드 트리째 놓기는 `.jobject` 계약 뒤).
  왼쪽은 뼈대 트리(부모 먼저, 고르면 미리보기에서 노랗게)와 애니메이션 목록, 가운데는 미리보기(오른쪽 단추 돌기·가운데 단추 옮기기·휠 줌 - 캔버스 뷰와 같은 손맛, 바닥 격자는 모델 크기로 칸을 정한다, 뼈는 관절 점과 선으로 그림 위에 덧그리고 관절을 누르면 그 뼈를 골라 트리를 펼친다),
  아래는 재생·일시정지·반복·속도·시간 막대(끌면 멈추고 그 시간으로, `Animation3DSystem::SetLayerTime`). 한 번 재생은 끝에 서고 재생을 다시 누르면 처음부터다. 처음 열면(메시가 다 읽힌 뒤) 모델에 맞춘다. 하위 에셋 목록은 레지스트리가 바뀌어도 같은 아이디면 미리보기를 다시 세우지 않는다.
  분할 손잡이가 남은 높이를 다 잡아 타임라인을 창 밖으로 밀어낸 것을 스크린숏으로 보고 본문을 높이가 정해진 칸으로 감쌌다. 로컬라이징 키 열일곱(`model_editor.*`·`assets.open_in_model_editor`).
  시험: `EditorApplication` 의 `TestTheModelEditorPreviewsAndPlays`(실제 에디터에서 뼈대로 열기·모델로 다시 열면 같은 창·뼈 트리·미리보기 캔버스의 오브젝트 둘과 열린 캔버스는 그대로·끌기 0.5 초의 자세·멈춤·재생·한 번 재생의 끝과 다시 재생·관절 누르기로 뼈 고르기·
  캔버스 뷰의 편집 카메라가 그대로·창을 닫으면 미리보기도 사라짐, 스크린숏으로 트리·강조한 뼈·타임라인을 봤다). 뮤테이션 셋(미리보기가 편집 카메라를 기록·끌기의 시간 놓기를 뺌·미리보기 시간을 흘리지 않음)이 모두 시험에 걸렸다.
  남은 것: 3b 클립 설정(이름·구간·반복·이벤트를 메타에)과 창의 커맨드 스택, 3c 소켓(창 안 목록·기즈모로 끌기·캔버스 뷰 표시), 3d 레이어 뼈 마스크 편집. 뼈대가 여럿인 모델의 뼈대 고르기는 브라우저에서 그 뼈대를 여는 것뿐이다. 메시의 노드 자리(스킨이 아닌 메시가 여럿인 모델은 겹쳐 보인다).

- **D-460. 스켈레탈 2: 소켓과 뼈에 붙이기. 소켓은 모델 메타의 뼈대·메시 항목에 뼈 이름으로 적고, `BoneAttachment3D` 가 가장 가까운 조상 애니메이터의 소켓을 따르며, 스크립트는 `Animation3DService` 로 소켓 자리를 읽는다.** (2026-11-25, 사용자: "2단계 진행")
  Updates: D-451 (소켓의 저장 모양), D-453 (붙이기 컴포넌트의 이름과 실제 동작), D-457 (애니메이터 시스템이 소켓을 푼다).
  사용자에게 물어 정한 것(2026-11-25): 컴포넌트 이름은 `BoneAttachment3D`(가칭 그대로), 모델 에디터 전에 소켓은 **에셋 인스펙터**에서 만든다, 스크립트의 `GetSocketTransform` 은 **새 서비스 `Animation3DService`** 로 둔다.
  (1) **자료**: `ModelSocket`(이름·뼈 이름·위치·회전·크기)이 모델 `.jmeta` 의 하위 항목 `Sockets` 목록이다. `Skeleton/…` 항목의 것은 그 뼈대를 쓰는 모든 메시의 소켓, `Mesh/…` 항목의 것은 그 메시만의 소켓이다.
  다른 종류의 항목에 있으면 읽기·쓰기 모두 실패다(조용히 버리지 않는다). 빈 목록은 적지 않는다. 뼈는 **이름**으로 적어 다시 가져와 뼈 차례가 바뀌어도 살고, 모델을 다시 읽어도(`RefreshModelSubAssets`) 같은 키의 소켓은 옮겨진다.
  에셋 시스템이 뼈대·메시를 실을 때 메타의 제 항목에서 소켓을 읽어 `SkeletonData::sockets`·`MeshData::sockets` 에 둔다. 메타를 고치면 제자리 재로드로 `dataGeneration` 이 오른다.
  (2) **풀기**(`Animation3DSystem::ResolveSocket`): 이름을 뼈대 소켓 → 그 애니메이터를 따르는 메시(애니메이터 오브젝트와 자식, 제 애니메이터를 든 자식 아래는 빼고)의 소켓 → 뼈 이름(오프셋 없음) 차례로 찾는다.
  소켓의 뼈가 뼈대에 없으면 그 소켓은 없는 것이다(경고). 월드 자리(`ComputeSocketWorld`)는 애니메이터 오브젝트의 월드 x 뼈의 모델 행렬(나눠 낸 위치·회전·크기) x 소켓 오프셋이고, 겹치는 규칙은 `Transform3D` 월드 캐시와 같다(전단은 잃는다).
  행렬을 나누는 `DecomposeTransformMatrix3D` 와 분해된 값을 겹치는 `ComposeTransform3D` 를 `Math3DMatrix.h` 에 두었다.
  (3) **붙이기**: `Component::BoneAttachment3D`(갈래 `Animation`, 한 오브젝트에 하나) - 필드는 `socket`(`TextId`, 글자는 호스트 `TextStore`) 하나다. `BoneAttachment3DSystem`(실행 순서 360, 자세 350 뒤·렌더 400 앞)이
  가장 가까운 **조상**(자기는 아니다)의 켜진 애니메이터를 찾아 소켓 자리 x 제 `Transform3D` 로컬 값(소켓에서의 덧 오프셋)을 그 오브젝트의 월드 캐시에 쓰고 자식에게 내린다(`Transform3DSystem::PropagateChildren`).
  이름은 칸의 판번호나 **소켓 출처의 판**(`GetSocketSourceRevision` - 뼈대 핸들·세대와 따르는 메시의 핸들·세대·수를 섞은 정수)이 바뀔 때만 다시 푼다 - 프레임마다 이름을 견주지 않는다. 찾지 못하거나 애니메이터가 없으면 보통 트랜스폼대로 둔다.
  에디터에서도(재생 전) 붙인 오브젝트가 소켓 자리에 선다. 물리(200)는 그 앞이라 붙은 콜라이더는 한 프레임 늦게 따른다.
  (4) **스크립트**: 핸들 `Handle::BoneAttachment3D::SetSocket(const char*)`. 서비스 `GetFramework3DServices().Animation3D` 의 `FindSocket(animator, name)` 이 이름을 번호로 한 번 풀고(없으면 -1, 자세가 서기 전이면 번호를 주고 나중에 푼다),
  `GetSocketTransform(animator, number, position, rotation, scale)` 이 그 월드 자리를 읽는다(스크립트가 자세 셈 앞이라 지난 프레임의 자세). 뼈대·소켓이 다시 읽히면 같은 이름으로 다시 푼다.
  서비스는 시스템 컨텍스트의 새 슬롯 `IAnimation3DSystem` 을 거친다 - `Framework3DSystemContextAbiVersion` 2 → 3, `Framework3DServiceContextAbiVersion` 5 → 6. 스크립트 필드 타입에 `BoneAttachment3D` 가 섰다(3D 만).
  (5) **에디터**: 브라우저에서 모델의 Skeleton·Mesh 하위 에셋을 고르면 인스펙터의 `소켓` 절이 그 항목의 소켓 목록이다(뼈대·메시마다 안내 한 줄). `bone` 칸은 그 뼈대의 뼈 이름 드롭다운이고(인스펙터가 고른 하위 에셋을 실어 들고 있다가
  다른 것을 고르면 놓는다, 디코드 전에는 글자 칸), 편집은 메타 전체를 쓰는 커맨드 하나다. 이를 위해 인스펙터의 목록 위젯이 **에셋 편집본 안의 목록**도 다룬다 - 추가·삭제·옮기기·원소 편집을 편집본 배열에 곧장 적용하고 메타 커맨드 하나로 남긴다.
  `BoneAttachment3D` 의 `socket` 칸은 조상 애니메이터의 소켓·뼈 이름 드롭다운이고(`Animation3DSystem::CollectSocketNames`), 고를 이름이 없으면 글자 칸이다. 리플렉션 표로 지은 구조체의 목록 원소 이름에서 `JBro.` 접두어를 뗐다(`JBro.ModelSocket` 이 그대로 보였다).
  로컬라이징 키 넷(`inspector.sockets`·`inspector.skeleton_sockets_hint`·`inspector.mesh_sockets_hint`·`inspector.no_socket`).
  시험: `Animation3D` 의 `TestABoneAttachmentFollowsItsSocket`(메타 왕복·클립 항목 거절·다시 가져오기 보존·실을 때 읽기·뼈대 소켓·자식 따라가기·덧 오프셋·메시 소켓·뼈 이름·없는 뼈·핸들의 이름 바꾸기·애니메이션 따라가기와 회전·서비스·메타를 고친 재로드·애니메이터 없음·상태 치우기),
  `EditorApplication` 의 `TestTheEditorEditsSocketsAndAttaches`(실제 에디터에서 `항목 추가` 가 메타 커맨드 하나·되돌리기·뼈대 재로드·고를 이름 목록·에디터에서 소켓 자리에 섬, 스크린숏으로 펼친 소켓 원소의 `bone` 드롭다운과 `socket` 칸을 봤다).
  남은 것: 소켓을 캔버스 뷰에서 보이고 끌어 고치기(모델 에디터 단계), 뼈 덮어쓰기(IK, 2 차), 붙은 콜라이더의 한 프레임 늦음, 게임 패키지의 스킨·소켓 굽기(지금 쿡된 메시에는 스킨이 없다, D-456 의 남은 것).

- **D-459. 스켈레탈 1c: 스크립트의 `Animator3D` 핸들과 인스펙터. 클립은 애니메이터의 목록이고 스크립트는 번호로 고른다. 명령은 컴포넌트에 쌓이고 다음 갱신이 처리한다.** (2026-11-23, 사용자: "1c 진행")
  Updates: D-457 (컴포넌트 필드 `clipId`/`clip` → 목록 `animationClipIds`/`animationClips` 와 `startClip`, 시스템 레이어에 클립 번호).
  (1) **필드**: `animationClipIds`(`Array<AssetId>`)·`animationClips`(해석된 핸들, 숨김)·`startClip`(레이어 0 이 시작할 때 재생할 번호, -1 이면 없음). 이름이 `clipIds` 가 아닌 까닭: 인스펙터는
  필드 이름으로 에셋 타입을 고르는데(`AssetTypeRules::TypeOfIdFieldName`) `clip` 은 소리(Audio)의 별명이다. 목록 원소는 `animationClipId` 로 읽혀 AnimationClip 만 고른다.
  1a 의 `clipId` 는 푸시 전이라 옮길 파일이 없다.
  (2) **명령**: 컴포넌트에 고정 칸 16 개(`Play`·`CrossFade`·`Stop`·`SetWeight`·`SetAdditive`·`SetMask`)를 쌓고, `Animation3DSystem` 이 같은 프레임의 다음 갱신(실행 순서 350, 스크립트 뒤)에 처리하고 비운다 -
  캐릭터 컨트롤러의 `Move` 와 같은 꼴이다. 넘치거나 레이어가 4 이상이면 거짓이다. 마스크의 뼈 이름은 DLL 경계를 넘으므로 고정 64 바이트 글자이고(63 바이트 넘으면 거짓), 시스템이 명령마다 한 번 번호로 푼다.
  목록에 없는 클립 번호는 무시하고 하던 것을 이어 간다.
  (3) **돌려 적기**: 시스템이 셈한 뒤 레이어마다 시간(감은 값)·재생 중·클립 번호를 컴포넌트에 적는다. 한 번 재생은 끝을 지나면 재생 중이 아니다.
  (4) **핸들**: `JBro::Handle::Animator3D`(24 B) - `Play`·`CrossFade`·`Stop`·`SetLayerWeight`·`SetLayerAdditive`·`SetLayerMask(layer, const char*, depth)`·`GetLayerTime`·`IsPlaying`·`GetLayerClip`·`GetSpeed`/`SetSpeed`.
  3D 스크립트 프렐류드에 들고, 스크립트 필드 타입(`ScriptProject` 의 `FieldType::Animator3D`, 3D 만)으로 고를 수 있다.
  시험: `Animation3D` 에 명령(쌓기·레이어 4 거절·긴 뼈 이름 거절·다음 갱신의 재생과 멈춤과 돌려 적기·Spine 마스크 레이어 2·없는 번호 무시·한 번 재생의 끝),
  `EditorApplication` 의 `TestTheAnimatorInspectorListsClips`(스크린숏으로 클립 목록 칸에 `rig.gltf / Wave` 가 보이고 핸들 칸이 숨은 것을 봤다), `AssetRegistry` 의 필드 이름 규칙.
  빌드: Debug(오류 0). 시험: Animation3D·MeshPixel·AssetSystem·Framework3DSystem·ScriptApiPrelude·ScriptApiCatalog·BuiltinComponentProperty·ComponentMenuTable·EditorLocalization·ScriptProject·ScriptBuild·UserScenario 통과(관련 묶음, 전체 시험은 푸시 전).
  남은 것: 인스펙터의 레이어 편집(모델 에디터 단계), 클립을 이름으로 고르는 길(지금은 번호뿐), 화면 밖 건너뛰기, 워커 포즈(skeletal-plan §4).

- **D-458. 스켈레탈 1b: 정점 셰이더 스키닝. 스킨 메시는 뼈 번호·가중치의 둘째 정점 흐름을 들고, 뼈 행렬은 프레임마다 한 번 올린 묶음을 각 프로그램이 픽셀 단계의 블록 다음 자리에서 읽는다.** (2026-11-23, 사용자: "1b 진행")
  Updates: D-456 (skeletal-plan §3.4 의 7 - 뼈 번호는 정수를 든 실수 넷, RHI 에 정수 정점 형식이 없다), D-457 (메시는 애니메이터 행렬로 그린다).
  (1) **렌더러**: `MeshSkinVertex`(뼈 넷·가중치 넷, 32 B), `RegisterSkinnedMesh`(스킨 흐름 버퍼, 뼈 번호가 256 을 넘으면 거절), `SubmitSkinPalette`(스키닝 행렬의 위 세 행을 프레임 슬롯의
  상수 버퍼 `maxSkinPalettes`(128) 칸 가운데 하나에 쓰고 번호를 준다 - 셰이더 블록이 뼈 256 개를 선언하므로 칸은 늘 12 KiB 를 통째로 묶는다), `MeshSubmit::skinPalette`,
  `GetFrameSerial`. 스킨 항목은 인스턴스 묶음에 들지 않는다. 장면 파이프라인에 스킨 쌍둥이 여덟과 그림자 하나가 늘었다.
  (2) **셰이더**: `BuiltinMesh.hlsl` 의 스킨 입구 셋이 뼈 넷의 가중 합을 메시 좌표에서 하고 보통 정점 단계(`VSMain`)에 넘긴다. 뼈 블록은 프로그램마다 **픽셀 단계가 선언한 블록 다음 자리**다 -
  `Standard` b5, `Unlit` b2, 그림자 b1. 처음에는 `Unlit` 도 b5 로 두고 b2..b4 를 빈 채 묶었는데, 셰이더 표 시험의 "a program declares no slot its shaders never read" 가 막아 자리를 갈랐다.
  (3) **프레임워크**: 메시 라이브러리가 `MeshData::skin` 이 있으면 스킨 메시로 올리고, 렌더 시스템이 스킨 메시면 자기나 가장 가까운 조상의 `Animator3D` 행렬(`Animation3DSystem::FindSkinMatrices`)을
  들려 자리를 그 애니메이터 오브젝트의 것으로 한다. 브리지가 렌더러 프레임마다 항목의 뼈 묶음을 한 번 올리고(렌더 월드의 표), 뷰·레이어가 같은 번호를 쓴다.
  시험: `MeshPixel` 의 `TestASkinnedMeshFollowsItsAnimator`(세 백엔드, 검증 레이어 켬 - 쉬는 자세와 클립 끝 자세의 덮인 자리, 그림자를 드리우는 방향광으로 스킨 그림자 파이프라인,
  `Unlit` 재질). 시험 기대값: 렌더러 계약의 파이프라인 수 27 → 36, 셰이더 프로그램 수 30 → 33. 뮤테이션: 브리지가 뼈 묶음 번호를 넘기지 않으면
  "at the clip's end the quad is drawn where the bones moved it" 가 죽는다.
  빌드: Debug(오류 0). 시험: RendererContract·BuiltinShader·MeshPixel·Animation3D·Framework3DSystem·AssetSystem·PostProcessPixel·UserScenario 통과(관련 묶음, 전체 시험은 푸시 전).
  남은 것: 1c 스크립트 핸들·인스펙터, 셰이더 머티리얼의 스킨, 스킨 메시의 경계(점광 면 걸러 내기), 화면 밖 건너뛰기, 워커 포즈(skeletal-plan §4).

- **D-457. 스켈레탈 1a: `Animator3D` 와 자세 셈·애니메이터 시스템. 스킨 메시는 실릴 때 제 뼈대를 잡고, 애니메이터는 비었으면 그것을 쓴다.** (2026-11-23, 사용자: "1단계로")
  Updates: D-453 (컴포넌트·레이어·마스크의 실제 모양), D-456 (`MeshData::skeletonAsset`).
  (1) **컴포넌트**: `Component::Animator3D` - `skeletonId`/`skeleton`, `clipId`/`clip`(레이어 0 의 시작 클립), `playOnStart`, `loop`, `speed`. 새 갈래 `Animation`(로컬라이징 키 둘), 한 오브젝트에 하나.
  레이어 1 이상과 마스크는 저장되지 않고 스크립트가 건다 - 인스펙터의 레이어 편집은 모델 에디터 단계다.
  (2) **자세 셈**(`Framework3DSystem/Animation/AnimationPose`): 렌더러도 캔버스도 모르는 함수들이고 프레임 경로라 할당하지 않는다(트랙 묶기·마스크 짓기만 묶을 때 잡는다).
  (3) **시스템**(`Animation3DSystem`, 실행 순서 350): 애니메이터마다 상태(레이어 4 칸·자세·뼈 행렬·스키닝 행렬)를 들고, 처음 만나거나 뼈대가 바뀔 때만 배열을 잡는다.
  덮어쓰기 레이어는 지금 자세에서 시작해 트랙이 닿는 뼈만 바꾸고(클립에 없는 뼈는 아래 레이어 것), 레이어 0 은 가중치를 보지 않는 바탕, 더하기는 쉬는 자세 기준의 차다.
  시간은 시뮬레이션이 돌 때만 흐른다(멈추면 델타 0). 사라진 애니메이터의 상태는 그 프레임 끝에 치운다.
  (4) **뼈대 찾기**: 애니메이터의 뼈대가 비면 이 오브젝트·자식의 `MeshRenderer3D` 메시가 잡은 뼈대다. 그러려고 에셋 시스템이 스킨 메시를 실을 때 그 뼈대를 함께 잡고
  메시가 내려가거나 다시 읽히면 놓는다(`MeshData::skeletonAsset`) - 프레임 경로에서 `Load` 를 부르지 않는다.
  시험: 새 묶음 `Animation3D` - 쉬는 자세의 스키닝 행렬이 단위 행렬, 반쯤의 회전 45 도, STEP 의 앞 키, 끝 자세에서 Spine 의 정점이 관절을 돌고 Hip 과 함께 오름, 시간 맞추기·마스크(깊이)·
  섞기·더하기, 시스템(자식 메시의 뼈대·시작 클립·끝 자세 유지·레이어 1 의 마스크·없는 뼈 거절·크로스페이드·지운 애니메이터의 상태 치우기).
  뮤테이션: 마스크를 무시하면 "an override layer moves only the masked bones by its weight" 가 죽는다.
  빌드: Debug(오류 0). 시험: Animation3D·AssetSystem·Framework3DSystem·EditorLocalization·CanvasFile·BuiltinComponentProperty·ComponentMenuTable·PropertyRegistry·ReflectedYaml·
  ScriptApiCatalog·UserScenario 통과(관련 묶음, 전체 시험은 푸시 전). 새 공개 헤더 셋의 자기포함 단위를 더했다.
  찾은 것(이번 일과 무관, 손대지 않음): 자기포함 단위 생성기를 돌리면 뷰포트 헤더 넷(`Canvas/CanvasViewportSystem.h`·`Canvas/Viewport.h`·`Runtime/IViewportSystem.h`·
  `Runtime/ViewportService.h`)의 단위가 새로 생긴다 - D-438 때 생성기를 다시 돌리지 않은 것으로 보인다. Windows PowerShell 5 로 생성기를 돌리면 쓰기 전에 지운 뒤 멈춰 모든 단위가 지워진다(pwsh 로 돌려야 한다).
  남은 것: 1b 렌더러의 정점 셰이더 스키닝, 1c 스크립트 핸들과 인스펙터(skeletal-plan §4).

- **D-456. 스켈레탈 0 단계(glTF): 모델의 하위 에셋 `Skeleton`·`AnimationClip`, 메시의 정점마다 뼈 넷과 가중치. 나머지 기술 기본값(skeletal-plan §3.4)을 확정한다.** (2026-11-23,
  사용자: 남은 것은 기술 기본값이라 권고대로 확정하고 진행한다는 말에 "시작해")
  Updates: D-453 (§3.4 를 확정으로), D-391 (모델의 하위 에셋 종류에 뼈대·애니메이션을 더한다), D-455 (미룬 디코드가 뼈대·클립도 같은 모델 작업으로 채운다).
  (1) **디코더**(`ModelDecoder`): glTF 스킨마다 뼈대 하나 - 뼈는 부모가 앞에 오게 다시 늘어놓고 메시의 조인트 번호를 그 차례로 옮긴다. 뼈 사이의 뼈가 아닌 노드는 접은 상대 자세로,
  뿌리 뼈의 부모 노드(`Armature`)는 `rootParent` 행렬로 든다. 역바인드는 엔진 행렬(`values[row * 4 + column]`)로 옮긴다. 정점은 `JOINTS_0`·`WEIGHTS_0` 넷을 합 1 로 다시 나누고,
  합치기가 가중치까지 견준다. 애니메이션은 뼈 이름 트랙(위치·회전·크기, LINEAR·STEP - CUBICSPLINE 은 값 키만). 임포트 배율이 위치·역바인드·뿌리 부모·위치 트랙에 함께 걸린다.
  (2) **에셋**: 새 타입 `Skeleton`·`AnimationClip`(타입 이름표·메타의 하위 키), 하위 목록이 메시·재질·내장 그림 뒤에 뼈대·클립을 더한다. `MeshData` 에 `skin`·`skeleton`(같은 모델의 하위 Skeleton 아이디),
  에셋 시스템에 `SkeletonData`·`AnimationClipData` 풀(동기 로드·재로드·내리기·미룬 디코드). 에디터 브라우저 아이콘은 있던 글리프(오브젝트·재생)다 - 글꼴의 글리프 이름을 맞춰 볼 도구가 없었다.
  (3) **찾은 것**: 메타의 하위 키 검사(`SplitSubAssetKey`)가 메시·재질·그림만 받아, 뼈대가 든 모델의 메타가 "읽히지 않는 메타" 로 떨어지고 모델 자체가 등록되지 않았다 - 두 종류를 더했다.
  시험: `ModelDecoder` 의 `TestAGltfSkinDecodesIntoSkeletonAndClip`(시험 모델 `TestModels::SkinnedGltf` - 일부러 거꾸로 적은 조인트·정규화 안 된 가중치·Armature 부모·STEP 위치 트랙, 배율 2),
  `AssetSystem` 의 `TestSkeletonsAndClipsLoadFromTheModel`(하위 레코드·메시의 스킨과 뼈대 아이디·동기와 미룬 디코드). 뮤테이션: 가중치를 다시 나누지 않으면
  "the shared vertex hangs half on Spine and half on Hip, its weights normalized from 2 and 2" 가 죽는다.
  빌드: Debug(오류 0). 시험: ModelDecoder·AssetSystem·AssetRegistry·Package·CanvasFile·EditorLocalization·UserScenario 통과(관련 묶음, 전체 시험은 푸시 전).
  남은 것(0 단계): FBX 의 스킨·애니메이션, 게임 패키지에 굽기(스킨·뼈대·클립 블롭), 전용 아이콘 - skeletal-plan §4.

- **D-455. 에디터의 `Load` 는 무거운 디코드를 기다리지 않는다 - 그림 파일·모델의 메시와 재질·내장 그림·하늘 맵은 빈 자리를 곧장 주고 워커가 채운다.** (2026-11-23,
  사용자: "에디터는 블로킹이 되면 절대 안됨" 에 이어 모델 디코드까지 워커로 옮기는 D-391 변경을 묻자 "시작해")
  Updates: D-391 (모델의 하위 에셋도 워커로 디코드한다 - "모델을 읽어야 나와 워커로 보내지 않는다" 를 대체), D-111 (로드는 동기라는 계약에 미룬 자리를 더한다), D-236 (캔버스 로드의 세 단계는 그대로).
  (1) **에셋 시스템**: `SetDeferredDecode(true)` 면 `Load` 가 그 네 종류를 디코드하지 않고 자리를 잡아 핸들을 준다(`IsPending` 참, `Get*` 은 null). `TakeDeferredJobs` 가
  아직 내주지 않은 자리를 작업으로 묶는다 - **같은 모델의 메시·재질·내장 그림은 작업 하나**(모델을 한 번 디코드한다). `DecodeAssetFile` 이 하늘(`.hdr`)과 모델 전체(곁 파일 `.bin`·`.mtl`
  은 플랫폼으로 읽는다, MikkTSpace 탄젠트 포함)와 기다리는 내장 그림을 워커에서 푼다. `AdoptDecoded` 가 그 자리를 채우고 자료 세대를 올린다 - 그리는 쪽은 세대를 보고 다시 올린다.
  디코드한 모델은 들고 있어 같은 모델의 다음 메시·재질은 옮길 뿐이다. 그대로 동기인 것: 워커에서 못 읽는 소스(패키지), 빌드가 꺼내 둔 블롭, 이미 실린 같은 그림, 들고 있는 모델,
  `.jmat` 파일. 디코드 중에 다시 읽으라 하면(`ReloadInPlace`) 요청 번호가 올라 옛 결과는 버려지고, 프로젝트를 닫으면 묶음 번호가 올라 버려진다.
  스프라이트는 크기로 프레임을 지으므로 제 텍스처를 그 자리에서 채운다(`FinishPendingTextureNow` - 2D 는 캔버스를 열 때 이미 워커로 읽는다, D-236).
  (2) **호스트**: `SubmitDeferredAssetDecodes` 가 프레임 첫머리(태스크 `Update` 뒤)에 작업을 묶음 `task.load_assets` 로 제출하고, `WaitDeferredAssetDecodes` 가 에셋 시스템을 내리기 전에
  멈추게 하고 기다린다(태스크가 에셋 시스템과 바이트 출처를 가리킨다). `EngineConfig::deferAssetDecode` 는 에디터만 참이다 - 게임은 캔버스를 열 때 워커로 미리 읽는다(D-236).
  (3) **쓰는 쪽**: 메시·재질·스프라이트·셰이더 머티리얼 라이브러리와 콜라이더 메시는 null 을 "아직" 으로 보고 다음 프레임에 다시 본다. 고친 곳: 재질 라이브러리는 못 올린 칸의 그림 세대를
  두고 그림이 서면 다시 올린다, 셰이더 머티리얼은 기다리는 그림 때문에 프레임마다 다시 짓지 않는다, 환경 라이브러리는 하늘 파일이 디코드 중이면 앞 하늘을 그대로 그린다(D-449 와 같은 꼴),
  썸네일은 기다리는 그림을 실패로 기억하지 않고 참조를 들고 기다린다, 인스펙터의 모델 재질은 서면 다시 읽는다.
  시험: `AssetSystem` 의 `TestDeferredDecodeHandsOutSlotsAndFillsThem`(빈 자리·같은 자리·스프라이트의 즉시 채움·모델 둘과 하늘 하나의 작업·다른 스레드 디코드와 OBJ 의 `.mtl`·
  다시 읽기의 옛 결과 버림·들고 있는 모델·호스트 펌프·기다리기). 이 시험이 대기 중 `GetTexture` 가 빈 자료를 내주던 것을 잡았다. 에디터 시험의 썸네일 넷은 첫 프레임에 서지 않으므로
  설 때까지 돌린다(`WaitForThumbnail`).
  빌드: Debug(오류 0). 시험: 전체 131 묶음 가운데 112 묶음과 남은 19 묶음을 나눠 돌려 모두 통과(EditorLocalization 은 새 키 `task.load_assets` 를 에디터가 쓰게 고친 뒤 통과, 건너뜀 3 - 실제 오디오 장치·기존 엔진 프로젝트·기존 캔버스). 하늘 굽기 시험은 디코드와 굽기 동안 프레임 124 장, 가장 긴 프레임 0.037 초. 뮤테이션: 자리의 요청 번호 검사를 빼면 "the sky asked to read again drops the old result" 가 죽는다.

- **D-454. `.jlayer`·`.jobject` 에는 프리팹처럼 오버라이드가 있다. 단 이어받은 레이어는 무조건 이전 상태를 잇고, 받는 캔버스의 오버라이드는 그 레이어가 새로 만들어질 때만 걸린다.**
  (2026-11-23, 사용자: "프리팹처럼 오버라이드 기능이 있어야할듯. jlayer나 jobject들. 대신 jlayer는 이어서 받으면 무조건 이전 상태를 계승해. 새로운 상태의 레이어일 때만 오버라이드된게 적용되는 것.")
  Updates: D-452 (참조에 오버라이드를 더한다), D-453 (모델 놓기가 따를 `.jobject` 가 참조와 오버라이드다).
  예와 열린 것(캔버스 안에서 고칠 때·오버라이드의 단위·넘길지 고르는 표시·원본이 없을 때)은 layer-plan §3.1. `.jobject` 의 나머지 계약(형식·넣기·스폰)은 아직이다.

- **D-453. 스켈레탈: 뼈는 `Animator3D` 안 포즈 배열, 상하체 분리는 레이어와 뼈 마스크(런타임은 1 단계부터), 붙이기는 소켓을 따르는 새 컴포넌트, 그리기는 `MeshRenderer3D` 가 `Animator3D` 포즈를 따른다.**
  (2026-11-23, 사용자: 항목마다 "권고안대로"·"권고대로" - 새 컴포넌트 `Animator3D` 와 붙이기 컴포넌트를 들이는 확인을 포함한다)
  Updates: D-450, D-451 (skeletal-plan §3.3 으로 옮겨 적었다).
  상용 엔진: Unity 는 뼈가 Transform 이지만 걷는 옵션이 있고 Animator 레이어·Avatar Mask 로 상하체를 가른다, Unreal 은 컴포넌트 안 포즈·소켓·Layered blend per bone·Leader Pose,
  Godot 은 `Skeleton3D` 안 뼈 배열·`BoneAttachment3D`·Blend 필터. 모델 놓기(노드 트리째)는 정하지 않았다 - 사용자의 `.jobject` 에셋 계약을 따른다(D-452 가 레이어 에셋을 참조로 바로잡은 것과 같은 자리).
  세부(필드·순서·버린 대안)는 skeletal-plan §3.3.

- **D-452. 에셋이 된 레이어(`.jlayer`)는 고유하고 캔버스는 그것을 참조한다. 캔버스를 바꿀 때 둘 다 가진 레이어는 다시 만들지 않고 살아 있는 것을 넘긴다. 복사·붙여넣기만 복사다.**
  (2026-11-23, 사용자: "A->B 캔버스로 넘어갔어. A랑B에는 UI 공용 레이어가 있어. 그럼 이거 레이어 다시 초기화하고 만들거야?", "계약 그렇게 적어")
  Obsoletes: D-287 의 "원본 에셋은 정체 표시일 뿐 내용의 연결이 아니다"·"같은 에셋을 두 번 넣어도 된다". Updates: D-287 (저장·넣기의 화면과 같은 함수로 쓰고 읽기는 그대로).
  D-287 은 기존 엔진의 동작(캔버스 파일에 레이어 사본을 적고 원본은 표시만)을 계약으로 옮겼고, 한 캔버스에 같은 에셋을 두 번 넣지 못하는 것을 결함으로 보고 풀었다.
  그 레이어 에셋의 용도는 캔버스 전환의 이어받기다(기존 엔진 `CanvasSerializer.cpp` 의 `ResolveInheritedLayers`) - 같은 레이어여야 넘길 수 있고, 사본이면 한쪽만 고쳤을 때
  들어온 길에 따라 내용이 다르다. 스켈레탈 계획 중 `.jobject` 를 견주다 드러났다(설명 과정에서 용도를 늦게 짚었다).
  코드는 아직 복사다 - 바꾸는 일과 열린 것(캔버스 안에서 고칠 때·넘길지 고르는 표시·원본이 없을 때·실행 중 전환)은 layer-plan §3.1.

- **D-451. 뼈대는 모델의 하위 에셋이고, 다른 모델이 메타에서 그 뼈대를 가리켜 같이 쓴다. 소켓은 뼈대·메시 둘 다, 리타기팅은 휴머노이드 이름 맞추기 다음에 체인 리타기터다.** (2026-11-23,
  사용자: 뼈대 단위 권고에 "권고대로")
  Updates: D-450 (뼈대도 원본+메타를 따른다).
  같은 이름·계층이면 클립을 같이 쓴다(Unreal 의 호환 뼈대). 리타기팅 1 단계는 가져올 때 엔진 휴머노이드 프로필로 이름을 맞추는 것(Godot), 2 단계는 체인 리타기터(Unreal IK Rig).
  뼈대를 따로 파일(`.jskel`)로 떼는 Unreal 식은 공유가 분명하지만 D-450 의 원본+메타와 갈려 고르지 않았다. 세부와 열림은 skeletal-plan §3.2.

- **D-450. 스켈레탈·모델 에디터의 편집 결과는 원본 파일 + `.jmeta` 가 진실이고, 메시·웨이트를 고칠 때만 "꺼내기"로 엔진 형식 에셋을 만든다.** (2026-11-23,
  사용자: 상용 엔진 비교와 모델 에디터(에디터 안 전용 창 - 뼈대·소켓·클립, 리타기팅·뼈대 공유, 메시·웨이트 편집, 재질·LOD·콜라이더)를 감안한 권고에 "권고대로")
  Updates: D-391 (하위 에셋은 읽기 전용이라는 규칙을 메시·클립까지 넓히고, 고치려면 꺼낸다).
  클립 구간·이벤트·소켓·리타기팅 매핑·LOD·콜라이더 설정은 메타에 적고, 원본 FBX·glTF 를 고칠 수 없는 메시 편집과 웨이트 페인트만 꺼내기를 거친다. 재질 꺼내기(todo-3d 12 번)와 같은 규칙이다.
  Unreal 식(가져오면 엔진 형식이 늘 진실)은 원본과 두 벌이 되어 다시 가져오기 병합이 무겁고, Unity 식(원본만)은 메시 편집이 서지 않아 섞었다. 조사·출처·남은 갈림길은 skeletal-plan.md.

- **D-449. 하늘 맵은 워커에서 굽는다. 굽는 동안은 앞 하늘을 그대로 그리고(처음이면 하늘 없이), 다 구운 것은 그 뒤의 갱신이 렌더러 프레임 밖에서 올린다.** (2026-11-23,
  사용자: "에디터는 블로킹이 되면 절대 안됨. 워커로 옮겨")
  Updates: D-447 (굽기는 렌더러 프레임 밖에서 한 번 → 워커), D-448 ((2) 의 "워커·표본 수는 열림" 을 닫는다 - 표본은 그대로다).
  (1) **흐름**: `EnvironmentLibrary::Resolve` 가 새 하늘(에셋 핸들·자료 세대)을 보면 원본 rgb 를 떠서 태스크 관리자에 묶음 `Bake a sky map` 으로 넘기고 곧장 돌아온다.
  태스크는 제 사본으로 굽고(그사이 에셋이 다시 읽혀도 상관없다), `OnFinished`(메인 스레드)가 결과를 라이브러리에 둔다. 올리기(`Renderer::RegisterEnvironmentMap`)는 다음 `Resolve` 가 한다 - 렌더러 프레임 밖이라는 D-447 의 약속은 그대로다.
  굽는 동안은 앞 하늘을 그대로 그리고, 처음이면 하늘 없이 그린다. 하늘을 비우면 굽기를 멈추고 올린 것을 바로 내린다.
  (2) **멈추기**: 굽는 도중 하늘이 또 바뀌면 앞 굽기에 멈추라고 한다. `BuildEnvironmentMap` 이 `EnvironmentMapCancel` 을 받아 원본 줄이기 단계마다·미리 거르기 줄마다 보고 거짓으로 돌아온다.
  굽기마다 번호를 매겨 마지막 번호의 결과만 받는다 - 같은 하늘로 돌아와 새로 굽는 중에 옛 굽기가 늦게 끝나도 섞이지 않는다. `Shutdown` 은 멈추라고 한 뒤 끝나기를 기다린다.
  굽지 못한 하늘은 같은 하늘·같은 세대를 다시 굽지 않고 경고를 남긴다(전에는 코드상 실패하면 프레임마다 다시 구웠다 - 재 보지는 않았다). 태스크 관리자가 없으면(시험·워커 없는 빌드) 그 자리에서 굽는다.
  (3) **실측**(디버그, i9-9900K): 픽셀 시험의 1024 x 512 하늘 - 넘기기 1.8 ms, 굽기 2.0 초, 굽는 도중 내리기 53 ms. 에디터 시험의 512 x 256 노을 - 굽기 1.94 초 동안 프레임 114 장을 그렸고
  가장 긴 프레임이 0.036 초다. 같은 시험에서 프레임워크가 태스크 관리자를 넘기지 않게 하면(옛 동작) 굽는 동안 그린 프레임 0 장, 가장 긴 프레임 1.90 초다.
  3D 캔버스의 셋째 프레임은 하늘을 고르기 전에도 0.43 초 걸린다(임시 계측으로 봤다, 하늘과 무관) - 원인은 보지 않았고 열림이다(lighting3d-plan §6.2).
  (4) **남은 것**: `.hdr` 디코드는 여전히 에셋 로드(메인 스레드)다 - 4096 x 2048 에서 1.05 초(D-448). 게임도 같은 길이라 시작 뒤 굽기가 끝날 때까지(디버그 2 초 남짓) 하늘 없이 그린다.
  시험: `MeshPixel` 의 `TestSkyBakesOnWorkers`(D3D12 - 넘기기·도중에 바꾸기·앞 하늘 유지·도중에 내리기·태스크 관리자 없이 그 자리에서), 에디터 `TestTheCanvasViewShowsTheSkyAndPointShadows`
  (굽는 동안 그린 프레임 수와 가장 긴 프레임, 스크린숏 `canvas_view_sky`·`canvas_view_sky_turned` 를 다시 찍어 봤다 - 하늘·거울 구의 반사·점광 그림자가 전과 같다).
  뮤테이션: 프레임워크가 태스크 관리자를 넘기지 않으면 "the editor keeps drawing frames while the sky map bakes" 가, `Shutdown` 이 멈추라고 하지 않으면 "shutting down stops the bake instead of waiting it out" 가 죽는다.
  Debug·Debug_Game2D·Debug_Game3D 빌드(오류·경고 0), 전체 `JBroTests` 131 묶음 통과(37.5 분, 실패 0, 건너뜀 3 - 실제 오디오 장치·기존 엔진 프로젝트·기존 캔버스, 기준 f280bc18 위의 작업 트리).

- **D-448. 하늘 회전은 오브젝트의 Y 축 회전과 같은 쪽으로 하늘을 돌린다(양수면 +X 가 -Z 쪽으로). D-447 은 반대로 돌았다.** (2026-11-23, 사용자: D-447 의 남은 것 "우선 1 ㄱㄱ")
  Updates: D-447 ((4) 의 하늘 회전 방향, lighting3d-plan §6.2 의 굽기 시간).
  (1) **찾은 것**: 방위마다 색이 다른 하늘(정면 -Z 빨강·+X 초록·-X 파랑)로 처음 픽셀을 보니 회전 90 에 정면이 파랑(-X)이었다. 엔진 쿼터니언은 오른손 좌표라 Y 축 90 도는 +X 를 -Z 로 보낸다 -
  인스펙터의 같은 "회전" 이 오브젝트와 하늘에서 반대로 돌던 것이다. `RotateIntoSky` 의 사인 부호를 바꿔 방향을 역회전으로 되돌린다(배경·확산·반사가 함께 쓴다). 저장된 캔버스의 값은 그대로라 D-447 로 0 이 아닌 회전을 저장한 캔버스는 하늘이 반대쪽으로 돌아 보인다.
  (2) **굽기 시간**(디버그, i9-9900K, 두 번): 굽기 1.9 초(256 x 128) ~ 4.1 초(4096 x 2048), 디코드 0.004 ~ 1.05 초. 앞서 "1 초 안팎" 은 추정이었고 더 길다. 그동안 에디터가 멈춘다 - 워커·표본 수는 열림(lighting3d-plan §6.2).
  임시 측정 코드는 커밋하지 않았다.
  (3) **에디터 화면**: 노을 `.hdr`(코드로 지은 512 x 256)·거울 구·그림자를 드리우는 점광을 둔 3D 캔버스 뷰를 찍어 봤다 - 하늘 배경, 구의 하늘·해 반사, 상자와 구 뒤 바닥의 점광 그림자, 회전 90 에서 해의 번짐이 배경과 반사에서 함께 옮겨 감.
  시험: `MeshPixel` 의 `TestSkyRotationTurnsTheSky`(세 백엔드), 에디터 `TestTheCanvasViewShowsTheSkyAndPointShadows`(하늘 맵 등록·바인딩, 스크린숏 둘). 고치기 전 코드에서 "a rotation of 90 brings the sky's +X (green) to -Z" 가 죽었고,
  확산의 법선 회전을 빼면 "at 90 the wall facing +Z takes the light of the sky's -X (blue)" 가 죽는다.
  Debug·Debug_Game2D·Debug_Game3D 빌드(오류·경고 0), 전체 `JBroTests` 131 묶음 통과(37.2 분, 실패 0, 건너뜀 3 - 실제 오디오 장치·기존 엔진 프로젝트·기존 캔버스, 기준 cd0ee552 위의 작업 트리).

- **D-447. 3D 환경 - 환경광·하늘·반사는 캔버스 설정이다. 출처는 색·그라디언트·하늘 맵(`.hdr`)이고, 하늘 맵은 SH 9 계수(확산)와 GGX 로 미리 거른 밉 체인(반사)으로 굽는다.** (2026-11-23,
  사용자: 상용 엔진과 견준 권고에 "권고안대로 확정하고 전부 진행" - D-440 의 8)
  Updates: D-407 (2.1 의 1: "하늘 상자가 오면 다시 본다" 를 닫는다 - `Ambient` 라이트는 남고 환경에 더해진다), D-402(표준 머티리얼의 바인딩 b4·t6·s1), D-391(에셋 종류에 `EnvironmentMap`).
  (1) **고른 자리**: Unity(Lighting 창의 Environment 설정)·Godot 4(`WorldEnvironment` 노드)·Unreal(Sky Light 컴포넌트)를 견주었다. 세 엔진 모두 환경광을 점광·스포트 같은 라이트 종류로 두지 않는다.
  캔버스가 최상위 실행 단위라 캔버스 하나에 환경 하나가 자연스럽고, 컴포넌트면 둘을 놓았을 때 이기는 규칙이 필요하다 - 캔버스 설정(Unity 꼴)을 골랐다. 편집은 D-438 의 캔버스 인스펙터다.
  (2) **자료**: `CanvasEnvironment` - 출처(`Color`·`Gradient`·`Sky`)·세 색·환경광 세기(0..8)·`skyId`·하늘 세기(0..8)·하늘 회전(도)·반사 세기(0..1). 기본은 검은 `Color` 에 하늘 없음이라 환경 전과 같은 그림이고,
  `.jcanvas` 는 기본이 아닐 때만 `Environment` 를 적는다(옛 파일과 글자까지 같다). 출처는 이름으로 적고 모르는 이름은 거절한다.
  (3) **하늘 맵**: `.hdr`(Radiance, 등장방형)이 새 에셋 종류 `EnvironmentMap` 이다(stb_image 의 HDR 디코더). 프레임워크의 `EnvironmentLibrary` 가 렌더러 프레임 밖에서 한 번 굽는다 - 256 x 128 밉 0(거울)과
  GGX 로 미리 거른 다섯 단계(거칠기 0.2 간격, 표본 64, 표본의 입체각에 맞는 원본 밉에서 읽기), SH 9 계수(조도 / π). 같은 에셋·같은 자료 세대면 다시 굽지 않는다. **RHI 는 그대로다** -
  큐브 대신 `RGBA16Float` 등장방형 2D 의 밉 체인이다(입력이 등장방형, 가로 반복으로 이음매 없음). 무한·NaN·음수 텍셀은 0 으로 굽는다.
  (4) **렌더러**: 표준 머티리얼이 b4(환경 블록)·t6(하늘 맵)·s1(가로 반복·세로 멈춤)로 읽는다. 확산 = 출처의 빛 x 기본색 x (1 - metallic) x 차폐, 반사 = 반사 방향의 빛(하늘 맵은 거칠기에 맞는 밉) x
  표 없는 split-sum BRDF(Karis 2014) x 차폐 x 반사 세기. `Ambient` 라이트의 옛 항은 그대로다. 하늘 배경은 `Camera3D::background`(`Color`·`Sky`, 새 필드)이고, `Sky` 면 브리지가 레이어 뷰 앞에
  하늘만 그리는 뷰를 연다(프로그램 `Sky`, 정점 번호 삼각형과 역 뷰-투영). 캔버스 뷰는 하늘 맵이 있으면 늘 하늘을 그린다.
  (5) **에디터**: 3D 캔버스 인스펙터의 `환경` 절(출처에 맞는 칸만)과 `SetCanvasEnvironmentCommand`(칸마다 합치기 열쇠), 에셋 브라우저의 하늘 맵 아이콘. 게임 빌드는 `skyId` 를 함께 싣는다.
  시험: 새 묶음 `Environment`(방향·자리 왕복, 고른 하늘의 SH·밉, 위만 밝은 하늘의 SH 1.0003·0.5000·0, 밝은 점의 번짐과 반대편 0, 쓰레기 텍셀, `.hdr` 디코드, `.jcanvas` 왕복),
  `MeshPixel` 의 `TestEnvironmentLightsMeshes`(세 백엔드: 색 환경광이 기대값과 0.002 안, 세기 2 배, 그라디언트는 하늘 색만, 하늘 확산은 하늘 세기 0.1 에서 sRGB 0.349 = 선형 0.1, 세기 0 은 검정,
  거울 금속은 반사로 파랑 0.988, 반사 0 은 검정, `Sky` 배경은 파랑 1, 하늘은 한 번만 굽고 종료 때 렌더러 텍스처 수가 처음과 같다), 에디터 `TestTheCanvasEnvironmentIsEditedIn3D`(커맨드·되돌리기·저장과 다시 열기, 스크린숏 `canvas_environment` 을 눈으로 봤다).
  만드는 동안 시험이 잡은 것: 거친 단계가 1 x 1 까지 내려간 원본 피라미드를 읽어 하늘 반대편으로 0.03 이 샜다(16 x 8 에서 멈춤), 하늘 맵 샘플러가 세로까지 돌아 바로 위를 읽을 때 땅(맨 아래 줄)이 섞였다(세로 멈춤).
  뮤테이션: SH 를 블록에 싣지 않으면 "the sky's diffuse light is the sky's own brightness", 하늘 뷰를 열지 않으면 "draws the sky map behind everything", 매 프레임 다시 구우면 "baked once" 가 죽는다.
  고정 수를 세는 시험 셋을 고쳤다: 빌트인 프로그램 29 → 30, 렌더러가 지우는 파이프라인 26 → 27, `Camera3D` 필드 8 → 9.
  Debug·Debug_Game2D·Debug_Game3D 빌드(오류·경고 0), 전체 `JBroTests` 131 묶음 통과(37.2 분, 실패 0, 건너뜀 3 - 실제 오디오 장치·기존 엔진 프로젝트·기존 캔버스, 기준 2128de5d 위의 작업 트리).
  남긴 것은 lighting3d-plan §6.2(하늘 회전의 픽셀 시험·셰이더 머티리얼과 `Unlit`·스크립트 서비스·반사 프로브·굽기의 워커·절차적 하늘).

- **D-446. 점광 그림자 - 큐브의 면 여섯을 같은 깊이 아틀라스에 2D 칸으로 넣는다. 아틀라스는 4096 x 4096, 아래 절반에 점광 넷 x 면 여섯(512 칸)이다.** (2026-11-22,
  사용자: 상용 엔진과 견준 권고에 "권고안대로 진행" - D-440 의 7 의 남은 것)
  Updates: D-445(아틀라스 크기·그림자 블록 b3 의 모양·`Light3D::castShadows` 가 받는 종류).
  (1) **고른 길**: 진짜 큐브맵(RHI 에 큐브·배열 텍스처를 세 백엔드로)·듀얼 패러볼로이드(패스 둘, 큰 삼각형이 일그러진다)·아틀라스 면 여섯을 견주었다.
  Unity URP 가 스포트·점광을 한 아틀라스에 두고 점광 하나를 여섯 칸으로 넣는다(공식 문서), Godot 4 는 Cube 가 느리고 좋으며 DualParaboloid 가 빠르고 낮다고 적는다.
  RHI 에 비교 샘플러가 없어 큐브맵이어도 PCF 를 손으로 해야 해 품질 이득이 작고, 아틀라스면 방향광·스포트와 같은 `Load` 3 x 3 PCF 를 그대로 쓴다.
  (2) **배치**: 위 절반은 그대로(캐스케이드 넷·스포트 넷, 1024 칸), 아래 절반은 512 칸이 한 줄에 여덟 - 점광 p 의 면 f 가 칸 p * 6 + f 다. 면 차례는 +X·-X·+Y·-Y·+Z·-Z.
  메모리는 32 MB 에서 64 MB(`D32Float`, 3D 그림자를 쓸 때만 만든다).
  (3) **면**: 시야각은 90 도에 반 칸(256 텍셀)에서 4 텍셀의 여유를 더한 것이다(약 90.9 도) - 셰이더가 가장 큰 축으로 면을 고르므로 고른 면에서 점은 늘 가장자리보다 4 텍셀 안쪽이고,
  3 x 3 PCF 가 칸 안의 실제 깊이를 읽는다. 먼 면은 `range`(없으면 100), 가까운 면 0.05, 바이어스와 법선 밀기(거리 x 칸 크기 x 1.5)는 스포트의 것이다.
  (4) **거르기**: `RegisterMesh` 가 메시의 경계 공(정점 상자의 가운데, 가장 먼 정점까지)을 재고, 묶음을 지을 때 인스턴스마다 그 공을 월드로 옮겨(반지름은 가장 긴 축의 크기만큼) 묶음의 상자에 모은다.
  점광의 면은 빛의 공(위치, `range`)과 겹치지 않는 묶음을 그리지 않는다. 면마다 원뿔 거르기는 하지 않았다.
  (5) **고른 수**: `Light3D` 의 `castShadows` 가 켜진 `Point` 를 뷰마다 넷까지(스포트와 같은 상한). 그림자 블록에 `points[24]`·`pointLight`·`pointTexel`·`pointStrength`.
  시험: `MeshPixel` 의 `TestShadowsFallBehindMeshes` 끝(세 백엔드, 디버그 레이어를 켜고도 한 번 돌렸다) - (0, 2.5, 0) 의 점광 아래 납작한 판, 바닥 x = 2.3·2.5·2.7(-Y 면·경계·+X 면)이 0 이고
  같은 x 의 z = 1.5 는 1, 짙기 0.5 는 0.87, 그림자를 끈 라이트는 밝다. 뮤테이션: 거르기가 모두 버리게 하거나 +X·-X 면의 차례를 바꾸면 "on both sides of the seam" 이 죽는다.
  Debug·Debug_Game2D·Debug_Game3D 빌드(오류·경고 0), 전체 `JBroTests` 130 묶음 통과(17.8 분, 실패 0, 건너뜀 3 - 실제 오디오 장치·기존 엔진 프로젝트·기존 캔버스, 기준 e8e3cbc8 위의 작업 트리).
  구운 SM5 메시 픽셀 셰이더가 크게 늘었다(fxc 가 점광 넷의 고르기를 펼친다) - 크기·속도는 재지 않았다.
  에디터 화면으로 점광 그림자를 직접 보지는 않았다. 남긴 것은 lighting3d-plan §5.2.

- **D-445. 3D 그림자 - 뷰마다 방향광 하나의 캐스케이드 넷과 스포트 넷까지를 한 장의 깊이 아틀라스에 그리고, 표준 머티리얼이 3x3 PCF 로 읽는다.** (2026-11-22,
  사용자: 설계 제안에 "ㅇㅇ" - D-440 의 7)
  Updates: D-407(라이트 컴포넌트의 칸), D-402(표준 머티리얼의 바인딩 b3·t5), D-326(색 첨부 없는 패스).
  (1) **칸**: `Light3D::castShadows`(기본 꺼짐, 새 3D 프로젝트의 시작 해는 켬)·`shadowStrength`, `MeshRenderer3D::castShadows`·`receiveShadows`(기본 켬). 렌더러의 `Light3DSubmit`·`MeshSubmit` 에 같은 칸, `CameraParams::shadowDistance`(50).
  (2) **아틀라스**: 4096 x 2048 `D32Float`(`DepthStencil | Sampled`), 칸 1024 - 왼쪽에 캐스케이드 넷, 오른쪽에 스포트 넷. 프레임 밖에서만 만든다(처음 바란 프레임은 그림자 없이).
  (3) **캐스케이드**: 고른 것·로그 0.75 섞음 나누기, 조각을 덮는 공에 맞춘 직교 투영, 칸 크기로 맞춘 중심, 라이트 쪽 50 더 물러섬. 스포트는 원뿔 + 0.05 라디안의 원근.
  (4) **그리기**: 깊이 전용 프로그램 `MeshShadow`(메시 정점 단계 + 빈 픽셀 단계), 양면, 칸마다 뷰포트. 묶음이 정렬 열쇠 46·47 비트(받지 않음·드리우지 않음)로 갈리고 메시 자리는 22 비트다. 반투명은 드리우지 않는다.
  (5) **읽기**: `Mesh` 프로그램이 b3 의 `ShadowConstants` 와 t5 의 아틀라스를 선언한다. 카메라 깊이로 캐스케이드를 고르고 법선 쪽으로 칸 1.5 개 밀어 3x3 PCF(`Load`, 비교 샘플러 없음), 깊이 바이어스 방향광 0.0005·스포트 0.00002.
  받지 않는 메시는 푸시 상수 w 에 2 를 더해 알린다(1 은 탄젠트).
  (6) **RHI**: 색 첨부가 없는 깊이 전용 파이프라인·렌더 패스를 세 백엔드가 받는다(깊이는 있어야 한다). 처음에 렌더러 초기화가 이 거절로 실패했다.
  시험: `MeshPixel` 의 `TestShadowsFallBehindMeshes`(세 백엔드) - 바닥 위 떠 있는 정육면체, 45 도 해: 빛 0.847·그림자 0, 짙기 0.5 는 0.62(선형으로 절반), 드리우지 않음·받지 않음·라이트가 드리우지 않음은 밝고,
  스포트가 같은 자리에 그림자(0)를 내고 옆은 0.86. 첫 프레임은 아틀라스가 없어 그림자가 없다. 뮤테이션: 메시의 `castShadows` 를 무시하면 "a mesh that does not cast leaves no shadow" 가 죽는다.
  남긴 것은 lighting3d-plan §5.2(점광, 레이어마다 다시 그림, 셰이더 머티리얼·Unlit·컷아웃, 캐스케이드 섞기와 끝 사라짐).
  고정 수를 세는 시험 셋을 고쳤다: `MeshRenderer3D` 필드 6 → 8, 렌더러가 지우는 파이프라인 25 → 26, 빌트인 프로그램 28 → 29. Debug·Debug_Game2D·Debug_Game3D 빌드,
  전체 `JBroTests` 130 묶음 통과(21.9 분, 실패 0, 건너뜀 3). 그 앞 실행에서 `Input` 의 실제 IME 취소 시험이 한 번 실패했다 - 같은 빌드로 다시 돌리면 통과하기도 해 흔들리는 시험으로 input-plan 에 적었다.
  에디터 화면으로 그림자를 직접 보지는 않았다(시나리오 L 의 라이트는 그림자 칸이 꺼진 기본값이다).

- **D-444. 파일에 탄젠트가 없는 모델 메시는 임포트가 MikkTSpace 로 탄젠트를 잰다 - 서드파티 `ThirdParty/mikktspace` 를 들인다.** (2026-11-21,
  사용자: "들여와" - D-440 의 5)
  Updates: D-392(모델 임포트의 남은 일), D-399 (5)(노멀맵은 파일에 탄젠트가 있는 메시만이던 것).
  (1) **들임**: `mmikk/MikkTSpace` 의 마지막 커밋 3e895b4 의 `mikktspace.c`·`.h`(zlib), ufbx 와 같은 C 정적 라이브러리 `mikktspace.vcxproj`. `JBroAsset` 만 include 하고 세 실행 파일이 링크한다(ThirdParty/README).
  (2) **언제**: 디코더의 `Finish` 가 법선을 정한 뒤·감김을 뒤집기 전에, 파일의 탄젠트를 쓸 수 없고(없거나 법선을 다시 계산함) UV 가 있으면 잰다. UV 가 없으면 탄젠트도 없다. 임포트 옵션은 두지 않았다.
  (3) **규약**: MikkTSpace 는 v 가 위로 느는 UV 를 기대해 v 를 뒤집어 넘긴다 - 바이탄젠트 cross(n, t) x w 가 그림의 위(노멀맵 +Y)다. glTF 파일의 탄젠트와 같은 규약이라 셰이더는 그대로다.
  시험: `ModelDecoder` - 탄젠트 없는 시험 사각형이 (1, 0, 0, +1). `MeshPixel` 의 `TestCalculatedTangentsBendTheNormalMap`(세 백엔드) - 바닥에 누운 사각형에 옆에서만 오는 빛, 노멀맵 (1, .5, .5) 는 +X 의 빛에 0.992·-X 에 0,
  (.5, 1, .5) 는 -Z 의 빛에 0.992·+Z 에 0. 뮤테이션: v 를 뒤집지 않으면 둘째가 반대로 서서 죽는다(실행기가 그 묶음에서 멈춰 디코더 값 검사가 같은 변이를 잡는지는 보지 못했다).
  Debug·Debug_Game2D·Debug_Game3D 빌드, 전체 `JBroTests` 130 묶음 통과(37.7 분, 실패 0, 건너뜀 3).

- **D-443. 표준 머티리얼에 반투명(`alpha: Blend`)과 양면(`doubleSided`)을 둔다 - 렌더러가 불투명을 먼저, 반투명은 먼 것부터 깊이를 쓰지 않고 그리며, 양면은 뒷면에서 법선을 뒤집는다.** (2026-11-21,
  사용자: "설계대로 시작" - D-440 의 6)
  Updates: D-399 (6)(반투명은 뒤라던 것), D-402(메시 파이프라인).
  (1) **자료**: `MaterialAlpha::Blend`, `MaterialDesc::doubleSided`(`.jmat` 의 키, 인스펙터의 칸 - 반사 표에서 저절로). 모델은 glTF 의 `alphaMode: BLEND`·`doubleSided` 를 읽는다(`ModelMaterial::alphaBlend`·`doubleSided`).
  예전 파일에 키가 없으면 한 면이다. 렌더러의 `MeshMaterialDesc` 에 `blend`·`doubleSided`.
  (2) **파이프라인**: 표준 머티리얼의 `Standard`·`Unlit` 마다 넷(불투명·반투명 x 한 면·양면). 반투명은 `BlendMode::Alpha` 이고 깊이를 보되 쓰지 않는다. 양면은 `CullMode::None`.
  (3) **차례**: `UploadMeshInstances` 의 64 비트 정렬 열쇠에서 반투명은 맨 위 비트가 서고 그 아래가 카메라에서 오브젝트 자리(월드 행렬의 이동)까지 거리 제곱을 뒤집은 값이라, 뷰 안에서 불투명 다음에 먼 것부터 온다.
  반투명은 하나씩 묶음이다. 레이어는 뷰마다라 레이어 차례가 먼저다. 머티리얼 칸은 15 비트가 되었다(48..62, 셰이더 머티리얼 표시는 0x4000) - 처음에 반투명 비트를 셰이더 머티리얼 표시(옛 0x8000)와
  같은 63 비트에 두어 셰이더 머티리얼 메시가 반투명으로 읽혔고, 전체 시험의 `PostProcessPixel`(머티리얼 판이 빌트인 회색으로 나옴)이 잡았다. 자리가 0x3FFF 를 넘는 머티리얼은 빌트인으로 그린다.
  (4) **셰이더**: `PSMain` 이 `SV_IsFrontFace` 로 뒷면에서 법선을 뒤집는다(한 면 재질은 뒷면을 버리므로 늘 앞면이다). 구운 것은 메시 픽셀 셰이더 셋(DXIL·DXBC·SPIR-V)만 바뀌었다.
  시험: `MeshPixel` 의 `TestTransparentAndDoubleSidedMaterials`(세 백엔드) - 초록·파랑(알파 0.5)·빨강(불투명) 평면을 일부러 그 차례로 만들어 가운데가 (0.25, 0.50, 0.25), 밑에서 보면 한 면은 버려져 검고
  양면 `Unlit` 은 희며, 위로 비추는 방향광 아래 양면 `Standard` 의 뒷면이 0.988 이다. `AssetSystem`(파일 왕복, 키 없는 예전 파일)·`ModelDecoder`(`BLEND`·`doubleSided`).
  뮤테이션: 반투명 정렬을 끄면 (1, 0, 0) 으로 죽고, 법선 뒤집기를 빼면 뒷면이 0 으로 죽는다. 남긴 것은 material-plan §4.
  `RendererContract` 의 셧다운 파이프라인 수는 19 에서 25 다(메시 2 → 8). Debug·Debug_Game2D·Debug_Game3D 빌드, 전체 `JBroTests` 130 묶음 통과(37.1 분, 실패 0, 건너뜀 3).
  재질 인스펙터 스크린숏(`material_inspector`)에 `doubleSided` 체크 칸이 `alphaCutoff` 아래에 선다.

- **D-442. 텍스처의 sRGB 뷰·밉 체인(D-440 의 4)은 재질 3 단계(D-402)에서 이미 섰다 - 남은 일 목록에서 닫고, 시험이 없던 `colorSpace: Linear` 를 시험에 더한다.** (2026-11-21,
  사용자: 2 단계 차례 "정리→반투명→탄젠트→그림자→환경광")
  Updates: D-440(2 단계의 차례), D-392(모델 임포트의 남은 일 하나를 닫는다).
  확인한 것: `MeshMaterialLibrary::AcquireTexture` 가 그림의 `colorSpace` 로 sRGB 를 고르고 `Auto` 면 칸의 기본(기본색·발광 sRGB, MR·노멀·차폐 선형)이다. `mipmaps` 면 `Renderer::RegisterTexture` 가
  밉 수를 크기에서 내고 `WriteTextureLevels` 가 단계마다 줄이며 sRGB 그림은 선형으로 풀어 평균한다.
  시험: `MeshPixel` 의 `TestMaterialsDrawTheirPicturesAndValues` 가 같은 회색 128 을 `colorSpace: Linear` 메타로 다시 둔 그림을 `Unlit` 로 그려 0.737(sRGB 로 싼 0.502)이 나오는 것을 세 백엔드에서 본다.
  뮤테이션: 그림의 `colorSpace` 를 무시하고 칸의 기본만 쓰면 0.502 가 나와 죽는다. sRGB 밉의 선형 평균은 시험 없이 코드로만 봤다.

- **D-441. 3D 캔버스 뷰의 고르기는 그린 메시를 광선으로 맞히고, 편집 카메라는 편집 화면이라고 표시한 뷰에서만 적으며, 바닥 격자는 엔진이 깊이로 가려 그린다.** (2026-11-21,
  사용자 보고 "3D 캔버스 뷰에서 오브젝트를 눌러도 골라지지 않는다", "조명 각도에 따라 큐브가 비쳐 그리드가 보인다", D-440 의 1 단계)
  Updates: D-140(편집 카메라의 기록 조건), D-410(라이트의 각 손잡이).
  (1) **고르기**: `CanvasViewPanel::HandlePicking3D` 가 편집 카메라의 광선(`GizmoModel::MakeRay`)을 메시 렌더러가 그리는 삼각형에 맞히고(Möller-Trumbore, 앞뒤 가리지 않음) 가장 가까운 것이 이긴다.
  메시의 점은 `FindRendererMeshSource`·`GatherColliderMesh`(메시 콜라이더와 같은 길)로 읽어 메시·세대가 바뀔 때만 다시 뜬다. 메시가 없는 오브젝트는 전처럼 자리 투영의 18 픽셀이고 메시의 몸보다 먼저 이긴다(2D 의 표시 D-298 과 같다).
  전에는 모든 오브젝트를 자리 투영으로만 골라 큐브의 면을 눌러도 골라지지 않았다.
  (2) **편집 카메라**: `Renderer` 는 제 타깃을 든 뷰 가운데 `CameraParams::editorView` 가 켜진 뷰만 `GetLastEditorViewCamera` 로 적는다. 2D·3D 의 편집 뷰 제출이 켠다.
  전에는 같은 프레임의 레이어 썸네일 뷰(게임 카메라)가 마지막에 적혀 편집 카메라를 덮었다 - 새 3D 프로젝트는 시작 카메라가 캔버스 뷰의 처음 궤도 자리라 돌리기 전에는 드러나지 않았다.
  (3) **화면 이동**: 3D 캔버스 뷰의 가운데 버튼 끌기는 바라보는 점을 카메라의 오른쪽·위 축으로 옮기고(바라보는 점의 깊이에서 한 픽셀만큼), 오른쪽 버튼은 전처럼 돈다. 전에는 어느 버튼이든 돌기만 했다.
  (4) **바닥 격자**: 에디터가 격자를 `DebugLine` 토막으로 지어 `EditorViewDesc::lines` 로 넘기고, `RenderBridge3D` 가 스크립트의 디버그 선과 같은 길로 맨 위 레이어 뷰에서 메시 뒤에 그린다.
  전에는 그림 위에 ImGui 선으로 덧그려 큐브 너머로 비쳐 보였다.
  (5) **스포트의 각 손잡이**: 마우스 광선을 끝 원의 평면에 맞혀 월드에서 잰다(`LightGizmo3DModel::DragAngleOnPlane`). 화면 셈은 내려다보는 스포트에서 두 배 거리로 끌어도 60 도가 65 도였다 -
  (2) 를 고치자 시나리오 L 이 그것을 잡았다(그동안은 썸네일의 게임 카메라로 재서 통과했다). `range` 손잡이는 아직 화면 셈이다(lighting3d-plan §4).
  검증: 시나리오 D 에 면 누르기(큐브를 네 배로 키워 가운데에서 40 픽셀)·빈 곳 누르기·회전 x 고리와 크기 x 손잡이 끌기와 되돌리기·격자 가림(큐브 한가운데 0 픽셀, 바닥 6958 픽셀)·
  가운데 버튼 100 픽셀 끌기 뒤 옛 가운데는 빈 곳이고 옮긴 자리가 큐브를 넣었다. `UserScenario` 통과. 뮤테이션: 광선 맞히기를 끄면 "clicking the middle of the view picks the cube" 가 죽는다.
  (2) 를 고치기 전에는 가운데 버튼 끌기 뒤 검사가 죽었다(옛 가운데에서 큐브가 골라졌다).
  Debug·Debug_Game2D·Debug_Game3D 빌드, 전체 `JBroTests` 130 묶음 통과(36.7 분, 실패 0, 건너뜀 3 - 실제 오디오 장치·기존 엔진 프로젝트·기존 캔버스, 기준 b9e9c05c 위의 작업 트리).

- **D-440. 3D 의 다음 순서 - D-388 의 열 항목을 마친 뒤 남은 3D 일을 여덟 단계로 매긴다.** (2026-11-21,
  사용자: "작업 순서를 작성해봐. 전부 리스트업으로", "그렇게 todo-3d에 적고 1단계 수행해")
  Updates: D-388(P0~P3 다음의 순서).
  차례는 쓰다 막히는 결함(3D 캔버스 뷰 고르기·큐브가 비쳐 보임·회전과 크기 손잡이 시험) → 게임처럼 보인다(sRGB·밉, 탄젠트와 노멀맵, 반투명·양면, 그림자, 환경광) →
  움직인다(스켈레탈, 노드 트리째 놓기, 오디오 원뿔) → 편집 다듬기 → 뷰포트·재질의 열림 → 규모·성능 → 렌더링 기반 → 3D JBroScript 다.
  서드파티를 들이는 것과 새 컴포넌트는 시작 전에 사용자에게 확인한다. 항목은 `todo-3d.md` 의 "다음 순서" 절이다.

- **D-439. 뷰포트 후속 - 사각형은 비율 + 픽셀, 레이어 목록은 월드와 화면을 따로 읽어 화면 레이어를 뷰포트에 묶고, 3D 도 렌더 텍스처에 그려 표준 머티리얼이 읽는다.** (2026-11-21, [viewport-plan.md](./viewport-plan.md) §7, 사용자 결정 네 갈림길 모두 추천안)
  Updates: D-438(레이어 목록의 뜻 - 화면 레이어는 이제 고른 뷰포트에 묶인다, 3D 렌더 텍스처 `[열림]` 을 닫음), D-362(렌더 텍스처 뷰의 제 대상 빼기가 3D 메시에도).
  (1) 사용자에게 물은 것: 픽셀 칸 모양(비율 + 픽셀 / 둘 중 하나), 뷰포트별 HUD(레이어 필터로 / 레이어에 뷰포트 칸 / 빼기), 스크립트 렌더 텍스처 인자(`AssetHandle` / `AssetId`), 3D 렌더 텍스처(재질 칸까지 / 그리기만 / 빼기) - 모두 첫째(추천)를 받았다.
  (2) 픽셀: `CanvasViewport::originPixels`·`sizePixels`, `ResolveViewportPixels` 하나로 2D·3D·화면 기준이 잰다. 파일 키는 0 이 아닐 때만 `OriginPixels`·`SizePixels`.
  (3) 레이어: 월드는 목록에 월드 레이어가 없으면 모두(없음은 `InvalidLayerId`), 화면은 든 것만 그 뷰포트의 사각형을 기준(`ScreenLayerFrame`)으로 그리고 앵커·누르기도 같다. 어느 뷰포트도 고르지 않은 화면 레이어는 전처럼 대상 전체.
  레이어를 지우면 뷰포트 목록에서도 빠지고(`Canvas::DestroyLayer`), 지우기·레이어 에셋 넣기 커맨드는 뷰포트 목록을 함께 뜬다. `.jlayer` 의 옛 2D 카메라 칸은 뷰포트로 더한다.
  (4) 스크립트: `ViewportService` 의 픽셀·`Get/SetRenderTexture(AssetHandle)`·`DrawsLayer`·`SetLayerDrawn`·`ResetLayers`. 런타임이 `JBroAssetTypes` 에 기대게 됐다(Tier S → Tier S, 공개 헤더는 앞 선언만).
  `JBroCanvas`·`JBroNetworkSystem` 이 `JBroAssetTypes` 를 선언한다(뷰포트가 핸들을 든다). `SystemContextAbiVersion` 10 → 11 - 옛 스크립트 DLL 은 다시 빌드해야 한다. 2D API 표에 `ViewportService`·전역 `Viewports`.
  (5) 3D: 렌더 텍스처 뷰를 화면 뷰보다 먼저 그린다. 표준 머티리얼의 그림 칸이 `.jrt` 를 받아 그 렌더 타깃을 읽고(`MeshMaterialLibrary::AcquireRenderTarget`), 렌더 텍스처 뷰는 제 대상을 읽는 재질의 메시를 그리지 않는다.
  (6) 에디터: 인스펙터에 `위치(픽셀)`·`크기(픽셀)`, 레이어 칸을 `월드 레이어`·`화면 레이어` 둘로(개수 제한 없는 `LayerListField`), 그림 칸이 렌더 텍스처도 고른다. 3D 렌더 텍스처 경고와 그 문구 키를 지웠다.
  확인과 뮤테이션은 viewport-plan §7 끝 - 전체 `JBroTests` 130 묶음이 지났다(`22bc22c6`, 2026-11-21). 남은 `[열림]` 은 §6.

- **D-438. 카메라 고르기·화면 배치는 캔버스의 뷰포트 목록이다 - 카메라는 눈만 든다. 2D·3D 같고, 3D 도 여러 뷰다.** (2026-11-21, [viewport-plan.md](./viewport-plan.md), 사용자 결정 "뷰포트 목록으로")
  Updates: D-187(`primary` 없으면 첫 활성 카메라 → 뷰포트의 자동), D-359(카메라의 `viewportOrigin`·`viewportSize`·`depth` → 뷰포트, 차례는 목록 차례), D-362(카메라의 `clearViewport`·`renderTextureId` → 뷰포트).
  (1) 까닭: 3D 는 `primary` 를 켠 카메라가 없으면 아무것도 그리지 않았다(카메라를 붙여도 기본값이 꺼짐). `primary` 는 2026-09-02 첫 골격 커밋부터 있었고 넣은 까닭을 적은 결정이 없다.
  기존 엔진(`taku7664/JBroEngine_old` 리포의 `CanvasViewport.h`·`Camera2D.h`·`InspectorTool.cpp`)은 카메라를 "월드 속의 눈" 으로만 두고, 캔버스가 뷰포트 목록(카메라·사각형·레이어 필터·`Active`)을 들어
  캔버스 인스펙터에서 고쳤다. 사용자에게 네 갈림길을 물어 받았다: 스크립트 API 는 뷰포트 서비스를 더한다, 3D 도 여러 뷰까지, 레이어 필터는 이번에, 바탕색은 카메라의 `clearColor` 그대로.
  (2) 자료: `JBroCanvas` 의 `CanvasViewport`(`name`·`active`·`camera`(오브젝트 번호, 비면 자동)·`origin`·`size`·`layers`(비면 모두)·`clearViewport`·`renderTextureId`). 캔버스가 목록을 들고 새 캔버스는 기본 하나(`Main`, 전체, 자동)다.
  목록 차례가 그리는 차례다. 자동은 그 차원의 **그릴 수 있는** 첫 켜진 카메라다(D-239 처럼 값이 잘못된 카메라는 건너뛴다). 정한 카메라를 못 쓰면 그 뷰포트는 그리지 않는다(다른 카메라로 떨어지지 않는다).
  주 카메라(화면 레이어의 레터박스 기준·뷰포트 밖 포인터·스크립트 UI 의 화면↔월드·리스너가 없을 때의 오디오 자리)는 화면에 그리는 첫 켜진 뷰포트의 카메라다.
  (3) 파일: `.jcanvas` 의 `Viewports`(카메라는 파일 안 차례, -1 은 자동, 레이어는 파일의 레이어 `Id`). 키가 없는 옛 파일은 카메라에 적힌 값으로 목록을 만든다 - 2D 는 카메라마다 뷰포트 하나를 그때 그린 차례(`depth`, 같으면 파일 차례)로,
  3D 는 `primary` 를 켠 첫 카메라 하나로, 2D 카메라가 하나뿐이고 전체 화면이면 자동 하나로 접는다. 옛 카메라 칸(`primary`·`viewportOrigin`·`viewportSize`·`depth`·`clearViewport`·`renderTextureId`)은
  컴포넌트에 읽지 않고 건너뛴다 - "엔진이 모르는 칸" 으로 거절하면 카메라가 든 옛 캔버스가 모두 열리지 않는다. 버전은 올리지 않았다.
  (4) 2D: `Camera2D` 에서 그 칸들을 뺐다. `Camera2DSystem` 이 목록을 뷰(`RenderCamera2D`)로 옮기고, 레이어 필터는 레이어 차례 0~255 의 비트 마스크(`ViewLayerMask`)로 `SpriteFilterRule::layers` 가 거른다(그 밖의 차례는 늘 그린다).
  렌더 텍스처 핸들은 `Framework2D::BindCanvasAssets` 가 뷰포트의 아이디로 풀고, 게임 빌드의 에셋 모음(`CollectCanvasAssetIds`)에도 든다. 화면 레이어는 필터와 무관하게 대상 전체에 한 번 그린다.
  (5) 3D: `Camera3D` 에서 `primary` 를 뺐다. `RenderWorld3D` 가 뷰 목록과 뷰마다의 후처리를 들고(`Framework3D::MixPostProcessFor`, 섞기 자리 8), `SubmitRenderWorld3D` 가 뷰마다 제 사각형(가로세로비도 그 사각형)으로
  `SubmitLayerViews` 를 부른다. 둘째 뷰부터 `clearViewport` 면 단위 행렬의 빛 안 받는 사각형으로 제 사각형을 칠한다. 3D 렌더 텍스처는 보일 자리(3D 머티리얼의 텍스처 칸)가 없어 그리지 않고 한 번 경고한다(`[열림]`).
  (6) 에디터: 캔버스 인스펙터의 배경색 아래 "뷰포트" 절(이름·사용·카메라(자동 + 그 차원의 카메라, 계층에서 끌어 놓기도)·위치·크기·바탕 칠하기·렌더 텍스처·레이어, 위로·아래로·삭제, 뷰포트 추가).
  편집은 목록 전체를 앞뒤로 뜬 `SetCanvasViewportsCommand` 하나이고 사각형 끌기는 합친다. 경고: 카메라를 못 찾음 / 자동인데 켜진 카메라가 여럿 / 목록이 비어 월드를 그리지 않음 / 3D 렌더 텍스처.
  시뮬레이션 뷰의 `camera_ambiguous` 는 "자동 뷰포트인데 켜진 카메라가 여럿" 으로 바뀌었고 3D 에도 선다. 새 프로젝트의 시작 카메라는 `primary` 없이 기본 뷰포트로 그린다.
  (7) 스크립트: 공통 서비스 `ViewportService`(`GetServiceContext().Viewports` - `GetCount`·`Find`·`IsActive`/`SetActive`·`Get/SetOrigin`·`Get/SetSize`·`Get/SetClearViewport`·`GetCamera`·`SetCamera`·`SetAutoCamera`),
  시스템 `IViewportSystem`(`SystemContext::Viewports`), 구현 `CanvasViewportSystem`(JBroCanvas). 카메라 핸들의 `Get/SetPrimary`·뷰포트·`depth`·`clearViewport`·렌더 텍스처 멤버와 2D API 표의 행을 지웠다.
  ABI: `SystemContextAbiVersion` 9 → 10, `ServiceContextAbiVersion` 6 → 7 - 옛 스크립트 DLL 은 다시 빌드해야 한다.
  확인: `CanvasFile` 의 저장 모양(기본 뷰포트), 뷰포트 왕복(이름·끔·정한 카메라·사각형·칠하기·레이어 필터·렌더 텍스처), `TestOldCameraFieldsBecomeViewports`(옛 칸이 든 파일이 열리고 `depth` 차례의 뷰포트 둘, 카메라 하나는 자동 하나),
  `Framework2DSystem`(자동은 첫 활성, 정한 카메라가 차례를 이김, 자동은 그릴 수 없는 카메라를 건너뜀, 정한 카메라가 그릴 수 없으면 떨어지지 않음, 두 뷰포트는 목록 차례의 뷰 둘, 끈 뷰포트는 안 그림),
  `Framework3DSystem`(`primary` 없이 그림, 정한 카메라, 트랜스폼 없는 카메라, 3D 뷰포트 둘, 목록이 비면 없음), `SpriteDrawMode`(분할 화면 픽셀과 레이어 필터 픽셀, 미니맵 렌더 텍스처 뷰포트),
  `MeshPixel` 의 `TestViewportsSplitTheScreenIn3D`(세 백엔드 - 왼쪽 붉은 상자·오른쪽 초록 바탕의 푸른 상자, 레이어 필터, 칠하기 끄기, 검증 레이어 조용함), `UiScenario`(분할 화면 포인터와 겹칠 때 뒤의 뷰포트),
  `CameraView2D`·`RendererContract`·`ContextBoundary`·`ScriptApiCatalog`·`TextRender`·`Light2D`·`DebugDraw`·`InputChain`·`SpriteLibrary`·`D3D12Smoke` 가 지났다.
  전체 `JBroTests` 가 `all tests passed.` 로 지났다(2026-11-21, 솔루션 Debug·Debug_Game2D·Debug_Game3D 빌드 뒤). 옛 칸 수 검사(`BuiltinComponentProperty`, `Camera2D` 15 → 8, `Camera3D` 9 → 8)를 고친 뒤 다시 돈 것이다.
  화면: `TestTheCanvasItselfCanBeSelectedAndPainted` 가 뷰포트 둘을 단 캔버스 인스펙터를 찍었다(`JBRO_EDITOR_SHOT`, 1024 x 768). 처음 그림에서 좁은 인스펙터의 글자 단추가 잘리고 경고가 줄바꿈 없이 잘려,
  단추를 아이콘 셋(위로·아래로·삭제, 툴팁)으로, 경고를 `ValidationMessage` 로 바꾸고 칸 표를 경고 앞에서 닫았다 - 다시 찍은 그림에서 셋 다 보이고 경고가 패널 폭으로 꺾인다.
  이 배치 수정 뒤에는 전체 시험을 다시 돌리지 않았다(그 시험과 `CanvasFile`·`Framework2DSystem`·`Framework3DSystem`·`BuiltinComponentProperty` 만 다시 돌았다). 카메라 칸은 좁으면 이름이 잘린다(다른 인스펙터 칸과 같다).
  `[열림]` viewport-plan §6: 3D 렌더 텍스처, 스크립트의 레이어 필터·렌더 텍스처(전에는 `Camera2D.SetRenderTexture` 가 있었다), 사각형의 픽셀 성분, 뷰포트마다의 화면 레이어, `.jlayer` 의 카메라는 옮기지 않음, 2D API 표에 `ViewportService` 없음(후처리·머티리얼 서비스도 없다).

- **D-437. 조인트 끊는 힘 - 2D·3D 조인트 넷에 `breakForce`·`breakTorque`, 넘으면 컴포넌트를 끄고 `OnJointBreak` 를 부른다.** (2026-11-20, physics3d-plan §3.6·physics-plan §4 의 열림, 사용자 결정 "유니티와 같이")
  (1) 사용자에게 세 길(유니티와 같이·훅 없이 끄기만·하지 않음)을 보이고 "유니티와 같이" 를 받았다. 유니티와 다른 점: 유니티는 조인트를 지우지만 여기서는 **컴포넌트를 끈다**(지우지 않는다 -
  다시 켜면 다시 이어지고, 재생을 멈추면 캔버스가 되돌아온다). 훅 인자는 그 조인트가 건 힘과 돌림힘 둘이다(유니티 3D 는 힘 하나, 2D 는 조인트를 준다) - 새 타입을 만들지 않으려고 값 둘로 두었다.
  (2) 커널: `GetJointForce`·`GetJointTorque`(크기, N·N·m). 2D 는 서브스텝마다 이어 드는 임펄스를 서브스텝 길이로 나눈다(거리는 축 임펄스 합, 경첩은 선 임펄스와 모터·한계 임펄스).
  3D 는 Jolt 제약의 람다를 충돌 스텝 길이(`Step` 길이 ÷ 충돌 스텝 수, D-436)로 나눈다(경첩의 돌림힘은 축에 수직인 두 성분과 한계·모터를 합친 크기). 거리 조인트의 돌림힘은 0 이다.
  (3) 컴포넌트: `DistanceJoint2D`·`HingeJoint2D`·`DistanceJoint3D`·`HingeJoint3D` 에 `breakForce`·`breakTorque`(Float, 기본 `inf`). 캔버스 파일에는 `inf` 로 적히고 그대로 읽힌다(`to_chars`·`from_chars`).
  핸들 넷에 `Get/SetBreakForce`·`Get/SetBreakTorque`, 2D 스크립트 API 표(`JBroScriptApiCatalog2D` 의 `Handles`·`Callbacks`·`Definitions`)에도 더했다.
  (4) 어댑터: 맞출 때마다 연결에 컴포넌트 자리와 두 값을 적고, 스텝과 충돌 훅 뒤에 커널의 값과 견준다. 넘으면 컴포넌트를 끄고(`SetEnabled(false)`) 커널의 조인트를 지운 뒤 그 오브젝트의 스크립트에
  `OnJointBreak(force, torque)` 를 `ScriptCallGuard` 로 부른다(발송 동안 파괴를 미룬다). 끊긴 조인트마다 한 번이다.
  (5) 훅을 더해 스크립트 ABI 를 올렸다: `Framework2DServiceContextAbiVersion` 6 → 7, `Framework3DServiceContextAbiVersion` 4 → 5. 옛 스크립트 DLL 은 다시 빌드해야 한다.
  확인: 커널 `Physics2DWorld`·`Physics3DWorld` 의 `TestJointForces`(매단 질량 1 은 9.81 N, 한계로 잠근 경첩에 1 m 밖으로 붙은 막대는 9.81 N·m, 5% 안. 3D 는 충돌 스텝 1·3 모두, 없는 조인트·스텝 전은 0),
  `Physics2DSystem` 의 `TestJointsBreak`(5 N 줄은 끊겨 꺼지고 훅 한 번·힘 > 5, 20 N 줄은 버팀, 잠근 경첩은 돌림힘 5 에 끊김, `inf` 를 쓰고 읽음), 에디터 `TestJointsIn3D`(핸들로 5 N 을 정한 줄이 끊겨 꺼지고 훅 한 번).
  뮤테이션 "2D 가 훅을 부르지 않음" 이 "hears it once" 로, "3D 가 컴포넌트를 끄지 않음" 이 "breaks and lets go" 로 잡혔다. Physics2D 넷·Physics3DWorld·ScriptApiCatalog·ScriptApiPrelude·ContextBoundary·PublicHeaderComposition 이 지났다.
  `[열림]` 에디터 인스펙터가 `inf` 칸을 어떻게 보이고 고치게 하는지는 화면으로 확인하지 않았다(리플렉션이 그대로 Float 칸으로 그린다). 훅이 어느 조인트인지 알려 주지 않는다 - 한 오브젝트에 조인트가 여럿이면 스크립트가 `enabled` 를 본다.

- **D-436. 3D 물리의 충돌 스텝을 프로젝트 설정으로 둔다 - 기본 1, 회전이 빠른 몸이 벽을 뚫는 게임만 올린다.** (2026-11-20, physics3d-plan §3.6 의 열림, 사용자 결정 "설정으로 두기")
  Updates: D-425(연속 충돌은 이동만 본다 - 회전은 이 설정이 맡는다).
  (1) 잰 것: 연속 충돌(Jolt 의 `LinearCast`)은 이동만 쓸어, 충돌 스텝 1 에서는 초당 40 라디안 이상으로 도는 두께 2 cm·길이 3 m 의 막대가 두께 2 cm 의 판을 바퀴마다 지나쳤다(닿음 사건은 오지만 회전이 줄지 않는다).
  2D 는 같은 조건에서 초당 180 라디안까지 막혔다(서브스텝 4·서브스텝마다 회전 상한). 3D 의 충돌 스텝을 4 로 하면 막혔다(시작 한 번, 회전이 40 → 10 아래).
  (2) 비용(Debug, 1000 상자·60 스텝, 두 번씩): 충돌 스텝 1 은 메인 3033·3011 ms, 워커 넷 684·686 ms. 4 는 메인 10663·10623 ms, 워커 넷 2312·2311 ms - 약 3.4 배.
  (3) 고른 것: 사용자에게 네 길(설정·기본 4·엔진이 직접 하는 각 CCD·열림)을 비용과 함께 보이고 "설정으로 두기" 를 받았다. 기본 1 이라 지금 비용은 그대로이고, 기본값에서는 여전히 뚫린다.
  (4) 길: `.jproject` 의 `Build.PhysicsCollisionSteps3D`(1 이면 적지 않는다, 0 은 거절) → 에디터(열 때·설정을 저장할 때)와 3D 게임 호스트(시작할 때) → `Framework3D::SetPhysicsCollisionSteps`
  → `Physics3DSystem::SetCollisionSteps` → 스텝마다 `World::SetCollisionSteps`(1~`MaxCollisionSteps` 8 로 자른다) → Jolt `Update` 의 collisionSteps. 설정 창은 3D 프로젝트의 Build 갈래에만 그 줄을 보인다(값 1~8, 툴팁 `project_settings.physics_collision_steps_help`).
  확인: `Physics3DWorld` 의 `TestFastBodiesDoNotTunnel` 끝 묶음(스텝 1 은 지나침 - 알려진 한계로 검사, 스텝 4 는 막힘, 0·100 을 자름), 에디터 `TestThePhysicsThreadsSettingReachesPlayIn3D`(기본 1 은 파일에 없음, 4 로 저장하면 파일에 적히고 재생이 4 로 돔, 다시 읽음, 설정 창을 찍어 줄이 선 것을 눈으로 봄).
  뮤테이션 "시스템이 커널에 값을 넘기지 않음" 이 "play splits each step into four" 로 잡혔다. Physics3DWorld·ProjectFile 묶음이 지났다.
  `[열림]` 트리거 쓸기(D-423·D-433)도 회전만 빠른 것은 쓸지 않는다 - 충돌 스텝을 올리면 센서도 그만큼 자주 보지만 쓸기 자체는 그대로다.

- **D-435. 3D `RaycastAll` 은 콜라이더마다 한 번이다 - 2D 와 같다.** (2026-11-20, physics3d-plan §4 의 열림)
  (1) 전에는 커널이 바디마다 가장 가까운 것 하나만 남겨, 한 오브젝트의 고체 콜라이더 여럿(한 바디의 잎들, D-421)이 한 번으로 보였다. 2D 는 콜라이더마다 따로 들었다(유니티도 콜라이더마다다).
  2D 쪽으로 맞춘다 - 결과 구조(`RaycastHit2D`·`RaycastHit3D`)는 그대로이고, 같은 오브젝트가 콜라이더 수만큼 거리 순으로 나온다.
  (2) 커널의 `QueryHit` 에 `shape`(그 바디에 준 도형 목록의 자리 = 잎 번호)를 더했다. 모든 질의가 채운다. `RaycastAll` 은 (바디, 도형)마다 가장 가까운 것 하나다 - 메시 한 도형의 삼각형 여럿은 하나다.
  (3) 겹침(`OverlapSphere`·`OverlapBox`)은 바꾸지 않았다 - 2D 도 오브젝트마다 한 번이라 이미 같았다(계획서의 "겹침도 다르다" 는 틀린 말이었다).
  확인: `Physics3DWorld` 의 `TestQueriesFindBodies`(두 상자를 포갠 몸을 위에서 꿰면 위 상자·아래 상자·바닥, 도형 자리 1·0, 거리 2·4), 에디터 `TestQueriesSeeTheCurrentComponentsIn3D`(콜라이더 둘인 오브젝트가 두 번, 가까운 것 먼저).
  뮤테이션 "바디마다 한 번으로 되돌림" 이 "finds each shape once" 로 잡혔다. Physics3DWorld 묶음이 지났다.

- **D-434. 빠른 2D 몸도 지나온 길을 쓴다 - 얇은 트리거를 건너뛰지 않는다(3D 의 D-423 과 같은 길).** (2026-11-20, todo-2d 의 열림)
  Updates: D-234(CCD 가 상대 도형 하나에 미는 일을 `CastPieceAgainst` 로 떼어 트리거 쓸기와 같이 쓴다. 동작은 그대로).
  (1) `Step` 앞에 깨어 있는 움직이는 몸(동적·키네마틱)의 질량 중심을 떠 두고(`RecordStepStarts`), `UpdateTouching` 끝에 지나온 길을 곧게 민다(`SweepPassedTriggers`).
  도형은 끝 각도로 보고(CCD 와 같다), 조각마다 제 두께의 절반(원은 반지름)보다 덜 갔으면 쓸지 않는다.
  (2) 고르는 쌍은 접촉과 같은 규칙이다: 한쪽이 트리거, 레이어·마스크·레이어 충돌 표, `collideConnected` 가 거짓인 조인트의 쌍은 뺀다. 트리거를 단 빠른 몸도 지나친 도형을 알린다(3D 의 `MoveContinuously` 트리거와 같은 뜻).
  (3) 끝 자리에서 닿아 있거나 지난 스텝에도 닿아 있던 쌍은 보통 사건이 맡는다. 나머지는 "지나쳤다" - 그 스텝에 시작을 내고, 다음 스텝의 `UpdateTouching` 이 그 쌍을 지난 목록에 넣어
  닿아 있지 않으면 끝, 닿아 있으면 이어짐이 된다. 순간 이동(`SetTransform`)은 스텝 밖이라 쓸지 않는다.
  (4) 두 곳에 있던 "닿은 쌍의 순서" 와 조각의 반두께 계산을 하나로 모았다(`TouchingOrder`·`HalfThickness`).
  확인: `Physics2DWorld` 의 `TestFastBodiesDoNotSkipTriggers`(반지름 5 cm 공이 초속 200 으로 두께 10 cm 트리거를 넘어 시작·끝 한 번씩, 다른 스텝에. 빠른 키네마틱 트리거가 얇은 기둥에 한 번 들어감. 순간 이동은 쓸지 않음).
  고치기 앞에는 같은 시험이 시작 0·끝 0 으로 실패했고, 뮤테이션 "지나친 쌍을 다음 스텝의 지난 목록에 넣지 않음" 이 "enters and leaves it once" 로 잡혔다. Physics2DGeometry·Collision·World·System, Physics3DWorld, TaskManager 묶음이 지났다.
  `[열림]` 같은 쌍을 두 스텝 잇달아 지나치면(아주 빠르게 오가는 몸) 둘째 스텝은 첫 끝만 내고 새 시작을 내지 않는다. 쓸기는 상대 도형을 모두 훑는다(CCD 와 같다 - 빠른 몸이 많으면 넓은 판정의 쌍으로 바꾼다).

- **D-433. 빠른 3D 캐릭터도 지나온 길을 쓴다 - 얇은 트리거를 건너뛰지 않는다.** (2026-11-20, physics3d-plan §3.6 의 열림)
  Updates: D-423(쓸 몸에 캐릭터의 안쪽 몸을 더한다).
  (1) 캐릭터는 Jolt 의 스텝 밖(`MoveCharacters`)에서 옮기므로 D-423 이 스텝 앞에 뜨는 "깨어 있는 동적인 몸" 에 들지 않았다. 그래서 옮기기 앞에 안쪽 몸의 질량 중심 자세를 떠 두고(`movedCharacters`),
  스텝 뒤에 같은 `SweepOne` 으로 민다. 고르는 상대·잎마다의 레이어·프로젝트 레이어 표·"지나쳤다" 의 뜻(그 스텝에 시작, 다음 스텝에 끝)이 모두 D-423 과 같다.
  (2) 순간 이동(`SetCharacterPosition`)은 뜨기 앞이라 쓸지 않는다. 안쪽 반지름(캡슐의 반지름)보다 덜 가면 쓸지 않아 걷는 캐릭터에는 값이 거의 들지 않는다.
  확인: `Physics3DWorld` 의 `TestFastTriggersDoNotSkip` 끝 묶음(한 스텝에 6 을 가는 캐릭터가 두께 0.2 의 트리거에 한 번 들어가고 다음 스텝에 나옴, 순간 이동은 쓸지 않음).
  고치기 앞에는 같은 시험이 "a character that jumps over a thin trigger in one step still enters it" 로 실패했다(시작 0). Physics3DWorld 묶음 전체가 지났다.

- **D-432. 3D 캐릭터끼리는 서로의 키네마틱 몸으로 부딪힌다 - Jolt 의 `CharacterVsCharacterCollision` 은 걸지 않는다.** (2026-11-20, physics3d-plan §3.6 의 열림)
  (1) physics3d-plan 은 "서로의 키네마틱 몸은 지나간다" 고 적었으나 재 보지 않은 말이었다. 시험으로 재니 이미 부딪힌다: 캐릭터는 제 안쪽 몸만 거르고(`IgnoreSingleBodyFilter`)
  남의 안쪽 몸(D-427 의 같은 캡슐 키네마틱 몸)은 보통 바디처럼 본다. 그래서 코드는 바꾸지 않았다.
  (2) Jolt 의 `CharacterVsCharacterCollision` 을 더 걸지 않는다. 걸면 같은 상대를 안쪽 몸과 캐릭터로 두 번 보게 되어 그 몸을 걸러야 하고, 사건도 몸 id 가 아닌 `CharacterID` 로 와서 접촉 표(몸 id 쌍)에 길이 하나 더 생긴다.
  지금 길은 하나다 - 질의·동적인 몸·다른 캐릭터가 모두 그 안쪽 몸을 본다.
  (3) 잰 동작: 마주 걸으면 간격 1.02(반지름 0.5 둘 + 여유)에서 서고 충돌 시작이 한 번, 서 있는 캐릭터에 걸어 들어가도 그것은 밀리지 않는다(유니티의 CharacterController 끼리와 같다),
  떨어지면 끝이 한 번, 머리 위에 떨어지면 그 위에 서고 땅에 선 것으로 본다.
  확인: `Physics3DWorld` 의 `TestCharacters` 끝 묶음. 뮤테이션 "캐릭터가 모든 캐릭터의 안쪽 몸을 거름" 이 "two characters walking into each other do not pass through" 로 잡혔다. Physics3DWorld 묶음 전체가 지났다.
  `[열림]` 캐릭터는 차례대로 움직인다 - 앞의 캐릭터는 뒤 캐릭터의 지난 스텝 자리를 본다(간격이 한 스텝 이동만큼 어긋날 수 있다). 안쪽 몸은 순간 이동이라 속도가 0 이어서, 움직이는 캐릭터 위에 선 캐릭터는 함께 실려 가지 않는다.

- **D-431. GitHub 위키를 없앤다 - 설명은 `ProjectRule.md`·Decisions·`tasks/*.md` 만 갖는다.** (2026-11-20, 사용자 지시)
  Obsoletes: `ProjectRule.md` §15 의 위키 항목(위키는 잘 바뀌지 않는 것만 적고 계약이 바뀌면 같이 고친다, SHOULD 둘).
  (1) 위키 저장소의 쪽 13 개를 지우고 푸시했다(2026-11-20 앞 세션). README 는 에디터 스크린숏 두 장의 짧은 문서가 되었고 `CLAUDE.md` 의 위키 항목은 지웠다(`9b7cd2a9`).
  (2) 이 결정으로 `ProjectRule.md` §15 의 위키 항목을 지웠다. 위키를 고쳐야 한다고 남겨 둔 `[열림]`(D-220 의 남은 것, 화면 이름·단축키·`09-Editor.md`, time-plan §4)은 고칠 곳이 없어 닫았다.
  도면(`docs/JBroEngine.drawio.xml`)은 그대로 둔다 - 위키와 따로 남는다.
  위키를 끄는 저장소 설정(위키 탭 숨기기)은 바꾸지 않았다 - 쪽이 없는 빈 위키다.

- **D-430. 캔버스 뷰가 3D 캐릭터 캡슐과 조인트를 그린다.** (2026-11-20, physics3d-plan §3.6 의 열림)
  (1) 콜라이더 단추를 따른다. 캐릭터 컨트롤러는 물리와 같은 크기 규칙(D-427)으로 선 캡슐을 그린다 - 캡슐 그리기는 `Collider3D` 와 한 함수다.
  (2) 3D 조인트는 2D(`DrawJoints`)와 같은 뜻·같은 색: 거리 조인트는 두 앵커를 잇는 선과 점, 경첩은 핀의 고리와 축(길이 1), 자동 상대 앵커가 아니면 상대 핀까지의 선.
  확인: 에디터 `TestTheCanvasViewDrawsCharactersAndJoints3D`(캐릭터만 2072 픽셀, 조인트만 679 픽셀이 단추로 바뀐다, 거리 조인트 하나만도 바뀐다), 기존 `TestTheCanvasViewDrawsColliders3D`(14509 픽셀 그대로).
  뮤테이션은 돌리지 않았다(시간). 시험은 그리는 것 각각을 따로 켜고 꺼 본다.
  EditorApplication 전체 회귀는 D-429 끝에 적은 실행에서 지났다.

- **D-429. 2D 물리의 워커도 `JBroTask` 의 `WorkerPool` 위로 - 물리 모듈은 제 스레드를 들지 않는다.** (2026-11-20, D-428 의 열림)
  Updates: D-223(2D 물리 전용 워커는 커널의 `WorkerPool`), D-209(모듈마다 스레드를 들지 않는다 - 예외에서 2D 물리를 뺐다).
  (1) `JBroTask` 의 `WorkerPool` 에 `ParallelFor(count, grain, job, context)` 를 더했다: 부르는 스레드도 칸을 받고, 워커 수와 덩어리 수 - 1 중 작은 만큼 돕는 일을 줄 세우며, 모두 끝나야 돌아온다.
  나눌 상태는 부른 쪽 스택에 있고, 돕는 일은 풀의 잠금 아래에서 제 몫을 내린 뒤 풀의 조건 변수를 깨운다 - 부른 쪽이 돌아가 스택이 사라진 뒤에 그것을 만지지 않는다. 할당하지 않는다.
  (2) 스레드 이름(`JBro Physics Worker n`)과 웹(스레드 없음)은 `WorkerPool::Start` 가 맡는다.
  (3) `JBroPhysics2D` 의 `Internal::WorkerPool` 을 지우고 `World` 가 `JBroTask` 의 것을 든다. `JBroPhysics2D` 가 `JBroTask` 에 기댄다. 결과는 워커 수와 관계없이 비트까지 같다(기존 시험 그대로).
  확인: `TaskManager` 의 `TestWorkerPoolParallelForVisitsEachIndexOnce`(2 만 칸을 200 번, 칸마다 꼭 한 번, 워커가 실제로 돕는다, 워커 없으면 한 번에), `Physics2DWorld` 의 `TestWorkersGiveTheSameResult`.
  뮤테이션 다섯 가운데 넷이 잡혔다(돕는 일을 보내지 않음·부른 쪽이 기다리지 않음·칸이 겹침·2D 가 워커를 세우지 않음). "부른 쪽이 돕지 않음" 은 결과가 같은 변이라 남았다(속도만 다르다). 회귀는 TaskManager·Physics2D·Physics3DWorld 가 지났고, EditorApplication 전체는 시간이 없어 다시 돌리지 않았다(이 변경은 에디터 코드를 건드리지 않는다).
  → 2026-11-20 다른 PC 에서 main `d76ad8b8`(D-429·D-430 포함) 을 빌드해 `JBRO_TESTS=EditorApplication` 을 돌렸고 지났다(실패 0, 1605 초).

- **D-428. 3D 물리의 워커를 `JBroTask` 위로 - 나눴다 합치는 일의 `WorkerPool`.** (2026-11-20, physics3d-plan §2.3·§3.5)
  Updates: D-419(Jolt 의 스레드 풀). Obsoletes: D-419 (1) 의 "`JBroTask` 위가 아니다". 사용자 지시의 원문이 "`JBroTask` 위에 세워" 였고, D-419 는 그것을 바꾸며 ProjectRule 의
  "모듈마다 스레드를 들지 않는다"(D-209)에 적히지 않은 예외를 하나 더 만들었다.
  (1) `JBroTask` 에 새 원시 `WorkerPool`: 어느 스레드에서나 넣는 `TrySubmit(WorkerJob)`(함수 포인터 + 문맥), 고리 큐를 `Start` 에서 한 번 잡아 넣을 때 할당하지 않음, 콜백 없음,
  워커가 없거나 자리가 차면 거절(부른 쪽이 그 자리에서 돌린다), `Stop` 은 줄 선 일을 다 돌린 뒤 워커를 거둔다.
  (2) `TaskManager` 는 그대로다 - 그것은 로딩처럼 길고 메인 스레드 콜백이 필요한 일의 것이다. 둘을 하나로 합치면 긴 파일 읽기가 물리 스텝의 워커를 붙잡는다.
  (3) 커널의 `TaskJobSystem`(`JobSystemWithBarrier`)이 Jolt 의 잡을 미리 잡은 자유 목록에서 꺼내 `WorkerPool` 에 넣는다(Jolt 의 풀과 같은 참조 약속). `JBroPhysics3D` 가 `JBroTask` 에 기댄다.
  (4) 실측: 1000 상자 60 스텝, 메인 6229 ms → 워커 넷 1479 ms(4.2 배). D-419 의 Jolt 풀은 4.4 배였다(같은 날 덜 바쁜 때).
  (5) `[열림]` 2D 물리의 전용 워커(D-223)도 이것으로 옮기면 엔진의 스레드 주인이 하나 준다 - ProjectRule 에 적었다.
  확인: `TaskManager` 의 `TestWorkerPoolRunsJobsSubmittedFromWorkers`(워커 안에서 넣은 자식까지 5000 번 정확히 한 번씩, 워커 없음·자리 참 거절, 멈출 때 남은 일 실행), `Physics3DWorld` 의 `TestWorkersSpeedUpALargePile`.
  뮤테이션 여섯이 모두 잡혔다(모든 일 거절·멈출 때 남은 일 버림·고리를 돌지 않음·찬 큐가 받음·물리가 워커를 쓰지 않음·잡 시스템이 워커를 세우지 않음). TaskManager·Physics3DWorld·Physics2D·EditorApplication 전체가 지난다.

- **D-427. 3D 캐릭터 컨트롤러 `CharacterController3D`.** (2026-11-20, physics3d-plan §3.6)
  (1) 새 컴포넌트 하나(사용자 지시 "권고안대로" 로 정했다). 칸은 유니티의 CharacterController 와 같은 이름에 `layer`·`mask`. 핸들은 `Move`·`IsGrounded`·`GetVelocity` 와 칸의 읽기·쓰기. 커널은 Jolt `CharacterVirtual`.
  (2) **`Move` 는 쌓아 두고 다음 고정 스텝이 먹인다** - 힘·충격량(D-420)과 같은 길이다. 고른 까닭: 그 자리에서 옮기면 핸들(JBroFramework3D)이 물리 시스템에 닿아야 해 계층이 거꾸로 서고,
    고정 스텝 밖에서 접촉이 생겨 사건의 차례가 흔들린다. 대가로 `IsGrounded` 는 마지막 스텝의 값이다.
  (3) 캐릭터의 접촉은 몸의 접촉과 같은 표로 세어 같은 훅(`OnCollision*`·`OnTrigger*`)으로 간다. 캐릭터는 같은 캡슐의 키네마틱 몸을 들어 다른 몸과 질의가 본다.
  (4) 컨트롤러가 그 오브젝트의 콜라이더다 - 같은 오브젝트의 고체 콜라이더·`Rigidbody3D` 는 몸이 되지 않는다(유니티에서도 둘은 함께 쓰지 않는다).
  (5) Jolt 의 참조 계수 객체는 `MakeJoltRef`(클래스의 할당 함수 + `std::construct_at`)로 만든다 - `new` 식 금지(ProjectRule)를 지키는 D-88 의 길.
  확인: `Physics3DWorld` 의 `TestCharacters`, 에디터 `TestCharacterControllerIn3D`.
  뮤테이션 열 가운데 여덟이 잡혔다(캐릭터를 옮기지 않음·캐릭터 접촉을 세지 않음 - 첫 판에 살아남아 정적인 바닥·벽과의 충돌 사건 검사를 더했다 - ·끝을 내지 않음·턱 오르기 없음·컨트롤러의 오브젝트가 몸이 됨·`Move` 를 버림·자리를 되쓰지 않음·`IsGrounded` 를 되쓰지 않음). 남은 둘은 같은 뜻의 변이다: 캐릭터의 넓은 층 거르기에서 마스크를 빼도 잎 도형 거르기가 같은 규칙을 지킨다. "캐릭터의 몸을 잠든 것으로 보지 않는다" 는 예외는 Jolt 가 그 몸의 잠듦을 끄므로(`CharacterVirtual`) 쓸모가 없어 지웠다 - 트리거 안에 1 초 서 있다가 순간 이동으로 나가도 끝이 오는 검사는 남겼다. 회귀는 Physics3DWorld·Physics2D·스크립트 묶음·캔버스 파일·EditorApplication 전체.

- **D-426. 3D 조인트 - 2D 와 짝인 `DistanceJoint3D`·`HingeJoint3D`.** (2026-11-20, physics3d-plan §3.6)
  (1) 새 컴포넌트 둘(사용자 지시 "권고안대로" 로 정했다). 필드는 2D 의 것 그대로이고 앵커가 `Vector3`, 경첩에 `axis` 가 더해졌다. 핸들·스크립트 필드 타입·프렐류드도 2D 처럼.
  (2) 커널은 정의를 들고 Jolt 의 질량 중심 공간으로 세우며, 도형이 바뀐 바디의 조인트를 다시 세운다. 바디를 지우면 그 조인트도 지운다.
  (3) 경첩의 각 0 은 처음 이을 때의 자세다 - 축·법선을 상대 로컬로 떠 둔다. 각·모터는 "이 오브젝트가 상대에 대해, 축 둘레 오른손" 이다. 한계는 ±180°(Jolt), 2D 는 ±360°.
  (4) `collideConnected` 는 접촉 확인 콜백이 쌍을 버리는 것으로 한다.
  (5) 고른 까닭: 2D 와 같은 모양이면 사용자가 하나만 배우고 에디터·스크립트 API 가 갈라지지 않는다. 축을 오브젝트 로컬 한 칸으로 둔 것은 유니티의 `HingeJoint.axis` 와 같고, 상대 쪽 축은 처음 자세에서 정해지므로 칸이 필요 없다.
  확인: `Physics3DWorld` 의 `TestJoints`, 에디터 `TestJointsIn3D`.
  뮤테이션 아홉이 모두 잡혔다(충돌 끄기 없음·도형이 바뀌어도 다시 세우지 않음·경첩 바디 순서 뒤집기·모터 안 켬·한계 무시·밧줄이 막대처럼 당김 - 첫 판에 살아남아 에디터 시험에 늘어진 밧줄을 더했다 - ·자동 거리 안 씀·보지 못한 조인트를 남김·경첩 축 무시). 시험 바이너리의 묶음을 모두 돌렸다 - 이 PC 에서 원래 떨어지던 것만 떨어진다: `PlatformContract`(혼자 돌리면 지난다)·`SourceDebugger`·`DebugAdapter`(네이티브 디버거 어댑터의 시간 초과 - D-426 없이도 같다)·클립보드 시험(Input)·`Markdown`(작업 폴더가 소스 폴더가 아니면 시험 그림을 못 찾는다).

- **D-425. 3D 의 동적인 몸은 이어지는 판정(CCD)을 저절로 쓴다.** (2026-11-20, physics3d-plan §3 의 6 단계)
  (1) 커널이 동적인 고체 몸을 모두 `EMotionQuality::LinearCast` 로 만든다. 켜는 칸은 두지 않는다 - 2D 의 CCD 도 저절로이고(D-234) 칸이 없다. 둘이 같은 모양이어야 한다.
  (2) 고른 까닭: 칸을 두면 사용자가 "빠른 몸" 을 미리 알아야 하고, Jolt 는 그 스텝에 멀리 가는 몸만 쓸어 보아 느린 몸에는 값이 거의 들지 않는다. 동적인 몸끼리도 본다(2D 는 정적만).
  (3) 트리거와 키네마틱은 받지 않는다 - 트리거의 빠름은 D-423 의 쓸기가 맡는다.
  확인: `Physics3DWorld` 의 `TestFastBodiesDoNotTunnel`. 뮤테이션: 모두 `Discrete` 로 되돌리면 잡힌다.

- **D-424. 모델 메시 콜라이더를 시험했다 - 물리의 앞면이 렌더러의 앞면이다.** (2026-11-20, physics3d-plan §3.4 의 열림)
  코드는 바꾸지 않았다. 에디터 `TestModelMeshCollidersIn3D`: 인덱스 없는 glTF 사각형(10x10) 둘을 프로젝트에 쓰고, 그 하위 메시를 `MeshRenderer3D` 에 걸어 빈 `meshId` 의 메시 콜라이더로 쓴다.
  glTF 의 반시계 앞면이 위를 보는 쪽은 공이 반지름 위(0.48)에 서고, 같은 삼각형을 거꾸로 감은 쪽은 뒷면이라 뚫고 떨어진다. 바디는 넷이다.
  뮤테이션: 모델 메시 쪽 `GatherColliderMesh` 의 감기 뒤집기를 빼면 잡힌다(빌트인 메시 시험 `TestMeshCollidersIn3D` 는 그대로 지난다 - 둘은 다른 길이다).

- **D-423. 빠른 3D 트리거는 지나온 길을 쓴다 - 사이를 건너뛰지 않는다.** (2026-11-20, physics3d-plan §4 의 열림)
  Updates: D-417(트리거 센서는 오브젝트 자세로 순간 이동).
  (1) 커널 `World::MoveContinuously`: 자리는 `SetTransform` 처럼 바로 바뀌고, 스텝 앞의 자세를 떠 둔다. 어댑터의 트리거 센서가 오브젝트를 따라갈 때 이것을 쓴다.
  (2) `Step` 은 그 앞에 깨어 있는 동적인 고체 몸의 자세를 뜨고, 뒤에 쓴다: 제 안쪽 반지름(`GetInnerRadius`)보다 멀리 간 몸만 지난 자리에서 지금 자리까지 도형을 민다(`CastShape`).
  고체는 트리거만, 트리거는 고체만(정적·키네마틱은 `triggerSeesStatic` 일 때만) 찾는다. 넓은 판정의 층 거르기와 잎마다의 레이어(D-421)를 같이 지난다.
  (3) 끝 자리에서 닿아 있지 않은 쌍은 "지나쳤다" 다: 이번 스텝에 시작, 다음 스텝에 끝. 같은 스텝에 둘 다 내지 않는 까닭은 발송이 끝을 먼저 보내 차례가 뒤집히기 때문이다. 닿아 있는 쌍은 보통 사건이 맡고 한 쌍은 한 번만 낸다.
  (4) 고른 까닭: Jolt 의 센서는 CCD(`LinearCast`)를 받지 않는다. 2D 의 트리거도 끝 자리만 본다 - 3D 가 먼저 낫게 된다. 2D 에 같은 길을 놓을지는 todo-2d 의 열림으로 둔다.
  확인: `Physics3DWorld` 의 `TestFastTriggersDoNotSkip`(한 스텝 8 을 가는 총알과 두께 0.2 의 판, 한 스텝 10 을 옮긴 트리거와 상자, 순간 이동은 쓸지 않음),
  에디터 `TestAFastTriggerDoesNotSkipIn3D`(한 프레임에 12 를 옮긴 트리거 오브젝트를 지난 상자의 스크립트가 들어감·나감을 듣는다).
  뮤테이션 일곱이 모두 잡혔다(스텝이 쓸지 않음·지나침의 시작 없음·끝 없음·움직이는 몸을 뜨지 않음·`MoveContinuously` 가 순간 이동·옮긴 트리거를 비우지 않음 - 이것은 첫 판에 살아남아 "다음 스텝에 다시 들어가지 않는다" 검사를 더했다 - ·어댑터가 순간 이동). Physics3DWorld·Physics2D·ScriptHotReload·EditorApplication 전체가 지난다.

- **D-422. 3D 질의는 지금의 컴포넌트를 본다 - 2D 와 같다.** (2026-11-20, physics3d-plan §4 의 열림)
  Updates: D-417(3D 질의는 마지막 스텝의 바디).
  (1) `Physics3DSystem` 의 고정 스텝을 동기화(`SyncBodies` - 콜라이더 모으기·바디 맞추기·지우기)와 힘 먹이기(`ApplyPendingForces`)·스텝·되쓰기·사건으로 나눴다.
  (2) 질의 여섯은 묻기 전에 `SyncBodies` 를 부른다. 그래서 이번 프레임에 만든 콜라이더·옮긴 오브젝트·키운 콜라이더·지운 오브젝트가 바로 걸리거나 빠진다. 힘과 사건은 스텝에만 있어 질의가 그것을 건드리지 않는다.
  (3) 대가: 질의마다 콜라이더를 한 번 훑는다(바뀐 것만 커널에 먹인다). 2D 질의도 콜라이더를 훑는다. 바뀜 알림이 생기면 건너뛰기로 바꾼다(physics3d-plan §4).
  확인: 에디터 `TestQueriesSeeTheCurrentComponentsIn3D`.
  뮤테이션 둘이 잡혔다(질의가 맞추지 않음·스텝이 힘을 먹이지 않음). Physics3DWorld·ScriptHotReload·EditorApplication 전체가 지난다. UserScenario 는 시나리오 E 의 Ctrl+C 클립보드 시험 하나가 떨어진다 - 이 PC 의 OS 클립보드가 때때로 쓰이지 않는다(D-417 에서 본 것과 같다, 3D 물리와 닿지 않는다).

- **D-421. 3D 레이어는 콜라이더마다이고, 프로젝트의 레이어 충돌 표를 따른다.** (2026-11-20, physics3d-plan §4 의 열림)
  Updates: D-416(한 오브젝트의 고체 콜라이더 여럿은 첫 콜라이더의 레이어), D-233(레이어 충돌 표를 3D 에도).
  (1) 커널: `ShapeDesc` 가 `layer`·`mask` 를 든다(`BodyDef` 에서 뺐다). 바디마다 잎 도형 표(`LeafTable`: 마찰·반발·레이어·마스크)를 들고 잎 도형의 userData 는 그 자리(꼬리표 + 번호)다 -
  전에는 마찰·반발을 64 비트에 우겨 넣어 레이어가 들어갈 자리가 없었다. 넓은 판정은 잎들을 합친 레이어·마스크로 느슨하게, `OnContactValidate` 가 닿은 두 잎으로,
  질의는 `ShapeFilter` 가 맞은 잎으로 다시 거른다. `SetIgnoredLayers` 가 2D 와 같은 뜻의 충돌 표다.
  (2) 어댑터는 콜라이더마다 레이어를 도형에 싣고(첫 콜라이더 규칙을 지웠다), `SetIgnoredLayers` 를 스텝마다 먹인다. `Framework3D::SetPhysicsIgnoredLayers`, 에디터·게임 호스트 연결.
  `ResolvePhysicsIgnoredLayers` 를 2D 시스템에서 `JBroHost`(`BuildCanvasWork.h`)로 옮겼다 - 2D 헤더는 그것을 include 해 기존 호출이 그대로다.
  확인: `Physics3DWorld` 의 `TestEachShapeHasItsOwnLayer`(두 레이어 바디가 위 도형으로 서고 아래 도형은 바닥을 지난다, 질의가 도형의 레이어로 거른다, 충돌 표),
  에디터 `TestTheLayerTableAndPerColliderLayersReachPlayIn3D`(저장한 충돌 표로 레이어 3 상자가 레이어 4 바닥을 지나고, 콜라이더 둘의 오브젝트가 레이어 0 콜라이더로 선다).
  뮤테이션 일곱이 모두 잡혔다(잎 쌍을 거르지 않음·충돌 표 무시·질의의 잎 거르기 빼기·넓은 판정을 첫 도형으로·어댑터가 레이어 하나만·에디터와 어댑터가 충돌 표를 넘기지 않음). Physics3DWorld·Physics2D 둘·ScriptHotReload·EditorApplication 전체가 지난다.

- **D-420. 3D 스크립트가 몸에 힘과 충격량을 준다 - 2D 와 같은 이름·같은 때.** (2026-11-20, physics3d-plan §4 의 열림)
  Updates: D-416(`Rigidbody3D` 핸들), D-227(2D 의 힘·충격량을 3D 로).
  (1) `Component::Rigidbody3D` 에 `PendingForces3D` 와 `AddForce`·`AddForceAtPosition`·`AddTorque`·`AddImpulse`·`AddImpulseAtPosition`·`AddAngularImpulse`·`WakeUp`·`IsSleeping`.
  위치를 준 힘·충격량은 cross(점, 힘) 으로 모아 두고 어댑터가 그 스텝의 질량 중심 c 로 (p - c) x F = p x F - c x F 를 푼다 - 컴포넌트는 질량 중심을 모른다.
  (2) 커널 `ApplyForce`·`ApplyTorque`·`ApplyImpulse`·`ApplyAngularImpulse`·`SetAwake`·`GetCenterOfMass`. 힘·토크는 다음 스텝 한 번, 충격량은 바로, 동적인 몸만.
  (3) `Handle::Rigidbody3D` 가 2D 처럼 모든 칸(종류·중력 배율·감쇠·축 고정 여섯·잠듦)을 읽고 쓰고 힘·충격량을 준다.
  확인: `Physics3DWorld` 의 `TestForcesAndImpulses`, 에디터 `TestForcesAndImpulsesReachA3DBody`(핸들로: 힘 12 → 0.1, 충격량 3 → 1.5, 중심 밖 충격량 → 각속도 (0, -3, 0)).
  뮤테이션 여섯이 모두 잡혔다(커널의 힘·충격량 버림·질량 중심 보정 빼기·어댑터가 힘을 먹이지 않음·컴포넌트가 모멘트를 잃음·잠듦 되쓰기 빼기). 잠듦 되쓰기는 처음에 살아 바닥에서 잠드는 상자를 시험에 더해 잡았다.

- **D-419. 3D 물리 워커는 Jolt 의 스레드 풀이고 `Build.PhysicsThreads` 를 따른다 - `JBroTask` 위가 아니다.** (2026-11-20, physics3d-plan §3 의 5 단계·§3.5)
  Updates: D-415(§2.3 의 "`JBroTask` 위에 잡 시스템"), D-223(물리 스레드 설정을 3D 에도). 사용자 지시("권고안대로, 장기적으로 건강한 구조").
  (1) `TaskManager` 는 공개 함수가 메인 스레드 전용이고 넣을 때마다 묶음을 힙에 만든다. Jolt 는 워커 안에서 스텝마다 잡을 수십 개 만든다 - 그 위에 세우면 메인 전용 계약과 프레임 경로 힙 금지를 둘 다 어긴다.
  2D 처럼 물리 전용 워커를 두되, 직접 짜지 않고 Jolt 가 그 잡 모양에 맞춰 둔 `JobSystemThreadPool` 을 쓴다(시작할 때만 할당, 그 할당도 커널의 훅을 지난다).
  (2) 커널 `World::SetWorkerCount`·`RecommendWorkerCount`(256 마다 하나, 코어 - 1·16 상한). 실측: 상자 1000 개 60 스텝이 5172 ms → 워커 넷 1174 ms.
  (3) 빌드 캔버스를 세는 길을 `JBroHost::SumBuildCanvasWork` 로 떼어 2D·3D 가 함께 쓴다. 3D 의 `PhysicsThreads3D.h` 와 `Framework3D::SetPhysicsWorkerCount`, 에디터·게임 빌드·게임 호스트 연결.
  확인: `Physics3DWorld` 의 `TestWorkersSpeedUpALargePile`, 에디터 `TestThePhysicsThreadsSettingReachesPlayIn3D`(2D 의 같은 시험도 지난다).
  뮤테이션 넷이 모두 잡혔다(커널이 워커를 세우지 않음·어댑터가 수를 넘기지 않음·에디터가 3D 설정을 먹이지 않음·3D 추천을 2D 기준으로). Physics3DWorld·Physics2D 둘·EditorApplication 전체가 지나고, 게임 호스트 2D·3D 구성이 빌드된다.

- **D-418. 캔버스 뷰가 3D 콜라이더를 그리고, 메시 콜라이더가 선다 - `convex` 칸과 껍질, 빈 `meshId` 는 렌더러의 메시.** (2026-11-20, physics3d-plan §3 의 4 단계·§3.4)
  사용자 결정 둘: (1) `Collider3D.convex` - 켜면 볼록 껍질로 어떤 몸에도, 끈 채 움직이는 몸·트리거에 붙으면 껍질로 바꾸고 경고 한 번. (2) 빈 `meshId` 는 같은 오브젝트의 `MeshRenderer3D` 메시.
  Updates: D-416(콜라이더 모양에 `Mesh`), D-395(해석 패스의 `meshId`/`mesh` 짝).
  (1) 커널: 볼록 껍질·삼각형 메시 도형(메시는 정적 몸만). (2) 엔진 메시는 바깥에서 시계가 앞면(D-108)이고 Jolt 는 반시계만 막는다 - 처음에 그대로 넘겨 공이 정육면체 바닥을 뚫었다.
  공용 `GatherColliderMesh` 가 감기를 뒤집는다. (3) 물리 어댑터와 캔버스 뷰가 같은 `FindColliderMeshSource`·`GatherColliderMesh` 로 메시를 찾고, 어댑터는 메시·세대·크기가 바뀔 때만 다시 읽는다.
  (4) 캔버스 뷰의 콜라이더 단추가 3D 에도 서서 상자·구·캡슐·메시를 2D 와 같은 색의 선으로 그린다.
  확인: `Physics3DWorld` 열하나, 에디터 `TestMeshCollidersIn3D`·`TestTheCanvasViewDrawsColliders3D`(physics3d-plan §3.4).
  (5) 단일 `Raycast` 가 삼각형의 뒷면도 맞았다(설정 없는 Jolt 길) - 메시 상자 안에서 쏜 반직선이 윗면 안쪽에 걸리고 `RaycastAll` 과도 달랐다. 이제 볼록은 속이 찬 것, 삼각형은 뒷면을 맞지 않는다.
  뮤테이션 아홉 중 여덟이 잡혔다. 처음에 `convex` 무시가 살아(시험의 볼록 상자가 움직이는 몸이라 어차피 껍질이었다) 공중의 정적 정육면체 둘(볼록 켬·끔) 안에서 위로 쏘는 반직선을 더해 잡았다.
  살아남은 하나는 모델 메시의 감기 뒤집기다 - 시험이 빌트인 메시만 쓴다(빌트인 쪽 뒤집기는 잡힌다, 둘은 같은 함수). 넓은 묶음(Physics3DWorld·BuiltinComponentProperty·CanvasFile·Framework3DSystem·
  ScriptHotReload·EditorApplication 전체·UserScenario)이 지난다 - UserScenario 의 클립보드 시험도 이번에는 지났다.

- **D-417. 3D 스크립트가 충돌·트리거 훅과 물리 질의를 받는다 - 2D 와 같은 이름이고, 잠든 접촉은 끝이 아니다.** (2026-11-19, physics3d-plan §3 의 3 단계·§3.3)
  Updates: D-363(`GameScript3D` 의 훅), D-224(3D 서비스·시스템 컨텍스트), D-416.
  (1) `GameScript3D::OnCollisionEnter/Stay/Exit`·`OnTriggerEnter/Stay/Exit(const Collision3D&)`, `Service::Physics3DService`(`Raycast`·`RaycastAll`·`OverlapSphere`·`OverlapBox`·`SphereCast`·`BoxCast`, 마스크 기본 전부),
  `System::IPhysics3DSystem`, 값 타입 `Collision3D`·`RaycastHit3D`. 판번호 `Framework3DSystemContextAbiVersion` 2·`Framework3DServiceContextAbiVersion` 4.
  (2) 커널이 바디 쌍마다 시작·유지·끝을 모은다. Jolt 는 바디가 잠들 때 접촉을 "제거" 로 알려 처음에는 바닥에 놓인 상자가 잠드는 순간 끝이 나왔다 - 제거는 스텝 뒤에 가려 잠든 쌍으로 둔다.
  정적 바디는 Jolt 에서 늘 활성이 아니라 잠듦 판단에서 뺐다. 지운 바디의 접촉은 커널이 끝으로 만든다.
  (3) 움직이는 오브젝트의 트리거만 정적·키네마틱 몸과의 겹침을 본다(`triggerSeesStatic`) - 정적인 트리거와 정적인 바닥은 2D 처럼 만나지 않는다.
  (4) 어댑터가 스텝 뒤 끝 → 시작 → 유지 차례로 훅을 부르고, 질의는 마지막 스텝의 바디를 본다(2D 와 다른 점, physics3d-plan §4).
  확인: `Physics3DWorld` 열, `ScriptHotReload` 의 `TestA3DScriptHearsCollisionsAndQueries`(3D 시험 DLL 의 `ProbeContact3D`).
  뮤테이션 열다섯 중 열넷이 잡혔다. 처음 돌림에서 넷이 살아 시험을 보강했다 - 바닥에도 듣는 스크립트(`ProbeListener3D`)를 붙여 양쪽이 상대를 아는지, 상자 아래로 삐져나온 트리거 구로
  움직이는 트리거가 정적인 바닥을 듣는지 본다(트리거는 콜라이더 쌍마다라 들어감 3·나감 2 다). 하나(빌드가 실행 파일 잠김으로 멈춘 변이)는 다시 돌려 잡혔다.
  살아남은 하나는 유지 사건의 법선을 A 쪽으로 돌리는 줄이다 - 유지 법선까지 보게 했지만 Jolt 가 유지 콜백에서도 시작 콜백과 같은 차례로 바디를 주어 쓰이지 않는다. 지키는 코드로 둔다.
  넓은 묶음(Physics3DWorld·Physics2D 둘·BuiltinComponentProperty·CanvasFile·Framework3DSystem·ScriptHotReload·ScriptDLLLoader·ScriptModuleEntry·EditorApplication 전체)이 지난다.
  UserScenario 는 시나리오 E 의 Ctrl+C 클립보드 시험 하나가 떨어진다 - 이 PC 의 OS 클립보드가 지금 쓰지도 읽지도 못한다(PowerShell `Set-Clipboard` 뒤 `Get-Clipboard` 가 빈 값). 3D 물리와 닿지 않는 2D 글자 칸 시험이다.

- **D-416. 3D 물리 컴포넌트와 어댑터 - 에디터에서 재생하면 3D 오브젝트가 떨어져 선다. 한 오브젝트의 콜라이더 여럿은 2D 처럼 받는다.** (2026-11-19, physics3d-plan §3 의 2 단계·§3.2)
  Updates: D-53(3D 물리 컴포넌트의 골격), D-233(`PhysicsLayerMask` 를 Core 로), D-415.
  (1) 사용자 결정("2D 처럼 여럿"): 한 오브젝트의 고체 `Collider3D` 는 그 바디 하나의 복합 도형, 마찰·반발은 콜라이더마다(커널이 잎 도형 userData 에 싣고 접촉 콜백이 섞는다),
  트리거는 저마다 키네마틱 센서 바디. 레이어·마스크는 Jolt 가 바디마다 하나라 첫 고체 콜라이더의 값이다(physics3d-plan §4 의 열림).
  (2) 컴포넌트를 2D 이름으로: `Rigidbody3D`(열넷)·`Collider3D`(열, 모양 Box·Sphere·Capsule). 핸들 `Get/SetVelocity` → `Get/SetLinearVelocity`, 각속도를 더했다. 크기는 월드 크기를 곱한다.
  (3) `PhysicsLayerMask`·`PhysicsLayerCount`·`AllPhysicsLayers` 를 Core(`Types/PhysicsLayerMask.h`·`Reflection/PhysicsLayerMaskReflection.h`)로 옮겼다. 타입 이름은 그대로다.
  `jbroc` API 목록의 정의 자리를 새 헤더로 고쳤다(옛 자리를 가리켜 스크립트 시험 빌드가 멈췄다).
  (4) 커널: 도형 여럿·도형마다의 표면·`SetShapes`·`SetBodyProperties`(바꾸면 깨운다). (5) 어댑터 `System::Physics3DSystem`(Framework3DSystem, 고정 스텝, 2D 어댑터와 같은 동기화 규칙)을 `Framework3D` 가 세운다.
  에디터·게임 호스트(3D)가 `JBroPhysics3D`·`Jolt` 를 링크한다.
  확인: `Physics3DWorld` 여덟, 에디터 `TestPlayingRunsPhysicsAndStoppingPutsItBackIn3D`(physics3d-plan §3.2).
  뮤테이션 열셋이 모두 잡혔다(처음 돌림에서 둘이 살아 시험을 보강했다 - 회전 고정 X 는 중력 없이 도는 상자를, 도형마다의 마찰은 닿지 않는 첫 도형이 마찰 0 인 복합 바디를 더했다.
  마찰 섞기 변이는 처음에 접촉 시작 콜백만 비워 이어지는 접촉 콜백이 같은 값을 다시 섞었다 - 섞는 줄 자체를 비워 잡았다). EditorApplication 전체·UserScenario·Physics2D 둘·CanvasFile·
  BuiltinComponentProperty·Framework3DSystem·ScriptHotReload 가 지난다(UserScenario 의 Ctrl+C 클립보드 시험이 한 번 실패했고 다시 돌리니 지났다 - 다른 프로세스가 클립보드를 쥐고 있던 것으로 본다).

- **D-415. 3D 물리 설계를 제안대로 확정하고, 커널 모듈 `JBroPhysics3D` 를 세운다.** (2026-11-19, physics3d-plan §2·§3 의 1 단계)
  사용자 확인("제안대로 진행"): physics3d-plan §2 의 층(Jolt 를 보는 커널 모듈 하나)·컴포넌트 필드(2D 이름)·`PhysicsLayerMask` 를 Core 로·싱글 스레드로 시작해 `JBroTask` 잡 시스템으로·
  충돌 훅과 `Physics3DService`·에디터의 콜라이더 그리기가 모두 확정이다. Updates: D-414.
  (1) 새 Tier E 모듈 `Modules/JBroPhysics3D`(JBroCore 와 Jolt 에만 기댄다). 공개 헤더 `JBro/Physics3D/World.h` 는 Jolt 를 모르고, Jolt 헤더는 `Source/` 의 두 파일만 본다(ProjectRule 의 모듈 표).
  `World`: 상자·구·캡슐(`offset`)·종류·질량(관성은 도형에서)·중력 배율·감쇠·마찰·반발·트리거·축 고정·잠듦·`layer`/`mask`·userData, 자세와 속도 읽고 쓰기, 중력, `Step`.
  (2) 2D 의 32 비트 `layer`·`mask` 는 Jolt 의 16 비트 오브젝트 층에 들어가지 않아 (layer, mask, 움직이는가) 조합마다 번호를 매기는 고정 표로 거른다. 모든 축을 고정한 동적 바디는 키네마틱으로 받는다.
  (3) **할당:** 깨어 있는 몸이 움직이면 Jolt 의 브로드페이즈 재구성이 스텝마다 둘씩 할당한다(호출 스택으로 확인, Jolt 의 구조). 할당 훅 뒤에 크기 칸 재사용 풀(16 B~64 KiB, 잠금 하나)을 두어
  스텝 중 OS 힙 할당을 0 으로 했다(상자 20 개 120 스텝: 훅 240, 힙 0). 잠든 더미에서는 처음부터 0 이라 시험은 상자를 잠들지 못하게 해서 잰다.
  (4) 시험 묶음 `Physics3DWorld` 여섯이 지난다. 뮤테이션 열 중 여덟이 잡혔다(질량·층 거르기·트리거·축 고정·중력 배율·offset·지운 번호·풀 재사용).
  살아남은 둘: 볼록 반지름 줄이기 - Jolt v5.7 의 `BoxShape` 가 스스로 줄이므로 같은 동작이라 커널 코드를 걷어냈다. 정적 바디를 움직이는 층에 넣기 - 정적끼리는 Jolt 가 짝을 만들지 않아 결과가 같고 브로드페이즈 비용만 다르다.
  Jolt 는 상자를 `mPenetrationSlop`(0.02)만큼 겹친 채 세운다 - 0.5 높이 상자가 0.48 에 선다.

- **D-414. 3D 물리의 커널은 Jolt Physics 다 - 엔진이 보이는 모양은 2D 물리를 따른다.** (2026-11-19, todo-3d 우선순위 9, physics3d-plan)
  사용자 결정("Jolt 로 가자"). 비교한 것: 직접 짜기(GJK/EPA·3D 접촉 다양체·쌓기 안정·CCD 를 처음부터 - 가장 오래 걸린다), Jolt(MIT, 잡 시스템과 할당 훅, 웹·안드로이드),
  PhysX 5(BSD-3, 기능이 가장 많지만 빌드가 무겁고 웹이 어렵다), Bullet(zlib, 개발이 거의 멈췄다).
  (1) 판은 v5.7.0 이다 - 나온 지 닷새였고 바로 앞 v5.6.0 을 권했지만 사용자가 최신을 골랐다. 태그 `v5.7.0`(커밋 `cf16769bb0ede9c45d57d06068ff0689e9702f5c`)의 `Jolt/` 와 `LICENSE` 만 받았다.
  (2) `ThirdParty/Jolt/Jolt.vcxproj` 는 `Jolt.cmake` 의 기본 목록 130 개를 C++17 정적 라이브러리로 빌드한다. 설정 매크로는 `JBro.Common.props` 의 `JBroJoltDefines` 한 곳(지금 비어 있음).
  솔루션에 넣었고 아직 아무 모듈도 링크하지 않는다. Debug x64 에서 경고·오류 없이 빌드됐다.
  (3) 설계(Jolt 를 보는 커널 모듈 `JBroPhysics3D`·2D 와 같은 컴포넌트 필드·`PhysicsLayerMask` 를 Core 로·싱글 스레드로 시작해 `JBroTask` 잡 시스템으로·충돌 훅과 `Physics3DService`)는 physics3d-plan §2 의 `[제안]` 으로 확인을 기다린다.

- **D-413. 기즈모 다듬기 - 3D 격자 스냅, 여럿을 돌리고 늘리면 주된 선택을 피벗으로, 시뮬레이션 뷰의 그림은 위젯으로.** (2026-11-19, todo-3d 우선순위 8)
  Updates: D-282(격자 스냅을 3D 에도), D-109(여럿을 고른 기즈모 편집), D-131(시뮬레이션 뷰). 월드/로컬 축 전환은 D-171 로 2D·3D 에 이미 있었다 - 할 일이 없었다.
  (1) **3D 격자 스냅.** 캔버스 뷰의 `GridStep` 이 3D 에서 바닥 격자의 간격(바라보는 점에서 한 유닛이 몇 픽셀인지로 고른 1·2·5·10 눈금)을 내고, 바닥 격자와 스냅이 그 값을 함께 쓴다.
  격자 스냅 단추를 3D 도구 막대에도 두고, 단추·Ctrl·15 도 회전은 2D 와 같다(`GizmoModel::SnapTranslation` 은 이미 세 축을 다뤘다). 시험용 `GetCanvasViewGridStep` 이 3D 에서도 값을 낸다.
  (2) **공통 피벗.** 여럿을 고르고 돌리거나 늘리면 주된 선택의 위치(기즈모가 선 자리)를 피벗으로 함께 돈다 - 전에는 저마다 제 자리에서 돌아 줄지어 놓은 것의 줄이 그대로였다.
  `GizmoEditing` 이 돌리기·크기에서도 위치를 뜨고(뜨지 못한 대상은 움직이지 않는다), 피벗에서의 거리를 Δq 로 돌리거나 주된 것의 축을 따라 같은 배로 늘려 월드 델타를 로컬로 쓴다.
  확정은 회전(또는 크기)과 위치를 한 묶음 커맨드로 올려 되돌리기 한 번이다. 2D 와 3D 가 같은 코드다. 피벗을 주된 선택으로 한 것은 "손잡이가 있는 점이 도는 점" 이 보이는 그대로라서다 -
  선택의 가운데를 피벗으로 쓰는 고르기는 열어 둔다(todo-3d "편집").
  (3) **시뮬레이션 뷰.** 바탕·레터박스·자리 잡기는 새 위젯 `Widget::ViewportImage`(그림과 패널의 사각형을 돌려준다), 겹쳐 쓰는 상태 줄은 `Widget::ViewportStatusLine` 이다. 패널에 `ImGui::` 호출이 남지 않는다.
  3D 카메라가 애매하다는 경고를 붙이려다 3D 는 `primary` 가 없으면 그리지 않는다는 것을 알았다(2D 는 첫 활성 카메라) - 경고는 2D 만 두고 todo-3d "편집" 에 열어 두었다.
  확인: 시험 `TestTheGizmoSnapsToTheGridIn3D`(3D 프로젝트에서 x 손잡이를 끌어 끄면 격자 밖, 단추를 켜면 바닥 격자의 선 위, y·z 그대로, 되돌리기 하나),
  `TestTurningSeveralObjectsTurnsThemAroundTheGizmo`(2D 에서 둘을 골라 고리를 끌면 주된 것은 제자리에서 돌고 따르는 것은 같은 각만큼 돌며 반지름 1 의 원 위로, 되돌리기 한 번에 둘 다, 크기는 거리도 같은 배).
  `TestTheSimulationViewLetterboxesTheGameInTheMiddle`(세로로 긴 게임 화면이 패널 높이를 채우고 양옆을 비우며 가운데 서고, 게임 입력의 사상이 그 사각형이다).
  3D 스냅 시험은 칸이 바닥 격자에 보이는 칸(원점에서 한 칸이 7~21 픽셀)인지도 본다. 묶음 EditorApplication·UserScenario·GizmoModel·LightGizmoModel·EditorGuide 가 지난다.
  뮤테이션 일곱 중 여섯이 잡혔다(3D 스냅 끄기·3D 칸을 2D 식으로·돌리기의 피벗 빼기·크기의 피벗 빼기·옮긴 위치를 커맨드에 넣지 않기·위젯이 패널을 그림 자리로 알리기).
  살아남은 하나는 위젯이 "그림 없음" 으로 알리는 것이다 - 그 값은 상태 줄의 글자("카메라가 없습니다")만 바꾸고, 그 글자를 읽는 시험이 없다.
  헤더 자기 완결 시험을 다시 생성해 그동안 빠졌던 헤더 여섯(`ModelDecoder`·`ModelImport`·`EditorHostArguments`·`LightGizmo3DModel`·`MeshMaterialLibrary`·`ScriptLogContext`)과 새 `Widget/Viewport.h` 가 들어갔다.

- **D-412. 3D 스크립트 DLL 을 실제로 싣고 돌린다 - 3D 시험 DLL 과 3D 게임 호스트 실측.** (2026-11-19, todo-3d 우선순위 7·10, cpp-script-plan §3.7)
  Updates: D-265(3D 는 `Load` 를 실제로 부르지 않았다 - §3.2 의 남은 것), D-363(3D 스크립트 런타임), D-404(3D 게임 빌드의 남은 것: 호스트).
  (1) 시험 DLL `Tests/ScriptModuleProbe3D/JBroScriptModuleProbe3D`(`JBroScriptDimension` 3D, 시험 실행 파일 옆에 빌드). 사용자 프로젝트와 같은 모양이다 - `<JBro/ScriptAPI.h>` 한 줄, `GameScript3D` 를 잇는 `ProbeMover3D`
  (`Speed` 필드, `OnUpdate` 에서 `Transform3D` 를 +X 로 `Speed × DeltaTime`, 같은 오브젝트의 `Light3D` 세기를 `Speed` 로), `JBRO_REGISTER_SCRIPT_3D`, `JBRO_SCRIPT_MODULE_3D()`. 시작·갱신 수를 내보낸다.
  (2) 시험 `ScriptHotReload` 의 `TestA3DProjectRunsItsScriptLibrary`: 에디터가 3D 프로젝트를 열며 DLL 을 싣고, 스크립트를 붙이고, 필드 기본값을 호스트 표로 읽고 고치고, 재생 4 틱에 큐브가 0.8 간 것(DLL 이 센 틱 × 속도 × 델타)과
  라이트 세기, 멈추면 되돌아온 캔버스, 캔버스 파일의 스크립트와 값, 닫으면 내려간 DLL 을 본다. 뮤테이션 넷 중 셋이 잡혔고 하나(`InitializePendingScriptSchemas` 빼기)는 C++ 스크립트에 같은 동작이다.
  (3) 3D 게임 호스트를 손으로 띄웠다(임시 시험은 커밋하지 않음): 새 3D 프로젝트의 시작 오브젝트에 스크립트를 붙여 구운 게임을 다른 자리로 옮겨 띄우니 라이트 받은 큐브가 시간에 따라 +X 로 움직였다(3 초·7 초 스크린숏).
  확인: ScriptHotReload·ScriptDLLLoader·ScriptModuleEntry·ScriptProject·Framework3DSystem·EditorApplication·UserScenario.

- **D-411. 깊이 텍스처는 프레임 슬롯마다 두지 않는다 - 패스 사이 쓰기 순서는 Vulkan RHI 가 배리어로 잡는다.** (2026-11-19, todo-3d 우선순위 6)
  Updates: D-106(깊이 텍스처, framework3d-plan §2.11 의 `[열림]`), D-288(크기마다 하나).
  (1) 지금 코드를 다시 읽었다. 깊이는 렌더 그래프(D-339)의 중간 텍스처이고 모든 패스가 `LoadOperation::Clear` 로 단다. Vulkan `BeginRenderPass` 는 지우는 첨부를 `UNDEFINED` 에서 옮기므로
  깊이를 다는 패스마다 출발 `ALL_COMMANDS`·`MEMORY_WRITE` 의 이미지 배리어가 나가고, 그 첫 동기화 범위는 큐에 먼저 제출된 모든 명령이다 - 같은 깊이를 쓰는 앞 뷰·앞 프레임의 쓰기를 이미 기다렸다.
  프레임마다 깊이를 따로 두면 메모리만 늘고(크기마다 프레임 수만큼) 순서는 어차피 이 배리어가 잡으므로 하지 않는다.
  (2) 규약상 남은 구멍은 `Load` 로 이어 그리는 첨부다. 이미 첨부 레이아웃이면 전이가 없어 두 렌더 패스 사이 쓰기 순서가 정해지지 않는다 - 깊이는 지금 `Load` 를 쓰는 곳이 없고, 색은 많다.
  `VulkanDevice::OrderImage`(레이아웃을 바꾸지 않는 배리어, 스테이지·접근은 `FillTransition` 과 같다)를 두고, `BeginRenderPass` 가 색·깊이 첨부의 출발 레이아웃이 이미 첨부 레이아웃이면 그것을 건다.
  D3D12·D3D11 은 렌더 타깃·깊이 쓰기가 제출 순서로 정렬되어 바꿀 것이 없다.
  확인: Vulkan 검증 레이어의 동기화 검증(`VK_KHRONOS_VALIDATION_VALIDATE_SYNC`)을 켜고 MeshPixel·VulkanSmoke·SpritePixel·PostProcessPixel·Light2DPixel·RenderGraph·Material·Compute·Subresource·TextureBinding·ConstantBuffer·RenderTargetFormat 을 돌려 해저드 0, 검증 오류 0.
  임시 시험(커밋하지 않음)으로 읽지 않고 12 프레임을 연달아 그리고 두 레이어 뷰가 한 깊이를 나눠 쓰게 해도(풀의 깊이는 크기마다 하나) 0 이었다.
  **관측하지 못한 것**: 동기화 검증은 켜져 있었다(배리어의 출발 단계를 비우는 대조 변이에서 해저드 20 을 냈다). 그런데 깊이 전이를 빼는 변이나 깊이를 `Load` 로 바꾸는 변이처럼 렌더 패스 사이의 배리어를 없애도 해저드를 내지 않았다 -
  이 SDK(1.4.363.1)의 동기화 검증이 동적 렌더링 인스턴스 사이의 첨부 접근을 보지 않는 것으로 보인다. 그래서 `OrderImage` 를 빼는 변이를 잡는 시험은 없다. 근거는 규약(렌더 패스 인스턴스 사이에 암묵 순서가 없다)이고, 같은 레이아웃 배리어가 유효 사용인 것은 검증 레이어가 조용한 것으로 봤다.
  곁에서 본 것: `RenderGraph` 묶음의 `TestTimestampsArriveAfterTheFrame` 이 이 변경 전 main 에서도 "a finished frame's timestamps must be readable" 로 두 번 실패한다(이 일과 무관, 따로 본다). Light2DPixel 의 CRT 할당 시험은 동기화 검증 레이어를 켜면 레이어의 할당을 세어 실패한다 - 끄면 지난다.

- **D-410. 캔버스 뷰가 3D 라이트를 표시하고 손잡이로 고친다 - 2D 의 라이트 기즈모와 같은 길이다.** (2026-11-19, lighting3d-plan 3 단계)
  Updates: D-298(라이트·카메라 표시를 3D 에도), D-304(인스펙터에서 고른 라이트의 손잡이를 3D 에도).
  (1) `LightGizmo3DModel`(Editor/Gizmo): 손잡이 셋(`range`·바깥 각·안쪽 각)의 월드 자리, 끌기를 화면 좌표로 재는 `DragRange`(점광은 화면 거리, 스포트는 축에 내린 거리를 1 유닛의 화면 길이로)·`DragAngle`(축과 마우스의 각 × 2, 0..179),
  `range` 0(끝없음)은 5 유닛으로 그리고 잡는다. 3D 의 깊이를 마우스 하나로 정할 수 없어 화면에서 잰다.
  (2) 캔버스 뷰: `DrawObjectMarkers3D` 가 `Light3D`(빛의 색 전구)·`Camera3D` 오브젝트에 2D 와 같은 표시를 투영해 그린다. `DrawLightEditor3D` 는 인스펙터에서 고른 `Light3D` 에 점광은 세 축 평면의 `range` 원, 스포트는 축·끝의 바깥·안쪽 원·꼭짓점에서 네 모서리,
  방향광은 화살표를 그리고, 손잡이를 끌면 그 필드에 바로 쓰고 놓을 때 되돌린 뒤 `SetPropertyCommand` 하나로 올린다(2D `CommitLightField` 를 필드 이름을 받게 고쳐 함께 쓴다). 라이트 손잡이를 가리키거나 끄는 동안 기즈모와 3D 집기가 마우스를 양보한다(`LightHandleHot`).
  시험을 위해 `EditorApplication::CanvasViewWorldToScreen3D` 를 더했다.
  확인: 모델 시험(포즈·손잡이 자리·끝없는 라이트·끌기 셈·필드 이름), 시나리오 L(원격의 시나리오 E 는 글자 입력이라 L 로 이름 지었다) - 바닥·상자·구에 해·환경광·스포트·점광을 두고, 전구 표시를 눌러 점광을 고르고, 스포트의 바깥 각 손잡이를 축에서 멀리 끌어 각이 넓어지고(커맨드 하나, 선택 그대로) 되돌리고,
  축 끝 손잡이를 끌어 `range` 가 늘고 되돌리고, 실행해 게임 화면에서 점광을 끄면 픽셀이 바뀐다(48956). 스크린숏 l01~l06 으로 표시·구·원뿔·넓힌 원뿔·게임 화면을 봤다.
  뮤테이션 일곱이 모두 잡힌다: 각을 두 배 하지 않음·바깥 각 손잡이가 안쪽 원에·스포트 range 가 화면 거리·패널이 손잡이를 가리키지 않음·끌기를 커맨드로 올리지 않음·range 끌기가 각에 씀·3D 라이트 편집을 부르지 않음.
  넓은 묶음 LightGizmoModel·UserScenario·EditorApplication·MeshPixel·Framework3DSystem 이 지난다.

  처음 실패: 시험의 3D 투영이 `m_hasLastRect` 를 봤는데 그것은 3D 에서 늘 거짓이었다 - 그린 사각형을 직접 본다.

- **D-409. `Light3D` 컴포넌트가 선다 - 시스템이 담고 브리지가 레이어 뷰마다 내며, 새 3D 프로젝트는 기본 빛과 같은 라이트 오브젝트로 시작한다.** (2026-11-19, lighting3d-plan 2 단계)
  Updates: D-407 (3)(시작 오브젝트), D-390 의 새 프로젝트 시작 오브젝트(카메라·큐브에 `Light` 를 더함).
  (1) `Component::Light3D`(`type`·`color`·`intensity` Clamp 0..100·`range` Clamp 0..1000, 0 은 끝없음·`innerAngle`/`outerAngle` 전체 각 Clamp 0..179)와 `Light3DType`(`Ambient`·`Directional`·`Point`·`Spot`, 렌더러 `Light3DKind` 와 같은 차례).
  렌더링 갈래, 한 오브젝트에 여럿(2D `Light2D` 와 같다). 스크립트 핸들 `Handle::Light3D`(Get/Set 여섯)와 프렐류드, 새 스크립트 창의 필드 타입 `Light3D`(3D 만).
  (2) `Light3DSystem`(차례 400)이 켜진 라이트를 `RenderWorld3D`(라이트 256)에 담는다. 감춘 레이어는 빼고, 트랜스폼이 없거나 꺼진 라이트는 환경광만 담는다. 방향은 월드 회전으로 돌린 로컬 -Z.
  브리지(`PushLights`)는 레이어마다 연 뷰 모두에 같은 목록을 낸다(라이트는 레이어를 가리지 않는다). 색 × 세기를 넘기고 각은 전체 각 그대로 라디안으로. 캔버스 뷰는 에디터에서 숨긴 오브젝트의 라이트를 뺀다.
  (3) 새 3D 프로젝트의 시작 오브젝트에 `Light`(자리 (2, 4, 2), -Z 를 기본 빛의 방향으로 돌린 회전)를 두고 `Directional` 0.75 와 `Ambient` 0.25 둘을 붙인다 - 그림이 라이트 기능 전과 같다.
  확인: 위에서 직교로 본 바닥(y = -0.5)에서 시작 라이트와 같은 한 쌍이 기본 빛과 바이트 차 2 안, 감춘 레이어의 라이트는 꺼짐, 점광·스포트(회전으로 아래를 봄)가 셰이더 식의 CPU 판과 같음, 트랜스폼 없는 점광은 빛이 없음,
  캔버스 파일로 쓰고 새 캔버스에 읽어 값과 그림이 바이트까지 같음(세 백엔드). 시나리오 D 가 새 프로젝트의 `Light` 와 두 라이트·방향을 본다.
  뮤테이션 여덟이 모두 잡힌다: 감춘 레이어의 라이트가 남음·+Z 로 빛남·세기 빠짐·브리지가 라이트를 안 냄·각을 반으로 넘김·자리 없는 라이트를 원점으로·시작 환경광 0·시작 방향광이 곧바로 아래.
  처음에는 "자리 없는 라이트를 원점으로" 가 두 번 지났다 - 시험에 트랜스폼 없는 라이트가 없었고, 더한 뒤에는 원점이 바닥 평면 위라 그 빛이 바닥을 스치기만 했다. 바닥을 반 유닛 내려 잡았다.
  넓은 묶음 MeshPixel·Framework3DSystem·EditorApplication·UserScenario·ScriptProject·Package·GameHost·D3D12Smoke·AudioIntegration 이 지난다.
  이 기계에서 겪은 것: 시험 실행 파일(`Build/x64/Debug/JBroTests.exe`, OneDrive 아래)이 돌고 난 직후 링크가 LNK1168 로 막히는 일이 있다 - 도는 프로세스는 없었다. 실행 파일을 다른 이름으로 옮기고 다시 링크하면 된다.

- **D-408. 렌더러가 뷰마다 3D 라이트를 받아 메시 셰이더의 라이트 루프로 그린다. 라이트가 없는 뷰는 기본 빛 블록이다.** (2026-11-19, lighting3d-plan 1 단계)
  Updates: D-399 (1)(`Standard` 의 고정 방향광이 셰이더 상수에서 렌더러의 기본 빛 블록으로 옮겨 갔다), D-407 의 2.3.
  (1) `Light3DSubmit`(종류·월드 자리·나아가는 방향·색×세기·`range`·원뿔 전체 각 둘)을 `SubmitLight3D(s)` 로 뷰 안에서 낸다. `Ambient` 는 뷰의 환경광에 더하고, 나머지는 GPU 모양(64 B: 자리와 range, 방향과 종류, 색, 원뿔 scale·offset)으로 프레임 배열에 담는다.
  뷰 하나에 `Renderer::MaxLights3DPerView`(64, 셰이더 배열 길이), 프레임에 `RendererConfig::maxLights3D`(1024)를 넘는 것은 버리고 센다(`droppedLight3DCount`). 원뿔은 반각의 cos 으로 glTF 의 scale·offset 을 CPU 에서 셈한다.
  (2) 메시 패스는 빛을 받는 파이프라인을 걸 때 뷰의 라이트 블록(b2, 4112 B)을 `ConstantRing` 에 올려 묶는다 - 렌더러가 링을 쓰는 첫 자리다. 링은 뷰 수 × 블록(정렬로 올린 4352 B)이다.
  앞에 올린 블록과 라이트 수까지의 바이트가 같으면 그 구간을 다시 묶는다(레이어마다 뷰가 열려 같은 라이트를 다시 낸다). `Unlit` 파이프라인은 b2 를 선언하지 않는다.
  (3) 뷰에 3D 라이트가 하나도 없으면(`Ambient` 도) 렌더러의 기본 빛 블록이다 - 라이트 기능 전의 셰이더 상수(빛 쪽 (0.4, 0.8, 0.45) × 0.75, 주변광 0.25)를 그대로 옮긴 것이라 지금까지의 그림이 같다(메시 픽셀·3D 게임 빌드의 바이트 비교가 그대로 지났다).
  (4) 셰이더(`BuiltinMesh.hlsl` 의 `PSMain`)는 라이트 수만큼 돌며 방향광은 제 방향, 점광·스포트는 거리 제곱 × glTF 창 `saturate(1 - (d²/range²)²)`(range 0 은 창 없음) × 원뿔 `saturate(cos·scale + offset)²` 를 곱하고, 거리는 0.01 아래로 내려가지 않는다. 환경광은 기본색 × 환경광 × 차폐다.
  확인: 위에서 직교로 본 바닥에서 라이트 없음(기본 빛)·환경광만·기운 방향광·점광(range 밖은 검다)·스포트(바깥 각 밖은 검다)·넷을 함께·한 프레임 두 뷰의 제 라이트·같은 라이트의 다음 뷰·70 개 중 6 개 버림을, 셰이더 식의 CPU 판(`ExpectLit`)과 여덟 자리에서 견준다. 세 백엔드, 검증 레이어 조용함.
  뮤테이션 아홉이 모두 잡힌다: range 창 없음·원뿔 제곱 없음·방향광이 방향을 무시·환경광 항 고정·모든 뷰가 기본 빛·환경광이 기본 빛을 끄지 않음·다음 뷰가 첫 블록을 다시 씀·원뿔이 전체 각·뷰 상한 없음.
  처음에는 "원뿔 제곱 없음" 이 지났다 - 견주는 자리 중 안쪽 각과 바깥 각 사이의 띠에 든 것이 없었다. 축에서 0.94 유닛 자리(55, 32)를 더해 잡았다.
  넓은 묶음 MeshPixel·Framework3DSystem·BuiltinShader·RendererContract·D3D12Smoke·EditorApplication·UserScenario·TextRender·Light2D 가 지난다.

- **D-407. 3D 조명은 `Light3D` 컴포넌트 하나에 종류 넷(`Ambient`·`Directional`·`Point`·`Spot`)이고, 거리 감쇠는 glTF 권장식, 라이트가 없는 뷰는 지금의 고정 빛이다.** (2026-11-19, todo-3d 우선순위 5)
  사용자와 정했다(사용자: "다 추천안대로"). 그 전에 Unity·Unreal·Godot·glTF `KHR_lights_punctual` 을 찾아 견줬다 - 표와 출처는 `lighting3d-plan.md` §1.2.
  (1) 2D 의 `Light2D` 와 같은 모양이다(2D `Global` = 3D `Ambient`, 원뿔은 **전체** 각 `innerAngle`·`outerAngle`, 색·`intensity`). 세 엔진 모두 환경광은 라이트 종류가 아니지만 2D 와 같은 모양을 앞에 두었다 - 하늘 상자가 오면 다시 본다.
  (2) 거리는 `range` 하나와 glTF 식 `clamp(1 - (d/range)^4, 0, 1) / d^2` 다(2D 의 안·밖 반지름과 다르다 - 선형은 PBR 과 어색하고 glTF 와 같으면 모델의 라이트를 그대로 옮긴다). `range` 0 은 무한.
  (3) 뷰에 `Light3D` 가 하나도 없으면 지금의 고정 방향광·주변광이다 - 게임도 같다(Godot 는 에디터만 그렇다. 여기는 에디터와 게임이 같은 그림이어야 한다, D-404). 새 3D 프로젝트의 시작 오브젝트에 방향광 하나를 둔다.
  (4) 포워드, 뷰마다 b2 상수 블록에 라이트 최대 64 를 담아 모두 돈다. 넘치면 버리고 센다. 클러스터는 재 본 뒤.
  (5) 그림자와 `castShadows` 필드는 그림자 단계에서 더한다.
  단계는 렌더러 → 컴포넌트·시스템·스크립트 핸들·시작 오브젝트 → 에디터 기즈모다(계획 §3).

- **D-406. 로컬 main 과 원격 main 을 하나로 합친다 - 원격의 결정 D-335~D-352 는 D-388~D-405 로 옮기고, 3D 메시는 원격의 모델 임포트로, 머티리얼은 두 갈래(셰이더 머티리얼·표준 머티리얼)를 나란히 둔다.** (2026-11-19, [main-merge-plan.md](./main-merge-plan.md))
  사용자 지시: "일단 메인에 올리는걸 최대한으로", "불칸은 됐어". 사용자 결정: 브랜치 `main-merge`·백업 `local-main-backup`, `script-qa-fixes` 를 같이 넣는다, 재질은 "나란히 두고 화면 말은 머티리얼", 시험이 지나면 원격 main 에 푸시.
  Updates: D-366(로컬 glTF 메시 에셋 - 모델 임포트 D-391 로 대신), D-347·D-348(셰이더 머티리얼의 C++ 이름), D-399~D-404(표준 머티리얼의 렌더러 API 이름), D-367(빌트인 메시의 빛 식), D-340·D-405(같은 Vulkan 탐침 일).
  (1) **갈래**: 2026-10-15 `7e855869` 뒤로 로컬 main 135 커밋(`71f2e0ff`), 그 위의 `script-qa-fixes` 28 커밋(`b29233fd`, D-371~D-387), 원격 main 22 커밋(`60631437`)이 따로 쌓였다.
  병합은 `script-qa-fixes` 끝에서 딴 `main-merge` 에 원격 쪽을 합쳤다. 로컬 135 커밋은 합치기 전에 원격 브랜치 `local-main-backup` 으로 올렸다(그 전에는 이 PC 디스크에만 있었다).
  (2) **결정 번호**: 원격의 D-335~D-352 는 로컬의 같은 번호와 모두 다른 결정이었다. 원격 쪽을 +53 해 D-388~D-405 로 옮긴 준비 커밋(`55ff6922`)을 먼저 만들고 그것을 합쳤다 - 트리 안의 인용 257 곳(72 파일)이다.
  커밋 메시지의 옛 번호는 그대로다(히스토리를 다시 쓰지 않는다). 대응표는 아래 (7) 과 main-merge-plan §4.1.
  (3) **3D 메시**: `.gltf .glb .obj .fbx` 는 원격의 `Model` 에셋이고 메시·재질·내장 그림이 하위 에셋이다(D-391). 로컬의 glTF 직독(`MeshFile`·`MeshAssetData`·`IAssetSource::ReadSibling`·`MeshAsset` 묶음)은 뺐다 - 같은 확장자를 두 에셋 타입이 받을 수 없다.
  잃은 동작: 노드 변환을 메시에 구워 넣던 것(원격은 메시를 제 좌표로 두고 노드를 `ModelNode` 에 든다). 로컬의 3D 머티리얼 시험(`TestAMeshMaterialDrawsIn3D` 류)은 모델의 하위 메시를 쓰게 고쳤다.
  메시 정점은 원격의 48 B(위치·법선·UV·탄젠트)다. `MeshLibrary`·빌트인 도형 다섯은 원격판 그대로다.
  (4) **머티리얼 두 갈래**: 둘 다 `.jmat` 이고 `Material` 에셋이며, 글자로 가른다(`IsStandardMaterialText` - 맨 앞 칸의 `Material:` 키가 있으면 표준).
  셰이더 머티리얼(D-347, 사용자 `.hlsl` + 자리 + 파라미터)은 렌더러의 `RegisterMaterial(ShaderMaterialDesc)`·그래픽 모듈의 `MaterialLibrary`·`MeshSubmit::material` 이고,
  표준 머티리얼(D-399, 빌트인 `Standard`·`Unlit`)은 `RegisterMeshMaterial(MeshMaterialDesc)`·3D 프레임워크의 `MeshMaterialLibrary`·`MeshSubmit::meshMaterial` 이다(원격의 이름에서 바꿨다 - 같은 이름이 두 뜻이었다).
  에셋 시스템의 `MaterialData` 가 둘을 함께 든다(`standard`·`desc`·`text`). 메시는 칸이 셰이더 머티리얼이면 그것으로, 아니면 표준 머티리얼(칸 → 메시의 재질 → 기본) 차례로 그린다.
  에디터: `새 머티리얼` 은 셰이더 머티리얼, `새 표준 머티리얼` 은 표준 머티리얼이다(`CreateStandardMaterialAsset`). 화면 말은 "머티리얼" 로 맞췄다(원격의 "재질" 세 줄을 바꿨다).
  인스펙터는 에디터가 표준 머티리얼로 읽은 것이면 표준 블록을, 아니면 셰이더 머티리얼 화면을 그린다. 같은 일을 하는 커맨드 둘(`SetAssetFileCommand`·`SetAssetSourceCommand`)은 그대로 두었다 - 남은 일.
  (5) **빌트인 메시 셰이더**: 원격의 `Standard`(PBR)·`Unlit` 에 로컬의 `Light3D` 블록을 이었다. 블록 자리가 겹쳐 머티리얼 블록 b1, 라이트 블록 b2 로 옮겼다(셰이더 머티리얼의 `JBroLights` 도 b2 다).
  라이트가 있는 뷰는 라이트마다 GGX·Lambert 를 더하고 환경광은 기본색 × 차폐에 곱한다. 라이트가 없으면 원격의 고정 방향광(0.75)과 주변광(0.25)이다. 방향광의 방향은 셰이더가 단위로 맞춘다.
  출력은 원격대로 sRGB 로 싼다. 로컬의 빌트인 메시는 `틴트 × JBroMeshLight` 였으므로 그 값을 적은 로컬 시험(`PostProcessPixel` 의 메시·라이트·HDR 셋)은 CPU 식 `StandardGrey` 와 견주게 고쳤다.
  렌더 그래프의 메시 패스가 두 갈래를 다 그린다 - 정렬 열쇠의 위 16 비트가 머티리얼(셰이더 머티리얼은 0x8000 비트)이다. 정점 셰이더 출력의 탄젠트는 맨 뒤라 셰이더 머티리얼의 `JBroMeshInput` 차례가 그대로다.
  (6) **그 밖의 겹침**: 패키지 블롭 번호는 5 `CompiledShader`·6 `CookedMesh`(원격 모양)·7 `CookedMaterial`(개수 8). Vulkan 탐침 시험(로컬 D-340, 원격 D-405)은 원격판을 남겼다(형식 없는 쓰기로 구운 SPIR-V 셋이 달랐다).
  시험 호출은 원격의 `JBRO_CASE` 로 모두 감쌌다(로컬이 더한 묶음 포함). 스크립트 API 정의 표는 원격의 닻 형식(D-393)으로 로컬의 2,009 행을 기계로 옮겼다(분기점 표를 같은 방법으로 옮겨 원격 표와 한 줄도 다르지 않음을 먼저 확인했다).
  빌트인 셰이더는 이 PC 의 Vulkan SDK 1.4.350.0 으로 다시 구웠다 - 메시 셰이더 밖의 생성 헤더는 바이트가 같았다.
  (7) **번호 대응표**(원격 → 통합): D-335→D-388, D-336→D-389, D-337→D-390, D-338→D-391, D-339→D-392, D-340→D-393, D-341→D-394, D-342→D-395, D-343→D-396,
  D-344→D-397, D-345→D-398, D-346→D-399, D-347→D-400, D-348→D-401, D-349→D-402, D-350→D-403, D-351→D-404, D-352→D-405. 로컬의 D-335~D-387 은 그대로다.
  (8) **같은 날 원격에 3D 라이트가 더 올라왔다**(D-407~D-409, 원격의 D-353~D-355 를 옮긴 번호). 사용자 결정 "원격 Light3D 로 합치기" 대로 로컬의 `Light3D`(D-367)를 대신했다 - 컴포넌트·핸들·시스템·렌더러의 라이트(종류 넷·glTF 감쇠·뷰마다 64·`ConstantRing`)는 원격판이다.
  셰이더 머티리얼의 머리글 `JBroLights`(b2)와 `JBroMeshLight` 는 원격의 블록 모양과 감쇠로 바꿨다(램버트만). 렌더러는 라이트 블록을 렌더 그래프의 메시 패스에서 `BindLightBlock(commands, view)` 로 묶는다.
  로컬의 라이트 픽셀 시험(`PostProcessPixel` 의 `TestLight3DLightsAMesh`)은 새 식으로 기대값을 고쳤다. 준비 커밋은 `eb44fbfe` 다.
  **남은 것**: HDR 장면에서 표준 머티리얼 메시가 0..1 로 잘린다(sRGB 로 싸기 전에 자른다). 노드 계층 가져오기(로컬이 굽던 노드 변환). 커맨드 둘의 통합. 두 머티리얼 갈래의 통합 여부는 사용자가 정한다.

- **D-405. 1~3 단계 RHI 의 Vulkan 그리기·디스패치 시험이 선다. 컴퓨트의 `RWTexture2D` 는 SPIR-V 에서 형식을 적지 않고 굽고, Vulkan 은 형식 없는 쓰기를 지원하는 포맷만 읽고 쓰는 텍스처로 만든다.** (2026-11-17, postprocess-plan §3.17)
  (브랜치에서 D-348 로 적었다가 그때 main 의 D-348 과 겹쳐 D-352 로 고쳤고, 2026-11-19 로컬 main 과 통합하며 원격의 D-335~D-352 를 모두 D-388~D-405 로 옮겼다 - 커밋 메시지에는 옛 번호가 남아 있다. 대응표는 main-merge-plan.md §4.1.)
  Updates: D-325·D-326·D-327·D-328 의 "Vulkan 의 그리기 시험이 남았다".
  (1) 탐침 셰이더의 SPIR-V 열하나를 굽고(`Tests\Shaders\Compile.ps1`), 네 시험 파일의 `HasProbeShaders`·API 검사에 Vulkan 을 넣었다. 바이트코드는 파일마다 `Pick(api, dxil, sm5, spv)` 가 고른다.
  검증 레이어를 켠 채 처음부터 지났다 - 그림이 틀린 곳은 없었다.
  (2) dxc 는 `RWTexture2D<float4>` 를 `Rgba32f` 로 짐작한다. RGBA8 을 묶으면 명세상 값이 정의되지 않는다(레이어의 경고로만 나왔다 - 시험은 오류만 센다).
  SPIR-V 를 `-fspv-use-unknown-image-format` 으로 굽는다(시험과 `JBroGraphics` 의 `Compile.ps1`). Vulkan 1.3 에서 형식 없는 쓰기는 포맷마다의
  `VK_FORMAT_FEATURE_2_STORAGE_WRITE_WITHOUT_FORMAT_BIT` 이 허락하므로, `CreateTexture` 가 `Storage` 쓰임에 그것을 묻고 없으면 만들지 않는다.
  (3) 셰이더 읽기 레이아웃으로 가는 전이의 도착 단계에 컴퓨트를 더했다 - 렌더 패스 끝의 전이 바로 뒤의 디스패치가 그 전이를 기다리지 않았다(코드 읽기).
  그 모양을 시험 `TestComputeReadsWhatAPassDrew` 로 세웠다(세 백엔드).
  뮤테이션 12 개 중 9 개가 죽었다. 살아남은 셋 - 형식 없는 쓰기 검사(이 GPU 는 모든 포맷이 지원), 읽기 전이의 컴퓨트 단계, 디스패치 사이의 메모리 배리어 - 은
  동기화 검증(`VK_LAYER_VALIDATE_SYNC=1`)도 말하지 않아 코드 읽기로 지킨다(D-328 의 D3D12 UAV 배리어와 같다).

- **D-404. 같은 그림 열쇠의 그림은 한 번 읽고 한 번 올리고 한 번 굽는다. 패키지의 하위 레코드는 모델 메타에서 이름과 열쇠를 채운다.** (2026-11-18, material-plan 5 단계)
  Updates: D-396 (3)(열쇠를 실제로 쓴다), D-398 의 남은 것(게임 레코드의 이름·열쇠), D-402 의 `MaterialLibrary`(텍스처를 (아이디, sRGB)에서 (아이디 또는 열쇠, sRGB)로 나눔).
  (1) **에셋 시스템**: `TextureData::sharedImageKey` 는 실을 때 레코드의 열쇠다. 같은 열쇠의 그림이 실려 있으면 그 픽셀을 옮겨 받는다(`CopySharedImage`) - 모델을 다시 읽지도 블롭을 풀지도 않는다.
  CPU 픽셀은 복사라 그림마다 한 벌이다(픽셀을 나눠 쥐는 형이 없다 - material-plan §4).
  (2) **재질 라이브러리**: 렌더러 텍스처는 (아이디 또는 같은 그림 열쇠, sRGB)마다 하나다. 열쇠에 옵션(필터·색 공간·밉맵)이 들어 있어 같은 열쇠면 올리는 값도 같다.
  재질은 칸마다 **제 그림 핸들**을 따로 든다(`MaterialEntry::pictures`) - 나눠 쓰는 텍스처를 처음 올린 그림만 보면, 다른 재질의 그림 옵션을 바꿔 열쇠가 갈라져도 그 재질이 다시 올리지 않는다.
  (3) **쿡**: 같은 열쇠의 내장 그림은 처음 것만 `CookedTexture` 이고 나머지는 `Record` 다(`CookReport::sharedTextures`·`GameBuildReport::sharedTextures`). 게임의 에셋 시스템은 제 블롭이 없으면 같은 열쇠의 다른 레코드 블롭을 읽는다(`CookedImageOf`).
  (4) **패키지 레지스트리**: 색인 형식은 바꾸지 않았다(레코드 고정부 64 B 가 차 있다). `FillRegistry` 가 패키지의 모델 메타(원문 블롭)를 읽어 하위 레코드를 느슨한 스캔과 같은 함수 `MakeModelSubRecord`(`ModelImport.h`)로 짓는다 -
  이름과 열쇠가 느슨한 것과 같다. 메타가 읽히지 않으면 색인의 레코드 그대로다(쿡된 블롭은 아이디로 찾으므로 그려지기는 한다).
  확인: 세 모델에 같은 그림을 넣고 셋째만 밉맵을 끄면 첫째·둘째의 열쇠가 같고 셋째는 다르다. 첫째를 실은 뒤 둘째·셋째 모델 파일의 그림을 깨뜨리면 둘째는 픽셀을 받아 서고 셋째는 서지 못한다.
  **3D 게임 빌드 실측**(todo-3d 우선순위 10): 같은 그림을 내장한 두 모델의 사각형을 위에서 본 캔버스를 느슨하게 그리고(재질 둘·텍스처 하나), `BuildGame` 으로 굽고(에셋 9, 픽셀은 한 번, 약 5.3 KB),
  원본 폴더를 지운 뒤 패키지만으로 연 레지스트리·에셋 시스템·캔버스로 그린 것이 세 백엔드 모두에서 바이트까지 같다. 게임의 하위 레코드는 이름 `Bricks` 와 같은 열쇠를 갖는다.
  뮤테이션 여섯이 모두 잡힌다: 텍스처를 아이디로만 나눔·실린 쌍둥이를 복사하지 않음·열쇠를 보지 않고 아무 그림이나 복사함·게임이 제 블롭만 읽음·쿡이 쌍둥이를 모두 구움·패키지 레지스트리가 모델 메타를 보지 않음.
  처음에 "게임이 제 블롭만 읽음" 이 지나갔다 - 왼쪽 그림이 늘 먼저 실려 오른쪽이 복사로 섰다. 레코드만 실린 그림을 먼저 싣는 확인을 더해 잡았다.
  넓은 묶음 `MeshPixel`·`Framework3DSystem`·`AssetSystem`·`AssetRegistry`·`ModelDecoder`·`Package`·`GameHost`·`D3D12Smoke`·`EditorApplication`·`UserScenario` 가 지난다.

  확인하지 않은 것: 나눠 쓰는 중 한쪽 그림의 옵션을 바꿔 열쇠가 갈라질 때 그 재질만 새 텍스처로 옮겨 가는 길((2) 의 제 그림 핸들) - 시험이 없다.
  3D 게임 호스트 실행 파일(`JBroGameHost` 의 `*_Game3D` 구성)을 띄우는 일은 하지 않았다 - 패키지·레지스트리·캔버스·렌더러를 호스트와 같은 차례로 시험 안에서 묶었다.

- **D-403. 재질은 에디터에서 만들고 고친다 - `.jmat` 은 인스펙터의 재질 블록이 그 파일을 쓰는 커맨드로 고치고, 모델의 재질은 보이되 읽기 전용이다.** (2026-11-18, material-plan 4 단계)
  Updates: D-120 의 `SetAssetMetaCommand`(→ `SetAssetFileCommand`, 대상의 경로 칸 `metaPath` → `path`, 실행 취소 이름을 대상이 정함), D-401 의 재질 그림 칸 이름(`...Texture` → `...TextureId`).
  (1) 브라우저 우클릭 `새 재질`이 기본값(`Standard`, 흰색, roughness 1)의 `.jmat` 을 만들고 고른다(폰트 패밀리와 같은 길).
  (2) 인스펙터는 `MaterialDesc` 의 리플렉션 표를 그대로 그린다 - 그림 칸은 이름을 `...TextureId` 로 바꿔 인스펙터의 기존 규칙(칸 이름의 마지막 낱말이 타입)이 Texture 목록을 붙이게 했다
  (`.jmat` 키도 같이 바뀌었다 - 하루 전에 정해 밖에 퍼진 파일이 없다). 색은 색 고르개가 견본이다(미리보기 구는 뒤, D-399 (7)).
  (3) **편집은 그 파일을 쓰는 커맨드다.** 메타 편집 커맨드가 하던 일(파일 글자 전체를 되살릴 값으로 뜨고, 새 글자를 쓰고, 그 에셋을 제자리 재로드)이 메타에만 해당하는 일이 아니라
  이름을 `SetAssetFileCommand` 로 넓혔다 - 같은 일을 하는 커맨드를 둘 두지 않으려고다. 에디터는 고른 재질의 값과 파일 글자를 메타와 같은 때에(커맨드가 돈 뒤·파일 감시 뒤) 다시 읽는다.
  (4) 모델의 하위 Material 은 에셋 시스템이 옮긴 값(그림 칸의 아이디까지)을 보이되 회색으로 막고 "모델 파일에서 온 재질이라 여기서 고칠 수 없습니다" 를 단다. 고칠 파일이 없다고 알린다.
  (5) **공용 위젯 `FormLayout` 의 이름 칸은 가장 긴 이름에 맞추되 표 폭의 절반까지다.** 재질의 `metallicRoughnessTextureId` 가 이름 칸을 차지해 값 칸이 20 픽셀로 눌려 손댈 수 없었다 -
  지난 프레임에 잰 가장 긴 이름을 창 상태에 두고 절반과 견준다(이름이 짧은 지금의 화면들은 그대로다). 잘린 이름은 `FieldLabel` 이 올렸을 때 다 보인다.
  확인: `새 재질`이 파일을 쓰고 레지스트리에 Material 로 서며 고르고, 인스펙터가 기본값을 읽고, `roughness` 를 끌면 커맨드 하나가 `.jmat` 을 고치며(메타는 그대로) 인스펙터 사본과
  실린 재질이 따라오고, 되돌리면 파일 글자가 그대로 돌아온다. 모델의 재질은 파일의 값(기본색 G 0.5·그림 칸)을 보이고 읽기 전용이며 고칠 파일이 없다.
  뮤테이션 여섯이 모두 잡힌다: 재질 편집이 아무것도 쓰지 않음·인스펙터 사본을 다시 읽지 않음·모델의 재질이 읽기 전용이 아님·읽기 전용인데 고칠 파일이 있다고 함·이름 칸에 상한이 없음(값 칸을 못 찾음)·새 재질을 고르지 않음.
  확인하지 않은 것: `materialId` 칸의 목록(재질 레코드를 모두 보이는 일반 길이고, 하위 레코드의 `모델 / 이름` 은 모델 임포트 3 단계의 것) - 따로 시험을 두지 않았다.
  본 것: 재질을 고치고 되돌린 뒤 제목줄에 "저장되지 않음" 이 뜬다. 커맨드 기록의 판으로 캔버스의 저장 여부를 가르는 기존 동작이고(임포트 옵션 편집도 같다) 이번에 바꾸지 않았다.

- **D-402. 메시는 재질로 그린다 - `Standard`(metallic-roughness PBR)·`Unlit`, 칸 → 메시의 재질 → 흰 기본 재질 차례, 선형에서 셈하고 sRGB 로 싼다.** (2026-11-17, material-plan 3 단계)
  Updates: D-106·D-110 의 메시 패스(고정 빛 × 틴트 → 재질 셰이더, 메시마다 드로우 → (재질, 메시)마다 드로우), D-392 (a)(`colorSpace`·`mipmaps` 의 효과가 켜짐), D-326(D3D12 의 텍스처 올리기가 mip 0 만 받던 것).
  (1) 셰이더: `Standard` 는 GGX 분포·Schlick-Smith 가림·Schlick 프레넬, 빛은 고정 방향광 하나(세기 0.75)와 평평한 주변광(0.25 × 차폐)이다. 재질 색·틴트·sRGB 뷰로 읽은 그림은 선형이고,
  프레임 타깃이 UNORM 이라 출력에서 sRGB 로 싼다(톤맵이 서면 그쪽으로 옮긴다 - postprocess-plan 6 단계). `Unlit` 은 기본색 + 발광. 컷아웃은 둘 다 `discard`.
  (2) 렌더러: `RegisterMaterial`(값을 256 B 상수 블록 하나로, 고치면 새 블록을 만들고 옛것은 미뤄 지움), 그림 칸 t0..t4 를 기본색·발광·MR·노멀·차폐 차례로 둔다 - `Unlit` 은 앞의 둘만 읽어
  자리표가 정확하다(내장 셰이더 시험이 쓰지 않는 칸 선언을 거절한다). 비거나 사라진 그림은 흰색(노멀은 평평), 비거나 사라진 재질은 흰 기본 재질이다(빛을 받아 회색조).
  `RegisterTexture` 에 sRGB 뷰와 밉 체인(상자 필터, sRGB 면 선형으로 평균)을 더했다. 뷰마다 (재질, 메시, 제출 차례)를 64 비트 하나로 정렬해 묶음을 만든다(제출 상한만큼 미리 잡은 배열 - 프레임 할당 없음).
  푸시 상수는 80 B(뷰-투영, 카메라 위치, 이 메시에 탄젠트가 있는가 - 없으면 노멀맵을 읽지 않는다, D-399 (5)).
  (3) 프레임워크: `MaterialLibrary` 가 에셋의 재질을 렌더러 재질로, 재질의 그림을 렌더러 텍스처로 올린다 - (그림 아이디, sRGB)마다 하나를 나눠 쓰고 재질·그림의 세대가 오르면 다시 올린다.
  색 공간은 그림 옵션이고 `Auto` 면 칸이 정한다(기본색·발광 sRGB). `MeshRender3DSystem` 은 칸 → 메시의 재질(라이브러리가 실어 든다) → 기본 차례로 고른다.
  (4) **RHI 결함 두 개를 고쳤다**: D3D12 의 `WriteTexture` 가 늘 0 번 서브리소스의 크기로 재어 mip 1 이상을 거절했고, 그 아래 `UploadTextureBox` 는 아예 mip 0 만 받았다("밉 체인이 필요해지면 그때 연다").
  밉 체인을 처음 올린 이 단계에서 드러났다 - 이제 그 mip 의 발자국·범위·서브리소스 상태로 올린다. D3D11·Vulkan 은 이미 mip 마다 쟀다.
  (5) 기존 픽셀 시험의 손으로 적은 기대값(0.587·0.849)은 셰이딩 모델이 바뀌어 맞지 않는다 - 셰이더 식을 CPU 로 다시 쓴 `ExpectStandard` 와 견주게 바꿨다(앞면이 기대와 0.0004 차이).
  "다른 채널은 0" 이던 메시 픽셀 검사는 "어느 색이 이기는가" 로 바꿨다 - 유전체의 반사광은 흰색이라(F0 0.04 가 세 채널에 같다) 빨간 정육면체에도 초록이 조금 드는 것이 맞다.
  확인: 세 백엔드에서 위에서 본 모델 사각형이 칸이 빈 채로 파일의 재질로 그려지고 사분면마다 텍셀 × 기본색의 `Standard` 값(기대와 0.002 안), `.jmat` 의 `Unlit` + 가운데 회색 TGA 가
  0.502(sRGB 뷰가 없으면 0.735), 컷아웃이 반투명 텍셀을 버림, 프레임워크를 닫으면 재질이 모두 내려감. 다섯 빌트인 도형·모델 삼각형·레이어·깊이 시험이 새 식으로 지난다.
  뮤테이션 일곱이 모두 잡힌다: 컷아웃을 걸지 않음·sRGB 뷰를 만들지 않음·기본색 그림을 묶지 않음·메시의 재질을 쓰지 않음·`Auto` 칸이 모두 선형·묶음이 재질을 잊음·D3D12 가 mip 0 만 받음.
  잡지 못하는 것: 셰이더 식 자체의 뮤테이션(셰이더는 빌드 밖에서 굽는다 - `ExpectStandard` 와의 차이로 잡히지만 자동 뮤테이션은 돌리지 않았다), 밉의 선형 평균(시험의 그림이 확대되어 0 번 mip 만 보인다),
  노멀맵(노멀 그림이 든 시험 모델이 없다 - 노멀맵 재질을 실제로 쓰는 단계에서 더한다).

- **D-401. 재질은 `MaterialDesc` 하나로 읽힌다 - `.jmat` 은 그 리플렉션 표의 YAML, 모델의 하위 Material 은 그림 칸의 아이디까지 풀어 같은 값으로 옮긴다. 메시는 제 재질을 안다.** (2026-11-17, material-plan 2 단계)
  Updates: D-398(쿡된 메시 머리에 재질 아이디 - 16 → 32 바이트, 재질은 레코드에서 `CookedMaterial` 로).
  (1) `MaterialDesc`(셰이더 `Standard`·`Unlit`, 기본색·metallic·roughness·발광·알파 `Opaque`·`Cutout` 과 문턱, 그림 칸 다섯)는 `JBroAsset` 의 `MaterialFile.h` 에 둔다 - 스크립트가 볼 타입이 아니라
  공개 값 타입(`AssetTypes.h`)에 넣지 않았다(넣으면 스크립트 API 목록의 닻도 늘어난다). 리플렉션 표 하나가 파일의 키이고 인스펙터의 칸이 된다. 적히지 않은 키는 기본값, 모르는 키는 실패다.
  (2) `AssetSystem` 의 `MaterialData` 풀은 빌드가 옮겨 둔 것 → 모델의 하위 Material(모델을 읽어 옮김) → `.jmat` 차례로 읽는다. 값만 들고 GPU 자원은 3 단계의 `MaterialLibrary` 가 든다.
  (3) 모델의 재질 → 값은 `ModelImport` 한 곳(`MakeModelMaterialDesc`): 그림 칸은 내장 그림이면 그 하위 Texture, 바깥 그림이면 모델 폴더 기준 경로(`..` 를 접음)의 Texture 에셋이다 - 없으면 칸을 비우고 수를 알린다.
  하위 에셋 아이디는 `ListModelSubAssets` 의 종류·번호 항목의 이름으로 레지스트리에서 찾는다(`FindModelSubAssetId`). (4) 메시는 파일에서 쓰는 재질의 하위 아이디를 든다(`MeshData::material`) - 컴포넌트의 칸이 비면 이것이다(3 단계).
  (5) 패키지: 게임의 레코드에는 이름이 없어 스스로 풀 수 없으므로, 쿡이 재질을 아이디까지 푼 `.jmat` 글자(`CookedMaterial`)로 두고 쿡된 메시 머리에 재질 아이디를 적는다.
  (6) 디코더가 발광 색(glTF `emissiveFactor`, FBX 발광 색 × 세기)과 glTF `alphaMode: MASK`(컷아웃·문턱)를 읽는다. `BLEND` 는 반투명이 서기 전까지 불투명이다.
  확인: glTF 재질의 값과 내장 그림 칸, `../tiny.png` 를 가리키는 바깥 그림, 재질이 둘인 OBJ 에서 메시마다 제 재질·제 색, `.jmat` 의 읽기·빠진 키의 기본값·재로드·왕복·모르는 키와 블록 없음의 거절,
  패키지에서 모델을 읽지 않고 같은 재질과 메시의 재질 아이디, 디코더의 발광과 MASK.
  뮤테이션 아홉이 모두 잡힌다: 메시가 재질을 잊음·하위 에셋 찾기가 번호를 무시(재질 둘인 OBJ 가 잡았다)·바깥 그림이 `..` 를 접지 않음·모델 재질이 색을 잃음·재질 재로드가 옛 값을 둠·쿡이 재질을 레코드로 둠·쿡된 메시가 재질을 빠뜨림·디코더가 발광·MASK 를 무시.
  시험을 짓다 안 것: 이 엔진의 YAML 은 흐름 표기(`[a, b]`)를 읽지 않는다 - 색은 블록 목록이다(엔진이 쓰는 모양 그대로). 헤더의 예시도 그렇게 고쳤다.

- **D-400. 렌더러의 메시 정점은 모델의 CPU 정점과 같은 48 바이트(위치·법선·UV·탄젠트)이고, 빌트인 도형도 UV·탄젠트를 든다.** (2026-11-17, material-plan 1 단계)
  Updates: D-106 의 `MeshVertex`(위치·법선 24 바이트).
  (1) UV·탄젠트는 정점 속성 7·8 이다 - 인스턴스 속성 2..6 의 번호를 그대로 두려고 뒤에 붙였고, 셰이더 입력 구조체의 차례도 같다(SPIR-V 는 선언 차례가 위치다).
  (2) 모델 메시는 `ModelVertex` 와 크기·자리가 같아 통째로 옮긴다(`static_assert` 로 묶음) - 칸마다 옮기던 고리가 없어졌다.
  (3) 빌트인 도형은 정육면체까지 모두 `MeshBuilder` 로 짓는다(정육면체·평면은 면마다 0..1, 둥근 옆면은 원통 감기, 원기둥 뚜껑은 평면 투영). 탄젠트는 삼각형의 UV 로 `ComputeTangents` 한 곳에서 계산하고
  w 는 +v 쪽 바이탄젠트의 부호다. 짓는 함수를 `MeshLibrary::BuildBuiltin` 으로 내 시험이 정점을 직접 본다. (4) 메시 셰이더는 UV·탄젠트를 다음 단계의 재질 셰이더로 넘기기만 한다 - 그림은 그대로다.
  (5) 이 기계에 Vulkan SDK 1.4.363.1 을 설치했다(사용자 승인) - SPIR-V 를 다시 구웠고, 다른 셰이더는 같은 바이트로 나왔으며, Vulkan 시험이 이제 검증 레이어로 돈다.
  확인: 다섯 도형의 모든 UV 가 0..1, 탄젠트가 단위·법선과 수직, 삼각형마다 +u·+v 쪽, 정육면체 앞면과 평면의 모서리 UV. 세 백엔드의 픽셀 시험이 그대로 지난다.
  뮤테이션 다섯이 잡힌다: 탄젠트를 계산하지 않음·부호가 늘 +1·원통 v 를 나누지 않음·정육면체 모서리 UV 뒤집음·파이프라인이 UV·탄젠트를 빠뜨림(렌더러가 서지 않는다).
  잡지 못하는 것: 모델 메시의 UV 를 올리지 않는 것은 아직 화면에 드러나지 않는다 - 3 단계의 그림 칸 픽셀 시험이 잡는다.

- **D-399. 재질의 첫 판: 빌트인 `Standard`(metallic-roughness PBR)·`Unlit`, 출처는 모델의 하위 Material(읽기 전용)과 `.jmat`, 빈 칸은 메시의 재질.** (2026-11-17, material-plan)
  Updates: D-33·D-111 의 재질 자료 모델(그대로 - `{ Shader, 파라미터 블록, 텍스처 슬롯 }`, 첫 판의 셰이더를 둘로 정함), D-392 (a)(`colorSpace`·`mipmaps` 의 효과를 이 계획 3 단계에서 켬).
  사용자와 토론해 추천대로 정했다(사용자: "추천대로 가자"): (1) glTF 와 같은 metallic-roughness PBR 을 `Standard` 로 - 임포트 값이 1:1 이고 조명 컴포넌트가 오면 빛만 바뀐다. `Unlit` 도 둔다.
  (2) 재질은 모델의 하위 Material(읽기 전용)과 사용자의 `.jmat`. 재질 꺼내기는 뒤. (3) `materialId` 가 비면 메시가 파일에서 쓰던 재질, 없으면 회색 기본. (4) 셰이더는 빌트인만 - 사용자 HLSL 은 D-322 11 단계.
  (5) 정점에 UV·탄젠트(48 바이트), sRGB 뷰·밉 체인. 그림 칸은 기본색·MR·발광, 노멀맵은 파일에 탄젠트가 있는 메시만. (6) 불투명·컷아웃만, 반투명은 뒤.
  (7) 인스펙터는 셰이더의 파라미터 표로 그리고, 미리보기 구·썸네일은 3D 고유 화면이라 뒤(물었다). (8) 묶음 키 (파이프라인, 재질, 메시), 재질 상수 버퍼 b1, 인스턴스 색은 곱, 같은 그림 한 번 읽기(D-396).
  todo-3d 가 적은 "RHI 상수 버퍼가 먼저" 는 D-325 로 이미 풀려 있다. 단계는 material-plan §3.

- **D-398. 패키지의 모델은 메타만이고, 하위 메시는 엔진이 바로 읽는 메시(`CookedMesh`)로, 내장 그림은 디코드한 픽셀로 그 하위 아이디에 굽는다.** (2026-11-17, model-import-plan 6 단계)
  Updates: D-232 의 쿡(블롭 종류 `CookedMesh` 를 더함, 모델은 원본을 싣지 않음).
  근거: 2D 의 그림이 PNG 대신 푼 픽셀로 가는 것과 같다 - 게임이 모델 디코더(ufbx·cgltf)를 돌리지 않고, 패키지에 없는 곁 파일(`.bin`·`.mtl`)을 찾지 않는다.
  (1) `CookedMesh`: `JMSH`·정점 수·인덱스 수·깃발(UV) 16 바이트 머리 + `ModelVertex` 그대로(48 바이트, `static_assert`) + 32 비트 인덱스. 읽는 쪽은 크기·삼각형 목록·인덱스 범위를 본다.
  `AssetBlob` 과 `BlobKind` 의 번호가 같아야 해서 `static_assert` 로 묶었다. (2) 쿡은 모델을 한 번 읽어(하위 에셋은 모델 아래 이어 오므로 마지막 모델 하나를 든다) 하위 Mesh 는 `CookedMesh`, 내장 그림은 `CookedTexture`
  (밉맵 따위 옵션은 메타에서 읽는다), 재질은 레코드. 하위 목록이 파일보다 낡았으면 실패로 알린다. 모델은 메타만이다. (3) `AssetSystem` 은 쿡된 블롭을 먼저 보고 - 패키지의 레코드에는 이름이 없어
  아이디로 찾는다 - 없을 때만 모델을 읽는다. (4) 모델 읽기(`DecodeModelFile`)와 하위 찾기(`FindModelSubAsset`)는 `ModelImport` 한 곳이다 - 메타 맞추기·쿡·에셋 시스템이 같은 길이다.
  확인: 곁 `.bin` 이 있는 glTF(메시·내장 그림·재질)를 메시 하나에서 따라가 넷을 모으고, 구운 뒤 원본 폴더를 지우고 패키지로 연 에셋 시스템이 느슨한 것과 바이트까지 같은 메시와 픽셀(그림의 옵션 포함)을 낸다.
  모델의 원본 블롭은 없고 재질은 레코드다. 깨진 블롭(짧음·범위 밖 인덱스)은 읽지 않는다.
  뮤테이션 여섯이 모두 잡힌다: 모델이 원본을 실음·하위 메시가 레코드로 감·게임이 쿡된 메시를 무시함·내장 그림이 쿡된 픽셀을 건너뜀·인덱스 범위를 보지 않음·블롭 크기를 보지 않음.
  남은 것: 패키지의 레코드에는 이름(`AssetRecord::name`)과 같은 그림 열쇠가 없다 - 재질 단계에서 게임이 같은 그림을 한 번만 읽으려면 모델 메타에서 채운다(D-396 (3)).

- **D-397. 묶음 안의 시험도 이름으로 골라 돌린다(`JBRO_TEST_CASES`) - 러너의 시험 호출은 모두 `JBRO_CASE(...)` 다.** (2026-11-17)
  Updates: D-292(묶음만 골랐다).
  근거: 시험이 백 개 넘는 `EditorApplication` 은 시험 하나를 고쳐도 묶음 전체(5~6 분)를 돌아야 했고, 뮤테이션 하나도 그만큼 걸렸다(사용자: "빌드&런이 뭐 이리 오래걸리냐").
  `Tests/TestCases.h` 의 `JBRO_CASE(...)`(가변 인자 - 쉼표가 든 호출도 받는다)가 호출 글자를 `TestCases::Wants` 에 물어, 비었거나 쉼표 조각 하나라도 들어 있으면 돈다.
  `TestMain.cpp` 가 걸린 수를 세어 하나도 없으면 실패로 끝낸다(틀린 이름이 조용히 "지났다" 가 되지 않게). 묶음 고르기와 같은 조각 맞추기를 한 함수로 나눠 썼다.
  여든여 개 묶음의 `Run…Tests` 에 있는 시험 호출 1,062 개를 감쌌다.
  실측: `JBRO_TESTS=EditorApplication JBRO_TEST_CASES=ExpandsSubAssets` 가 5 초(묶음 전체 5~6 분), 없는 이름은 `matches no test` 실패.

- **D-396. 모델의 내장 그림은 `Texture/이름` 하위 에셋이고, 같은 바이트·같은 옵션의 그림은 레지스트리의 묶음 열쇠로 묶어 보인다.** (2026-11-17, model-import-plan 5 단계)
  Updates: D-394 의 하위 목록(그림 항목이 `Hash` 와 제 `ImportOptions` 를 든다), D-391 (4) 의 "해시와 옵션이 같으면 묶는다"(열쇠의 자리와 모양을 정함).
  (1) 키를 짓는 곳은 `ListModelSubAssets` 하나다 - 목록을 맞추는 쪽과 하위 에셋을 읽는 쪽(`AssetSystem`)이 같은 이름으로 같은 것을 찾는다(전에는 맞추는 쪽만 ` (2)` 를 붙였다).
  바깥 그림 파일을 가리키는 그림은 하위 에셋이 아니다. (2) 그림 항목만 `Hash`(16 자리)·`ImportOptions` 를 들고, 메시·재질 항목에 있으면 읽기·쓰기 모두 실패다.
  해시는 다시 맞출 때마다 파일에서, 옵션은 사용자가 고친 것을 지키며 새 그림은 밉맵을 켠다. (3) 열쇠는 `AssetRecord::sharedImageKey`(`MakeSharedImageKey`: 해시 + 필터·색 공간·밉맵)다 -
  재질 단계의 `AssetSystem` 이 한 번만 읽을 때 쓸 같은 열쇠를 에디터가 지금 보인다. 옵션 칸이 늘면 `static_assert` 가 빌드를 멈춘다. (4) `AssetSystem` 은 주인 모델을 읽어
  그 바이트를 그림 파일과 같은 디코더로 푼다(워커로 보내지 않음, 재로드는 들고 있던 모델을 버림). (5) 에디터: 브라우저의 하위 줄·칸에 고리 표식과 수, 인스펙터는 모델의 하위 에셋을 고르면
  그것의 머리(이름·`모델`)와 그림이면 `같은 그림` 줄·제 옵션·갈라짐 안내. 옵션을 고치면 레지스트리를 다시 훑는다. 위젯은 `OverlayBadge`·`ShowTooltip`·`LinkText` 를 더했다.
  확인: `AssetRegistry`(그림 하위 에셋·해시·기본 밉맵·같은 바이트의 같은 열쇠·다른 바이트·옵션으로 갈라짐·재맞춤이 옵션을 지키고 해시를 다시 적음·열쇠의 네 재료·메타 왕복과 거절),
  `AssetSystem`(내장 PNG 의 픽셀, 워커로 보내지 않고 실패도 없음, 하위 항목의 옵션으로 재로드, 파일이 바뀐 뒤의 재로드), 브라우저 펼치기 시험(두 glTF 의 같은 열쇠, 칸 왼쪽 위의 표식에 올리면 툴팁,
  그림을 고르면 인스펙터, 드러내기가 다른 모델을 펼쳐 고름 - 화면 `assets_same_image_badge`·`assets_same_image_inspector`).
  뮤테이션 열이 모두 잡힌다: 그림을 목록에 넣지 않음·열쇠가 밉맵을 무시·재맞춤이 옵션을 잊음·레지스트리가 열쇠를 달지 않음·메타가 해시를 빠뜨림·옵션을 모델 블록에서 읽음·워커로 보냄·재로드가 모델을 들고 있음·브라우저가 같은 그림을 세지 않음·드러내기가 모델을 펼치지 않음.
  남은 확인: 인스펙터에서 하위 그림의 옵션을 고치는 손짓(커맨드가 그 항목을 쓰고 레지스트리를 다시 훑음)과 `같은 그림` 줄을 누르는 것은 시험이 직접 누르지 않았다 - 드러내기는 같은 함수를 불러 보았다.
  시험을 짓다 고친 것: 새 glTF 를 `art` 에 두니 이름순으로 앞에 서서 좁은 목록에서 위 단계의 줄을 밀어냈다 - 제 폴더(`props`)에 두었다.
- **D-395. 3D 컴포넌트의 `mesh` 칸은 2D 의 `sprite` 처럼 에셋 시스템의 핸들이고, `MeshLibrary` 가 그것을 GPU 메시로 푼다.** (2026-11-16, model-import-plan 4 단계)
  Updates: D-106 의 `MeshRender3DSystem`(아이디로 렌더러 핸들을 풀어 컴포넌트에 되씀), D-390 의 빈 메시 대체(그대로 - 자리만 옮김).
  근거: 3D 만 라이브러리가 렌더러 핸들을 컴포넌트의 `mesh` 칸에 되써서, 해석 패스(`BindComponentAssets`)가 쓰는 에셋 핸들과 같은 칸에 두 종류의 핸들이 섞였다
  (todo-3d 의 "`SpriteLibrary` 와 같은 모양으로 정리한다"). (1) `AssetSystem` 에 `MeshData` 풀 - 모델의 하위 `Mesh` 레코드를 로드하면 모델을 읽어 그 이름의 메시를 꺼낸다.
  같은 모델의 메시를 연달아 읽는 일이 흔해 마지막 모델 하나를 들고 있고, 재로드·`CollectUnused` 가 놓는다. 곁 파일은 에셋이 아니라 에셋 폴더에서 바로 읽는다(패키지는 6 단계).
  (2) `MeshLibrary::ResolveAsset` 이 그 핸들을 처음 만날 때·자료 세대가 오를 때 렌더러에 올린다(스프라이트의 `EnsureTexture` 와 같은 모양). 빌트인은 아이디 표 그대로다.
  (3) `MeshRender3DSystem` 은 컴포넌트를 되쓰지 않는다 - 에셋 핸들 → 빌트인 아이디 → 정육면체 순으로 푼다. (4) 렌더러는 프레임 안의 등록을 거절하므로 올리기는 Update 에서만 선다 -
  호스트는 갱신이 먼저, 프레임이 나중이다. 픽셀 시험의 `RenderOnce` 는 이것을 거꾸로 따라 해 왔는데(빌트인만 있어 드러나지 않음) 호스트와 같은 차례로 고쳤다.
  (5) 호스트의 파일 감시는 모델 파일이 바뀌면 하위 목록을 맞추고(같은 키는 같은 아이디), 달라졌으면 메타를 쓰고 다시 훑는다. 로드된 메시는 원래 길(경로의 레코드와 하위 레코드를 다시 읽기)로 다시 읽힌다.
  확인: 세 백엔드에서 모델의 삼각형이 파일이 둔 자리(왼쪽 위)에만 그려지고(정육면체 대체와 갈림), 파일을 고쳐 다시 읽으면 오른쪽 아래로 옮겨 그려지며 올린 수는 하나 그대로다.
  실제 호스트의 감시가 OBJ 에 메시를 하나 더 쓰면 하위 에셋이 둘이 되고 처음 메시는 같은 아이디·같은 핸들로 다시 읽힌다.
  뮤테이션: 다시 읽은 메시를 다시 올리지 않음·에셋 핸들 무시·감시가 목록을 맞추지 않음·다시 읽기가 들고 있던 모델을 버리지 않음이 모두 잡힌다.
  마지막 것은 처음에 지나갔다 - 첫 다시 읽기는 해석 패스의 `CollectUnused` 가 캐시를 비운 뒤라 드러나지 않아, 파일을 한 번 더 고쳐 다시 읽는 단계를 더했다.

- **D-394. 모델의 하위 에셋 목록은 `.jmeta` 가 들고, 게임은 그것만 보며 에디터는 목록이 없을 때만 모델을 읽는다.** (2026-11-16, model-import-plan 3 단계)
  Updates: D-111 의 메타(그림의 `Sprite` 블록 하나 → 모델의 `Model.SubAssets` 목록), D-120 의 옵션 편집(블록 종류를 불 값 다섯 대신 열거형 하나로).
  (1) `.jmeta` 의 `Model:` 블록 - `ImportOptions` 와 `SubAssets`(`Key: 종류/이름`·`Id`). 같은 키는 다시 가져와도 같은 아이디다. (2) 레지스트리 스캔은 메타의 목록으로
  하위 레코드(`owner` 가 모델, 경로는 모델, `AssetRecord::name`)를 세운다. 게임은 모델을 읽지 않는다. 에디터는 목록이 없을 때만 `RefreshModelSubAssets` 로 채운다 -
  프로젝트를 열 때 모든 모델을 다시 읽지 않기 위해서다. 파일이 바뀐 것은 파일 감시(4 단계)가 맡는다. (3) 옵션 편집은 목록을 다시 맞춰 같은 메타 커맨드에 담고,
  메타를 쓴 뒤 에디터가 다음 프레임 앞에서 레지스트리를 다시 훑는다. (4) 인스펙터의 옵션 블록은 블록마다 불 값을 두던 것을 열거형 하나(`AssetEditScope::Block`)로 바꿨다 -
  블록이 늘 때마다 불 값과 판정 사슬이 함께 늘었다. (5) `TextureImportOptions` 에 `colorSpace`·`mipmaps` 를 더했다(값만, D-392 (a)) - 스크립트 API 목록에도 닻 두 줄을 더했다(D-393 이후로 줄을 끼워도 자리가 밀리지 않는다).
  확인: `AssetRegistry` 묶음이 OBJ 모델로 메타 생성·하위 레코드·이름·재스캔과 게임 스캔의 같은 아이디·옵션을 바꾼 재맞춤(메시 아이디 유지, 재질 키만 빠짐)·메타 왕복과 거절을 본다.
  브라우저 펼치기 시험이 모델을 펼쳐 메시·재질 칸을 보고, 모델을 고르면 인스펙터가 하위 목록이 든 메타를 읽는다.
  뮤테이션: 스캔이 모델을 읽지 않음·옛 아이디를 잊음·하위 레코드를 세우지 않음이 잡혔다. `importMaterials` 를 다시 맞추기에서 무시하는 뮤테이션은 잡히지 않았는데,
  디코더가 이미 재질을 내지 않아 그 조건이 결과를 바꾸지 못하는 군더더기였다 - 조건을 지웠다(같은 조건을 두 곳에 두지 않는다).

- **D-393. 스크립트 API 목록의 정의 자리는 줄 번호가 아니라 선언의 글자(닻)로 적고, 엔진 빌드의 SDK 도구가 낸 줄 해시로 찾는다.** (2026-11-16,
  사용자: "기존 구조에 맞추려고 억지로 나쁜 구조를 선택하지 말고 과감히 근거에 의거해 개선해버려")
  Updates: D-334 의 위치표(원본 헤더의 줄·열 → `ScriptSdkLineMap2D.inc` 의 원본→사본 줄 대응표).
  근거: `Definitions.cpp` 의 1,339 항목이 원본 헤더의 `(줄, 열)` 을 손으로 들고 있었다. 스크립트 SDK 에 드는 헤더(`AssetTypes.h` 따위) 어디에든 줄을 끼우면 아래 자리가
  모두 밀려 - 주석 줄에 떨어지면 `jbroc` 가 빌드를 멈추고(모델 임포트 옵션을 `AssetTypes.h` 에 넣자 실제로 멈췄다), 다른 코드 줄에 떨어지면 아무 말 없이 엉뚱한 곳을 가리켰다.
  위치표를 다시 만드는 도구도 없었다(script-user-scenario 의 `[의문]`). 그것을 피하려고 옵션을 별도 헤더로 빼는 것은 나쁜 구조에 맞추는 일이라 원인을 고쳤다.
  (1) 항목은 `Anchor`(그 선언 줄의 코드 글자 - 주석을 뺀 SDK 사본의 줄, 앞뒤 공백 뗌)·`Occurrence`(한 헤더에 같은 글자가 여럿일 때 몇 번째, 20 항목)·`Offset`(닻 안에서 이름의 바이트)·`Length` 다.
  (2) `JBroScriptSdk` 가 사본 줄마다 코드 글자의 64 비트 FNV-1a 와 앞 공백 수를 `ScriptSdkLineMap2D.inc` 에 낸다(`LineAnchors`). 원본→사본 줄 대응표는 쓰는 곳이 없어져 뺐다.
  (3) `Catalog.cpp` 가 닻의 해시로 줄을 찾는다(`AnchorHash` - 두 셈은 같아야 한다). 실행 중에 헤더를 읽지 않는다는 원칙은 그대로다. 못 찾으면 그 헤더와 닻을 말하며 멈춘다 - 선언이 바뀌었다는 뜻이다.
  변환은 기존 표에서 기계로 했고(어긋난 항목 0) `ScriptApiCatalog` 가 모든 정의가 사본의 그 이름을 가리키는지 본다. `AssetTypes.h` 에 22 줄을 끼운 채로 빌드와 그 묶음이 지난다.
  남은 약점: `Occurrence` 는 파일 안의 차례라, 같은 글자의 선언을 앞에 하나 더 넣으면 조용히 하나 밀린다(같은 글자라 이름 검사로는 못 잡는다).

- **D-392. 모델 임포트의 옵션은 싸거나 빠지면 틀리는 것만 첫 판에 넣고, 나머지는 남은 일로 둔다.** (2026-11-16,
  사용자: "임포트도 토론부터 해. 무슨 옵션을 넣을 예정인지", "굳이 뒤로 이렇게 많이 미룰 필요가 있을까? 비용 싼거나 중요한거 또 추려", "(a)로 적고 2단계 시작해. 다만 남은 작업으로 둬 나머지는")
  Updates: D-391 (모델 임포트의 옵션), D-117 의 `TextureImportOptions`(`filter` 하나 → `colorSpace`·`mipmaps` 를 더한다).
  모델: `scale`·`convertUnits`·`normals`(`Import`/`Calculate`)·`smoothingAngle`·`importMaterials`. 텍스처: `colorSpace`(`Auto`/`Srgb`/`Linear`)·`mipmaps`(모델 텍스처 켬, 일반 그림 끔).
  **(a)** `colorSpace`·`mipmaps` 는 값만 저장하고 인스펙터에 보인다 - 효과는 3D 가 텍스처를 처음 그리는 재질 단계에서 켠다(그때 검증된다). 2D 그림에는 지금 변화가 없다.
  옵션 없이 늘 하는 것: 정점 합치기·인덱스 버퍼, 16/32 비트 인덱스 자동, 삼각형 나누기, 파일의 탄젠트 읽어 두기.
  남은 일(탄젠트 계산·최적화·라이트맵 UV·`readable`·애니메이션·카메라와 조명·`upAxis`)은 `model-import-plan.md` §4 에 `[남은 일]` 로 적었다.

- **D-391. 3D 에셋은 메시가 아니라 모델로 가져온다 - ufbx 와 cgltf 로 읽고, 하위 에셋은 브라우저에서 펼치며, 내장된 같은 그림은 보이게 묶는다.** (2026-11-16,
  사용자: "FBX는 왜 안해", "메시 임포트가 아니라 모델 임포트지 아무래도?", "디코더는 범용적인걸 사용하되, 범용적으로 하나만으로 안되면 여러개를 쓰는걸 허용",
  "유니티는 모델 내부에 텍스쳐나 메시, 머티리얼 등이 에셋 내부 꺽쇄로 열어서 확인이 가능한데", "ufbx + cgltf 로 가고, 펼치기는 (나)로",
  "텍스쳐 묶기는 B로하되 가시적으로 보이게", "에디터 레이아웃이나 UI양식은 기존 2D를 따를 수 있으면 따르고 ... 3D만이 가지는 ... 엄연히 다르다하면 나에게 물어봐")
  Updates: asset-plan §2.3 의 확장자 표(`.obj .gltf .glb` 는 `Mesh` → 새 `Model`, `.fbx` 를 더한다)와 "서드파티 추가는 사용자 확인"(ufbx·cgltf 확인됨).
  (1) 파일 하나가 `Model` 이고 메시·재질·내장 그림은 `owner` 가 Model 인 하위 에셋이다(그림의 Texture·Sprite 와 같은 틀, D-111). 하위 아이디는 `.jmeta` 에
  이름으로 고정해 다시 가져와도 참조가 끊기지 않는다. (2) 디코더는 ufbx(FBX·OBJ)와 cgltf(glTF)다 - Assimp 는 크고 FBX 가 덜 정확해, FBX SDK 는 닫혀 있고 재배포·Web 이 막혀 고르지 않았다.
  (3) 에셋 브라우저는 하위 에셋이 있는 것을 모두 ▶ 로 펼친다 - 모델과 그림 둘 다(2D 와 일관). 화면부터 만들어 찍어 확인받는다.
  (4) 서로 다른 모델에 내장된 같은 그림은 원본 바이트 해시와 적용 옵션이 같을 때 실체 하나로 묶고, 브라우저 배지·인스펙터 `같은 그림` 줄로 보인다. 옵션이 갈리면 저절로 갈라진다.
  (5) 첫 판은 메시가 그려지는 데까지, 재질·텍스처는 하위 에셋으로 보이는 데까지다. 계층에 노드 트리째 놓기·미리보기 창은 3D 만의 화면이라 할 때 묻는다.
  계획과 단계는 `tasks/model-import-plan.md`.

- **D-390. 3D 의 빌트인 도형은 메시 칸에서 고르고, 메시가 빈 `MeshRenderer3D` 는 정육면체로 그린다 - 2D 의 오브젝트 만들기와 같은 흐름이다.** (2026-11-16,
  사용자: 도형 만들기 메뉴 모양을 묻자 "기존 2D 프레임워크를 분석하고 그거에 맞게 일관성있게 제작.")
  Updates: D-106 의 빌트인 정육면체 하나(→ 다섯), `MeshRender3DSystem` 의 "핸들이 없으면 그리지 않는다". todo-3d 우선순위 2.
  분석: 2D 에는 도형이나 스프라이트를 바로 만드는 메뉴가 없다. 계층의 `오브젝트 추가`(트랜스폼만, D-158) → 인스펙터 `컴포넌트 추가` 의 `SpriteRenderer2D` →
  스프라이트 칸에서 고른다. 스프라이트가 비었거나 풀리지 않으면 흰 사각형을 그린다(`SpriteRender2DSystem`). 행동 표(D-284)에 하위 메뉴도 없다.
  그래서 3D 도 메뉴를 더하지 않는다. (1) `MeshLibrary` 가 빌트인 도형 다섯(Cube·Sphere·Capsule·Cylinder·Plane, 아이디 `Uuid::FromName("builtin/<이름>")`)을
  올리고 이름 표(`GetBuiltinCount`·`GetBuiltin`)를 내준다. 크기는 Unity 기본 도형과 같다(구 지름 1, 캡슐·원기둥 높이 2·반지름 0.5, 평면 10 x 10) `[가정]`.
  둥근 도형은 고리를 돌려 만들고 삼각형 감김은 면 외적과 정점 법선으로 정한다(손으로 맞추면 도형마다 틀릴 자리, D-108). (2) 인스펙터의 메시 칸은 빌트인을
  목록 앞에 이름으로 세운다(전에는 새 프로젝트의 큐브가 `(없는 에셋)`). 이름은 번역하지 않는다. (3) 메시가 비었거나 풀리지 않는 `MeshRenderer3D` 는
  빌트인 정육면체로 그린다 - 2D 의 흰 사각형과 같은 자리다. 대체 핸들은 컴포넌트에 되쓰지 않는다(되쓰면 나중에 고른 메시를 다시 찾지 않는다).
  확인: `MeshPixel` 이 세 백엔드에서 도형마다 카메라 쪽 면의 램버트 밝기(옆면 0.587, 평면 0.849, 컬링되면 0.25)와 모서리의 클리어 색을 본다.
  `Framework3DSystem` 이 빈 메시가 정육면체로 뜨고 핸들은 비어 남는지 본다. 시나리오 D 가 인스펙터 메시 칸에서 `Sphere` 를 고르고 되돌린다.
  뮤테이션: 감김 뒤집기(구가 0.25 로 떨어진다)·빈 메시의 정육면체 대체 빼기·메시 칸의 빌트인 빼기가 모두 잡혔다. 처음 도형 시험은 `meshId` 만 바꾸고 해석된
  핸들을 비우지 않아 다섯 번 모두 정육면체를 그렸고 감김 뮤테이션을 놓쳤다 - 해석 패스처럼 핸들을 비우게 고쳤다(그 뒤 구 0.57·캡슐과 원기둥 0.60·평면 0.85).
  에디터는 커맨드 뒤 해석 패스가 핸들을 비우므로 메시 칸에서 바꾸면 곧바로 그 도형이 그려진다(시나리오 화면 `d04c`).

- **D-389. `.jproject` 를 두 번 누르면 에디터가 그 프로젝트를 열고, 프로젝트가 열린 에디터는 다른 프로젝트를 들이지 않는다.** (2026-11-16,
  사용자: "JBroEngine에서 사용하는 .jproject 확장자를 더블 클릭하면 바로 열리게 만들거야. 난 애초에 기본적으로 프로젝트가 열려있으면 메뉴에 프로젝트 열기나 등등
  다른 프로젝트 로드를 지원하고 싶지 않고, 프로젝트가 열려있지 않을 떄만 프로젝트 열기가 뜨게 하고싶어", 등록 자리는 "에디터 명령 + 메뉴" 를 골랐다)
  Updates: D-97 의 인자 규약(옵션 둘·종료 코드 `4` 를 더하고, 인자를 UTF-8 로 받는다), D-160 의 `파일 → 새 프로젝트`(프로젝트가 없을 때만).
  **연결.** 에디터가 사람이 고를 때만 쓴다 - `JBroEditorHost --register-file-type`(지우기는 `--unregister-file-type`)과 프로젝트가 없을 때의 파일 메뉴
  `.jproject 파일을 이 에디터로 열기`. 켤 때마다 몰래 쓰지 않는다. 현재 사용자의 자리(`HKCU\Software\Classes`)에만 쓰므로 관리자 권한이 없다.
  ProgID 는 `JBroEngine.Project`, 명령은 `"<JBroEditorHost.exe>" "%1"`, 아이콘은 실행 파일의 것이다. 탐색기는 작업 폴더를 프로젝트 쪽으로 주지만
  에디터는 글자 표와 아이콘 글꼴을 실행 파일 옆에서 먼저 찾으므로(D-176) `--content-root` 를 적지 않는다. 지울 때는 확장자가 이 연결을 가리킬 때만
  확장자의 기본 값을 지운다. 플랫폼에 `IPlatform::RegisterFileType`·`UnregisterFileType`·`ReadFileTypeCommand`·`GetExecutablePath` 가 섰다(`WindowsFileType.cpp`).
  런처가 버전을 골라 중계하는 길(유니티 허브식)은 고르지 않았다 - 엔진 버전이 여럿이면 마지막에 등록한 에디터가 연다. 런처 L3 와 함께 다시 본다.
  **인자를 UTF-8 로.** 에디터 진입점을 `wmain`(`wmainCRTStartup`)으로 바꿨다. 좁은 `main` 의 `argv` 는 ANSI(949)로 오는데 플랫폼은 경로를 UTF-8 로 읽어서(D-112)
  `문서` 아래의 프로젝트가 두 번 눌러도 열리지 않았다. 해석은 호스트 `main` 에서 `JBro/Editor/EditorHostArguments.h` 로 옮겨 시험이 실행 파일 없이 본다.
  **프로젝트 바꾸기를 막았다.** `CanSwitchProject()` 는 파일로 연 프로젝트가 없을 때만 참이다. 파일 메뉴의 `새 프로젝트`·`프로젝트 열기`·연결 항목은 그때만 그리고,
  `RequestOpenProject`·`RequestNewProject` 는 경고만 남기고 돌아가며, `CreateProject` 도 파일을 쓰지 않는다(만들고 넘어가는 길이라).
  확인한 다른 길: 두 메뉴는 행동 표(`EditorActionRegistry`)가 아니라 `DrawRootMenuBar` 가 직접 그리고, 단축키·가이드(`EditorGuide`)·제어 포트에는 프로젝트를 여는 행동이
  없으며 최근 프로젝트 목록도 없다. `SwitchToProject` 는 비공개이고 위의 두 요청만 부른다. 확인용 씬(프로젝트 파일 없이 띄운 에디터)은 "프로젝트가 없다" 로 본다.
  저장하지 않은 것을 묻는 `AskBeforeLeaving(OpenProject·NewProject)` 는 그 상태에서만 닿는다.
  **시험.** `EditorHostArgument` 묶음(해석·연결 명령의 모양·시험 자리 `HKCU\Software\JBroEngineTests` 에 쓰고 읽고 지우기·남의 연결을 지키는 지우기·
  진짜 `JBroEditorHost.exe` 를 한글 폴더의 `.jproject` 로 띄워 종료 코드 0, 없는 프로젝트 2, 모르는 옵션 64), `EditorApplication` 묶음의
  `TestProjectItemsShowOnlyWithoutAProject`(프로젝트가 없으면 파일 메뉴에 세 항목이 있고, 메뉴와 같은 요청으로 열면 사라지며 `프로젝트 저장` 은 두 때 모두 있다)와
  `TestRegisteringTheProjectFileTypeFromTheEditor`(`fileTypeClassesKey` 로 시험 자리에 쓴다). 열린 프로젝트에서 새 프로젝트·열기를 부르던 두 시험
  (`TestNewProjectCreatesAndOpensIt`, 노드 그래프의 저장 안 한 변경)은 새 규칙에 맞게 고쳤다 - 3D 새 프로젝트는 프로젝트 없는 두 번째 에디터에서 만든다.
  진짜 연결(`HKCU\Software\Classes`)은 시험이 건드리지 않는다.
  **시험이 잡은 것 둘.** (1) 지우기가 남의 연결까지 지웠다 - `RegDeleteKeyW` 는 값이 남은 키도 지우므로(하위 키만 막는다) 다른 프로그램을 가리키는
  확장자 키가 통째로 사라졌다. 값도 하위 키도 없을 때만 지운다. (2) 프로젝트 없는 에디터에서 연 새 프로젝트 팝업이 세로로 5.5px 치우쳤다 - 내용에 맞추는
  높이가 가운데를 붙드는 세 프레임이 지난 뒤 160 → 149 로 줄었다. 사람이 옮기지 않은 팝업은 크기가 바뀌면 다시 가운데에 붙든다(`EditorPopup` 의 지난 크기).
  **실측(2026-11-16, 이 PC, 스마트 앱 컨트롤을 끈 뒤).** `EditorHostArgument`·`EditorApplication`(850 초) 통과. 전체 시험은 이 변경에 닿지 않는 세 묶음이
  이 PC 에서 실패한다: `PlatformContract`(종료 뒤 COM 상태 `shutdown must turn off exactly the COM the platform turned on`), `TextureBinding`
  (`the validation handle must actually report` - D3D12 디버그 계층), `DebugAdapter`(`No loaded script module has code on this line yet`, 두 번 재현).
  셋을 빼고 나머지 묶음은 모두 통과했다(첫 실패에서 멈추는 시험기라 실패한 묶음 뒤를 나눠 돌렸다). 기즈모 `E must switch to rotation` 은 세 번 중 두 번
  흔들렸다 - 위의 `[열림]`(키보드 시험) 그대로이고 이번 변경은 키를 보내지 않는다. 탐색기에서 실제로 두 번 눌러 보기는 하지 않았다(진짜 연결을 쓰지 않았다).

- **D-388. 2D 를 잠시 멈추고 3D 를 먼저 한다. 3D 남은 일은 사용자 흐름에서 막히는 순서로 매긴다.** (2026-11-16,
  사용자: "2d 잠정 중단하고 3d 우선 작업할건데 사용자 흐름에서 필요한 기능 우선순위로 나열해봐", "문서에 반영")
  Updates: D-116 의 "3D 는 2D 뒤의 순서다". 나누어 적는 방식(공용·2D·3D)은 그대로다.
  2D 남은 일은 지우지 않고 `todo-2d.md` 에 그대로 둔다 - 멈춘 것이지 버린 것이 아니다. 3D 를 막는 2D 결함만 손댄다.
  순서는 3D 프로젝트를 만들어 → 놓고 → 모양을 바꾸고 → 꾸미고 → 움직이고 → 부딪히고 → 내보내는 흐름에서 처음 막히는 곳부터다.
  P0 3D 프로젝트를 여는 에디터 시험과 새 프로젝트 기본 상태, 빌트인 도형과 만들기 메뉴, 메시 에셋 임포트(glTF 먼저) /
  P1 재질 첫 구현(RHI 상수 버퍼 먼저, D-322 의 RHI 확장과 함께), 3D 조명, 깊이 텍스처 프레임 슬롯 /
  P2 3D 스크립트 마무리(`GameScript3D`·3D 시험 DLL·`Load` 실측), 기즈모 다듬기 / P3 3D 물리, 3D 게임 빌드 실측.
  항목과 근거는 `todo-3d.md` 의 "우선순위" 절이다.
  사용자 확인이 남은 것: 조명 컴포넌트를 새로 두는 것(새 컴포넌트), 3D 물리를 직접 짤지 외부 라이브러리를 쓸지. 이 둘은 그 항목에 닿기 전에 묻는다.

- **D-387. 분석은 이름으로 찾는 색인을 든다: `AnalysisResult` 의 `TypeIndex`(타입 이름 → 처음 것)·`ChildIndex`(부모 → 자식)·`MemberIndex`(`MemberKey(부모, 이름)` → 자식), `SourceText` 의 줄 시작 표, 분석기 안의 출현 중복 색인. 큰 문서의 분석이 필드 수에 거의 비례한다.**
  (2026-11-17, Script QA 결함 8, DECISIONS-NEEDED Q4 사용자 결정 "Aㄱㄱ" - 프로파일로 지배 경로를 확인한 뒤 부모→자식·이름→타입 색인)
  Updates: lsp-plan §4(증분 분석은 같은 길로 색인을 다시 세운다).
  (1) 지배 경로(확인): 프로파일러(VS 진단 수집기)는 서비스를 쓸 수 없어 단계·문장마다 시간을 재는 임시 계측(커밋하지 않음)으로 좁혔다. 8,000 필드에서 선언 단계 `ValidateDeclarations` 18.9 s·`CollectMembers` 7.3 s 였고, 그 안에서 `Location`(줄·열 만들기가 **파일 처음부터 줄바꿈을 셈**)과, 소유 범위에서 중첩 타입을 찾는 `ResolveTypeId → NestedTypePath → Members` 가 **스크립트의 자식 8,000 개를 이름 비교로 훑는** 것이 대부분이었다. 타입 이름 색인·출현 색인만으로는 33 s → 24 s, 줄 시작 표로 17 s, (부모, 이름) 색인으로 1.7 s.
  (2) 색인은 분석이 심볼을 더하는 `Add` 한 곳에서만 늘고, 심볼의 Name·Type·Parent·Kind 는 더한 뒤 바뀌지 않는다(코드로 확인). 증분 분석도 새 결과에 `Add` 로 다시 쌓는다.
  (3) 시간(Debug, `F:\AI\scriptqa\fix\tools\q4_measure.py` - 명령줄은 첫 줄 오류로 생성 생략, 언어 서버는 열기부터 첫 진단까지):

  | 필드 | 명령줄 전 | 명령줄 후 | 언어 서버 전 | 언어 서버 후 |
  |---|---|---|---|---|
  | 1,000 | 1.37 s | 0.29 s | 0.82 s | 0.18 s |
  | 2,000 | 2.50 s | 0.35 s | 2.01 s | 0.20 s |
  | 8,000 | 33.22 s | 0.85 s | 26.10 s | 0.69 s |
  | 10,000 | 49.33 s | 1.05 s | 40.55 s | 0.88 s |

  (4) 분석 도중의 `$/cancelRequest`·`shutdown` 처리(취소 지점, 선택지 C)는 결정에 들지 않아 하지 않았다 - 10,000 필드도 1 s 안에 끝나 기다림이 짧아졌다.
  (5) 시험: `ScriptCompilerAnalysis` 의 `TestIndexesSurviveIncrementalEdits`(전체·증분·본문만 바꾼 증분 뒤 색인 셋이 심볼 목록을 훑은 답과 같고, 진단이 처음부터 다시 분석한 것과 같다).

- **D-386. 이항 연산의 왼쪽이 문자열 리터럴이면 생성 C++ 은 그것을 먼저 `JBro::String` 으로 만든다. `"a" + "b"` 는 이어 붙이고 `"a" == "a"` 는 글을 비교한다.**
  (2026-11-17, Script QA 작업 지시서 3 의 R3-2 측정 중 새로 찾음)
  Updates: jbroc-rules §14(`jbroc` 통과 → MSVC 실패의 꼴이 하나 더 있었다).
  (1) 전에는 문자열 리터럴이 원시 C++ 리터럴로 나가 `"a" + "b"` 가 두 포인터의 덧셈(C2110)이었고 깊이 2 에서도 빌드가 멈췄다. `"x" == "x"` 는 컴파일되지만 주소를 비교해 결과가 컴파일러에 달렸다.
  (2) 오른쪽만 리터럴인 `text + "a"` 는 왼쪽이 `String` 이라 전부터 맞았다.
  (3) 시험: 생성 시험 DLL 의 `StringLiterals.jscript` 를 `ScriptDLLLoader` 가 실제로 돌린다(`"a" + "b" + "c"` 가 `"abc"`, 리터럴 비교 셋이 참). 고치기 전 이미터로는 그 표본이 C2110 으로 빌드되지 않는다.

- **D-385. 필드 어트리뷰트 인자의 종류를 분석이 본다: `range`·`clamp` 는 숫자 리터럴(앞의 `-` 포함), `name`·`tooltip`·`category`·`visiblewhen` 은 문자열 리터럴. 아니면 그 인자 자리에 `JBC3051`.**
  (2026-11-17, REVIEW R4-3 - 근거는 jbroc-rules §3.2 [확정] "필드 어트리뷰트: 모르는 이름, 인자 개수·타입")
  Updates: D-372(이름·개수에 더해 종류), jbroc-rules §16 끝 문장, D-105(번호표에 3051).
  (1) 까닭: 생성기는 인자를 C++ `constexpr` 어트리뷰트(`Attribute::Range(Float, Float)`·`Name(const char*)`)에 그대로 넣는다. `[range("a", 1)]`·`[range(0, top)]`(필드)·`[tooltip(5)]` 은 분석을 지나 생성 C++ 에서 멈췄다.
  (2) 메시지 키 둘(`attribute_argument_number`·`attribute_argument_text`), 같은 코드. 명령줄과 언어 서버가 같다.
  (3) 시험: `lsp_process_tests.py` 의 `test_field_attribute_diagnostics_match_command_line` 에 네 경우(문자 범위·필드 범위·숫자 툴팁·맞는 것).

- **D-384. 생성 단계 오류는 진단과 같은 모양으로 표준 출력에 낸다: `<경로>(<줄>,<열>): error JBC4001: <번역된 머리> <글>`, 자리가 없으면 `jbroc : error JBC4001: <…>`.**
  (2026-11-17, REVIEW R4-1)
  Updates: D-372 (3)(`jbroc: C++ emit error: <경로>(<줄>,<열>): <글>` 을 바꾼다), jbroc-rules §11.3·§16, D-105(번호표에 4001 - 생성 단계, 내부 오류에 가깝다).
  (1) 확인: 에디터 `ScriptBuild::ParseDiagnosticLine` 은 `: error `·`: warning ` 을 찾으므로 옛 줄(`… emit error: …`)은 진단이 아니었다 - 빌드 결과에는 `MSB3073`(명령 종료 1) 한 줄만 남고 눌러 열 자리가 없었다.
  (2) 번역 머리 `jbroc.emit.unsupported`(「C++ 생성기가 이 코드를 아직 내리지 못합니다(컴파일러가 받지 말았어야 할 코드일 수 있습니다): {0}」). 글({0})은 생성기의 영어 원문이다.
  (3) 지금 사용자 입력으로 닿는 생성기 오류는 `CaptureBinding` 둘뿐이다(D-382, 결정 대기) - 나머지는 분석이 먼저 막는다. 이 모양은 방어선이다.
  (4) 시험: `ScriptBuild` 의 `TestEmitErrorsAreReadAsFileDiagnostics`(옛 줄은 진단이 아니고, 새 줄은 파일·줄·열·코드로 읽히며 경로의 괄호도 견딘다, 자리 없는 줄은 파일 없는 오류).

- **D-383. 생성 C++ 은 엔진 함수의 `String`·`Int` 매개변수(카탈로그가 선언한 타입 그대로일 때)에 넘기는 인자를 `JBro::ScriptGuard::Argument(…)` 로 감싼다. 대리자는 `const char*`·`const String&`·`std::string_view` / 모든 `IntegerType<U>` 로만 바뀌어, 엔진 쪽 `const char*`·`UInt32`·`NameId` 매개변수에 변수를 넘길 수 있다.**
  (2026-11-17, REVIEW R2-2 의 전수 시험이 찾음)
  Updates: jbroc-rules §5.2(엔진 호출의 인자).
  (1) 전에는 리터럴만 됐다(`"slot"`·`1` 은 원시 C++ 리터럴이라 저절로 바뀐다). `String` 변수 → `const char*`, `Int` 변수 → `UInt32`(레이어 마스크)·`InputActionId`(`NameId`) 는 C2664 였다. 투영과 무관한 일반 호출(`Save.Exists(slot)`)도 같았다.
  (2) 제네릭 매개변수(`Table.Find` 의 `K`)는 감싸지 않는다 - 템플릿이 대리자를 그대로 받아 비교에서 멈췄다. 리터럴용 오버로드(`const char*`, 정수)가 있다.
  (3) 한계: 같은 이름의 엔진 오버로드가 `const char*` 와 `String` 을 둘 다 받으면 C++ 에서 모호해진다. 카탈로그의 투영 함수 전수 시험에는 그런 짝이 없었다(일반 함수 전체는 재지 않았다).
  (4) 시험: `ScriptProject` 의 `TestEveryProjectedEngineFunctionBuildsOrIsRejected`(인자를 모두 변수로 넘긴다), 생성 시험 프로젝트(`/W4 /WX`)의 `EngineArguments.jscript`.

- **D-382. 카탈로그 자유 함수(`GetKeyName`·`FindKeyByName` 등)와 엔진 enum 멤버(`Key.A`)를 생성기가 푼다. 출력 인자 투영 중 생성기가 내리지 못하는 꼴은 분석이 호출 자리에 `JBC3050` 으로 거절한다 - 판정은 분석과 생성기가 같이 쓰는 `CanEmitOutputProjection` 하나다.**
  (2026-11-17, REVIEW R2-2·R4-2 - 리뷰가 고른 두 길 중 (가) 이름 풀이는 구현, (나) 버퍼·길이 꼴은 분석 진단)
  Updates: jbroc-rules §14("아직 내리지 못하는 것") · §16(`unresolved name`), D-105(진단 번호표에 3050).
  (1) 전에는 분석·언어 서버가 통과시키고 생성 단계에서 위치 없는 영어 한 줄로 멈췄다: 버퍼와 길이(`Text.CopyText`·`Network.TakeMessages`·`Session.TakeEvents`·`Uuid.Parse`·`Uuid.ToText`), 네이티브 출력의 원소 타입이 다른 것(`Save.ReadBytes` - `Array<std::byte>` 가 스크립트에는 `Array<Int>`, 카탈로그의 `NativeOutputDiffers`), 그리고 카탈로그 자유 함수·엔진 enum 멤버 전부.
  (2) 지금: 자유 함수 넷(`Find*ByName`)과 일반 자유 함수·엔진 enum 은 내린다. 위의 여섯은 `JBC3050`(「엔진 함수 X는 아직 JBroScript에서 부를 수 없습니다 …」) - 편집 중에도 보인다. 결과 필드를 섞는 `CaptureBinding` 둘(`InputCapture`)은 언어 서버 계약(lsp-plan §5)이 받으므로 거절하지 않고 사용자 결정 대기(DECISIONS-NEEDED Q9) - 아직 빌드에서 멈춘다.
  (3) 시험: `ScriptProject` 의 `TestEveryProjectedEngineFunctionBuildsOrIsRejected` - 카탈로그를 코드에서 읽어 투영 함수 29 개를 모두 부른다: 21 개는 한 프로젝트로 실제 MSBuild 성공, 6 개는 호출 줄마다 `JBC3050`(생성기에 닿지 않음), 결정 대기 목록이 정확히 `CaptureBinding` 둘인지. 함수가 늘면 시험이 따라 는다.

- **D-381. `?.` 는 사슬 끝까지 건너뛴다: `a?.b.c` 에서 `a` 가 없으면 `.b.c` 를 모두 건너뛰고 값은 없음이며, 콜백은 계속 돈다.**
  (2026-11-17, Script QA 결함 2 의 (c) 를 고치며 바뀐 실행 의미, REVIEW R2-4)
  Updates: jbroscript-syntax §16("`?.`는 조용히 건너뛰고" 가 사슬의 어디까지인지 적지 않았다), jbroc-rules §14.
  (1) 분석은 처음부터 사슬 끝까지 넘겼다(`Analysis.cpp` 의 `receiver.NullSafe`). 이미터만 `?.` 가 붙은 마디만 건너뛰고 이어지는 `.c` 를 `Require` 로 내려, `a` 가 없으면 그 콜백의 나머지를 멈추고 오류를 남겼다. 커밋 `662440df` 가 이미터를 분석과 맞췄다 - 사용자에게 보이는 동작이 바뀌었으므로 여기 적는다.
  (2) 시험: `ScriptDLLLoader` 가 생성 시험 DLL 의 `NullSafeChain.jscript` 를 실제로 돌린다 - `a` 가 없을 때 `a?.b.c`·`a?.b.c ?? d`·`a?.Method().x` 와 콜백의 마지막 문장까지 실행, 있을 때 값 7, 어느 쪽도 오류 로그 없음. 옛 이미터로는 첫 접근에서 콜백이 멈췄다.

- **D-380. C++ 핸들(`Handle::GameObject`·빌트인 컴포넌트 핸들·`Layer`)의 무효 접근 경고는 호스트 로그로 간다. 게임 DLL 안의 엔진 코드는 새 선택 컨텍스트 블록 `ScriptLogContext`(버전 붙은 POD, 함수 포인터 하나)로 호스트 `Log::WriteGrouped` 에 쓰고, 같은 연산은 한 묶음이다.**
  (2026-11-17, Script QA REPORT §3 문서 어긋남 8, DECISIONS-NEEDED Q5-3 사용자 결정 "에디터로그로 보내야지")
  Updates: ProjectRule §6.1("로그를 남기고" 의 자리), D-44(호스트가 DLL 에 주는 블록이 하나 는다 - 선택 블록이라 요구 목록과 옛 DLL 은 그대로), D-317(스크립트 오류는 그대로 `ScriptErrorContext`).
  (1) 전에는 `fprintf(stderr, "JBro warning: …")` 라 에디터 창에서는 보이지 않았다. 게임 DLL 은 `JBroRuntime` 을 정적으로 링크하므로 그 사본의 `Log` 고리도 아무도 보지 않는다.
  (2) `ScriptErrorContext` 를 넓히지 않은 까닭: 그 계약은 오류 수준 고정이고 크기가 `static_assert` 로 묶여 있어 바꾸면 모든 스크립트 DLL 이 다시 빌드돼야 한다. 새 블록은 요구 목록에 넣지 않으므로 이 블록이 없는 호스트·DLL 과도 실리고, 묶지 않은 프로세스(호스트 자신)에서는 같은 함수가 곧바로 `Log` 에 쓴다(`WriteEngineLog`).
  (3) 무효한 경우에만 글자를 만든다(스택 버퍼, 힙 없음). 묶음 키는 `handle.<타입>.<연산>`, 분류 `script`, 수준 경고.
  (4) 시험: `ScriptDLLLoader` - 생성 시험 DLL 안에서 무효 핸들에 `SetActive` 두 번·`IsActive` 한 번 → 호스트 로그에 경고 묶음 둘(2 회·1 회). `UserScenario` 의 `TestHandleWarningsShowInTheLogPanel` - 다섯 번이 한 묶음이고 로그 탭이 앞에 서며 화면(`editor_handle_warning_log`)에 `[script] GameObject::SetActive on invalid handle (id=0) (5)` 한 줄이 경고 색으로 보인다(직접 열어 봄).

- **D-379. `jbroc` 명령줄 진단 줄(구문·의미·생성기 오류)의 열은 글자(코드 포인트) 단위다. 내부 위치(`SourceLocation.Column`)는 UTF-8 바이트 그대로이고 줄을 쓸 때 `CharacterColumn` 으로 바꾼다.**
  (2026-11-17, Script QA REPORT §3 문서 어긋남 7, DECISIONS-NEEDED Q5-2 사용자 결정 "ㅇㅇ")
  Updates: jbroc-rules §11.3(진단 한 줄의 열 단위), D-105.
  (1) 전에는 바이트 열이라 `return "가나다" + missingName` 의 이름이 30 열로 나왔다(글자로 24). VS Code `$msCompile` 와 에디터 `빌드 결과` 는 글자로 읽는다.
  (2) `FormatDiagnosticLine` 이 원문을 받는다(열을 세려면 줄의 글이 필요하다). 생성기 오류(`CppEmitter` 의 `Error`)도 같은 함수로 센다.
  (3) 시험: `ScriptCompilerCommandLine` 의 `TestColumnsCountCharacters`(의미·구문·BOM·생성기 오류 넷), `ScriptBuild` 의 `TestTheCompilerSpeaksTheEditorLanguage` 가 한국어·영어 에디터의 빌드 결과에서 한글 뒤 진단이 5 줄 24 열인지 본다.

- **D-378. 문서가 정하지 않았던 JBroScript 계약 둘을 지금 동작대로 적는다: 엔진 훅에는 `callback`·`override` 를 둘 다 쓸 수 있고(권장 `callback`), `jbro/editFieldSettings` 의 `position` 은 요약 응답의 `selectionRange.start`(필드 이름의 첫 글자)다.**
  (2026-11-17, Script QA REPORT §3 문서 어긋남 3·13, DECISIONS-NEEDED Q5-1·Q5-4 사용자 결정 "1. 둘다 허용 … 4. 권고대로")
  Updates: jbroscript-syntax §5.2(엔진 훅의 `override` 를 금하지 않는다), jbroscript-language-server-plan §3(편집 요청의 위치), script-summary-debugger 의 언어 서버 줄.
  (1) 코드는 바뀌지 않는다 - 분석기는 전부터 엔진 훅의 `override` 를 훅으로 표시했고(`ScriptSummaryTests`), 서버는 이름 범위의 시작과 정확히 같은 위치만 받는다(`Summary.cpp` `EditFieldSettings`). 다른 위치는 `-32602`.

- **D-377. 멤버 없는 enum 은 C++ 처럼 받는다(생성기가 이름 붙은 값이 없는 설명서 `DefineEmptyEnumTypeDescriptor` 를 낸다). 값으로 담는 필드가 돌아서 자기 타입을 담으면 분석 진단 `JBC3048` 이다.**
  (2026-11-17, Script QA 결함 4 의 나머지, DECISIONS-NEEDED Q2 사용자 결정 "빈enum건은 권고안대로" - 빈 enum 허용, 소유 순환은 새 진단)
  Updates: D-372 (3)(빈 enum·소유 순환은 사용자 결정 대기 → 정함), jbroc-rules §16 표의 두 줄, jbroscript-syntax §7.2·§8.3, D-105(진단 번호표에 3048. 3047 은 쓰지 않았다 - 결정 줄이 3048 을 적었다).
  (1) 빈 enum: 전에는 생성기가 `cannot reflect an enum without members` 로 멈췄다. 엔진 `EnumDescriptor.h` 의 `DefineEnumTypeDescriptor` 는 `Count > 0` 을 `static_assert` 로 막으므로 멤버 없는 enum 전용 `DefineEmptyEnumTypeDescriptor<E>(이름)` 를 더했다 - 목록은 비고, 글자로 바꾸기는 언제나 실패한다(이름 없는 값을 숫자로 지어내지 않는다는 기존 규칙 그대로).
  (2) 소유 순환: 필드가 값으로 담는 사용자 `class`·`struct`(`ref T` 값 포함)를 따라, 그리고 부모 부분을 따라 자기 타입으로 돌아오면 그 필드에 `JBC3048`. `script`(핸들)·`Array`·`Table`·정적 필드는 사슬을 끊는다. 순환 위의 필드마다 낸다. 편집 중(언어 서버)에도 보인다. 생성기의 같은 검사는 방어선으로 남는다.
  (3) 남은 영향(코드로 확인, 실행으로 재지 않음): 빈 enum 타입의 `[prop]` 필드는 저장할 이름이 없어 `WriteReflectedValue` 가 "this value refused to be written" 로 실패한다 - 어떻게 할지는 사용자 결정 대기(DECISIONS-NEEDED Q8).
  (4) 시험: `ScriptCompilerCommandLine` 의 `TestEmptyEnumsAndOwnedCycles`(빈 enum 종료 0, 자기·두 타입·부모를 거친 순환은 필드 자리의 `JBC3048`, `Array`·정적·핸들은 진단 없음), `lsp_process_tests.py` 의 `test_owned_field_cycle_matches_command_line`, 생성 시험 프로젝트(`/W4 /WX`)의 `EmptyEnum.jscript`.

- **D-376. 함수 하나에서 블록 `{ }` 은 32 겹(`MaxBlockDepth`)까지다. 함수 몸이 1 이고 `if`·`while`·`for`·`case`·`default` 몸이 하나씩 더한다. 넘으면 파서가 그 블록의 `{` 자리에 `JBC2016`(위치·번역 있음)을 내고, 명령줄과 언어 서버가 같다. `else if` 사슬은 겹으로 세지 않는다.**
  (2026-11-17, DECISIONS-NEEDED Q6 사용자 결정 "권고안대로 ㄱ" - 블록 겹 상한 32 를 언어 규칙으로, Q1 의 파서 겹 세기를 그대로)
  Updates: D-374 (4)(블록 겹에는 상한이 없다 → 32), D-105(진단 번호표에 2016), jbroscript-syntax §22 의 [열림] → §23.
  (1) 까닭(실측, Debug MSBuild): 순수 if 중첩은 생성 C++ 이 80 겹까지 빌드되고 90 겹에서 C1061, `??` 100 겹(식 상한)은 if 40 겹 안에서 빌드·80 겹 안에서 C1061 이었다. `jbroc` 은 if 수천 겹에서 스택이 넘쳤고(Debug `--emit-project` 5,000 겹, 언어 서버 30,000 겹에서 서버 전체가 종료 3). 32 는 `??` 100 겹과 함께 MSVC 한계 안에 확실히 든다.
  (2) 넘는 블록은 읽지 않고 짝 맞는 `}` 까지 재귀 없이 건너뛴다 - 60,000 겹도 진단 하나로 곧바로 끝난다(Debug 1 s 남짓).
  (3) `else if` 를 세지 않은 것은 사슬 40 개 같은 평범한 코드를 막지 않기 위해서다. 그런데 생성 C++ 은 `else if` 도 겹쳐 MSVC 가 사슬 125 개에서 C1061 이고 `jbroc` 은 Debug 에서 사슬 16,000 개에 넘친다 - 사슬 길이를 어떻게 할지는 사용자 결정 대기(DECISIONS-NEEDED Q7).
  (4) 시험: `ScriptCompilerCommandLine` 의 `TestDeepBlocksAreRejectedWithAPosition`(if·while·for·switch 마다 몸 포함 32 겹은 종료 0, 33·60,000 겹은 `JBC2016` 하나, 자리는 넘친 블록의 `{`, `else if` 40 개는 지남), `lsp_process_tests.py` 의 `test_block_depth_limit_matches_command_line`, 생성 시험 프로젝트(`/W4 /WX`)의 `DepthLimits.jscript`(블록 32 겹 안의 `??` 100 겹과 `else if` 40 개가 MSVC 로 빌드된다). Q1 시험에서 Debug `jbroc` 을 if 블록으로 넘치게 하던 단계는 이 규칙으로 닿을 수 없어 뺐다 - 넘침 처리는 `TestTheStackGuardCatchesOverflow` 의 `RunOnLargeStack` 직접 시험이 두 구성에서 지킨다.

- **D-375. 엔진 구현 타입(`Canvas`·`Object::GameObject`)은 스크립트 헤더에 불완전 타입의 이름으로만 보이고 쓸 수 없다. ProjectRule §5 의 "선언조차 나타나지 않는다" 를 이 문장으로 바꾼다.**
  (2026-11-17, Script QA 결함 6, DECISIONS-NEEDED Q3 사용자 결정 "권고안대로 ㄱ")
  Updates: D-42(스크립트는 구현 타입의 선언 자체를 받지 않는다 → 이름은 보이되 정의는 받지 않는다), ProjectRule §5.
  (1) 지금 동작(확인): SDK 사본의 `GameScriptBase.h`·`GameObjectHandle.h`·`Ref.h`·`ComponentHandle.h` 가 `class Canvas;`·`namespace Object { class GameObject; }` 를 전방 선언하고 비공개 자료·친구에 쓴다. 그래서 스크립트에서 `JBro::Canvas* p = nullptr;` 는 컴파일되고, 멤버 사용·`sizeof` 는 C2027 이다.
  (2) 선언까지 숨기는 안(기반·핸들의 자료를 불투명 저장부로)은 `GameScriptBase` 배치와 스크립트 DLL ABI(§6.2)를 바꾸므로 다음에 ABI 를 올릴 때의 후보로 남긴다. 스크립트 대상에서만 다른 이름으로 별칭하는 안은 ODR 위험으로 버렸다.
  (3) 시험: `ScriptProject` 의 음성 시험이 프렐류드만 include 한 사용자 스크립트에서 `sizeof(JBro::Canvas)`·`sizeof(JBro::Object::GameObject)`·`canvas->` 멤버 사용이 실제 MSBuild 로 C2027 인지 본다. REPORT §3 문서 어긋남 9 를 닫는다.

- **D-374. JBroScript 식 하나는 100 겹(`MaxExpressionDepth`)까지 쓸 수 있다. 넘으면 파서가 `JBC2015`(위치·번역 있음)로 거절하고, 명령줄과 언어 서버가 같은 자리에 같은 글을 보인다.**
  (2026-11-17, Script QA 결함 3 의 나머지, DECISIONS-NEEDED Q1 사용자 결정 "권고안대로 ㄱ" - 최대 식 깊이를 언어 규칙으로, 숫자는 MSVC 한도를 재고 그 아래로)
  Updates: jbroc-rules §15(큰 스택은 남기고 식은 이 규칙으로 막는다), D-105(진단 번호표에 2015 가 는다), jbroscript-syntax §22(새 절).
  (1) 깊이는 식 노드가 뿌리에서 잎까지 이어지는 수다. `1 + 1 + 1` 은 3, `((1))` 은 3, `-(-1)` 은 4, `Id(Id(1))` 은 3, `a ?? b ?? 0` 은 3. 파서가 노드를 만들 때 세고, 괄호·단항·호출 인자·`??` 의 오른쪽처럼 파서가 스스로 재귀하는 자리는 들어갈 때 같은 수로 센다.
  (2) 숫자의 근거(REVIEW R3-2 실측, Debug MSBuild): 생성 C++ 은 덧셈·괄호·`and`·문자열 변수 덧셈·곱셈·단항·호출·`not`·비교 사슬이 깊이 512 까지 빌드되고 1,000(단항·호출)·2,000(모두)에서 C1026, `?.` 사슬은 320 까지 되고 384 에서 C1026,
  **`??` 사슬은 겹마다 람다 블록을 열어 121 까지 되고 124 에서 C1061(블록 중첩)이다.** 100 이면 `??` 100 겹이 if 블록 40 겹 안에서도 빌드된다(80 겹 안에서는 C1061).
  (3) 넘는 노드는 만들지 않고 안쪽 식을 돌려준다 - 문장이 끝까지 읽히고 `return` 의 타입 오류 같은 연쇄 진단이 붙지 않아 진단은 `JBC2015` 하나다. 위치는 그 식이 시작하는 자리(괄호·단항·`??` 는 한도를 넘는 겹)다.
  (4) `jbroc` 진입점의 256 MB 스택과 넘침 처리(종료 3)는 남는다 - 문장 블록의 겹에는 상한이 없다(Debug `--emit-project` 는 if 5,000 겹, 언어 서버는 30,000 겹에서 넘쳐 서버 전체가 끝난다. 순수 if 중첩은 MSVC 가 90 겹에서 C1061). 블록 겹을 언어 규칙으로 둘지는 사용자 결정 대기(DECISIONS-NEEDED Q6).
  (5) 같이 고친 것: `a ?? b ??`·`flag and ` 처럼 오른쪽이 빈 이항 연산은 분석이 빈 자리의 노드를 읽어 Debug 에서 단언으로 죽었다(Release 는 범위 밖을 읽었다). 분석의 `Node()` 가 빈 자리를 빈 노드로 읽는다.
  (6) 시험: `ScriptCompilerCommandLine` 의 `TestDeepExpressionsAreRejectedWithAPosition`(아홉 모양마다 100 은 종료 0, 101·60,000 은 `JBC2015` 하나·줄 12·종료 1, 빈 오른쪽 둘은 `JBC2005`)와 `TestTheStackGuardCatchesOverflow`(넘침 처리 함수 `RunOnLargeStack` 을 1 MB 스택으로 불러 구성과 무관하게 넘침을 받는다. Debug 는 명령줄 끝까지 if 블록을 늘려 종료 3 과 까닭을 본다), `lsp_process_tests.py` 의 `test_expression_depth_limit_matches_command_line`.

- **D-373. 에디터의 스크립트 빌드는 `jbroc` 진단을 에디터 언어로 받는다. 에디터가 MSBuild 속성 `JBroCompilerLocale` 을 넘기고 `JBro.GameScript.targets` 가 `jbroc --locale` 로 전한다.**
  (2026-11-17, Script QA 결함 5)
  Updates: D-299(빌드 명령에 속성이 하나 는다), D-105(`--locale` 을 빌드 타깃이 쓴다).
  (1) 전에는 빌드 타깃이 언어를 넘기지 않아 `jbroc` 기본값 `ko-KR` 로 고정되어, 영어 에디터의 `빌드 결과` 에 JBroScript 진단만 한국어로 섞였다.
  (2) 에디터 언어는 언어 서버와 같은 규칙으로 바꾼다(`ScriptBuild::CompilerLocaleFor`): `ko` 로 시작하면 `ko-KR`, 그 밖은 `en-US` - 명령줄 `jbroc` 은 두 언어만 받고 다른 값은 종료 2 다. 빈 값이면 속성을 넘기지 않는다.
  (3) 에디터 밖 빌드(Visual Studio·MSBuild 직접)는 속성이 비어 지금처럼 `jbroc` 기본 언어다.
  (4) 시험: `ScriptBuild` 의 `TestTheCompilerSpeaksTheEditorLanguage`(영어·한국어 에디터에서 `.jscript` 오타를 실제로 빌드해 진단 글의 언어를 본다).

- **D-372. 필드 어트리뷰트의 모르는 이름은 `JBC3045`, 인자 수가 틀리면(`[prop(1)]` 포함) `JBC3046` 이다. 둘 다 분석이 내므로 명령줄과 언어 서버가 같은 자리에 같은 글을 보인다. 생성 단계에 남는 오류는 원본 파일과 줄·열을 앞에 붙인다.**
  (2026-11-17, Script QA 결함 4. 근거는 jbroc-rules §3.2 [확정] "필드 어트리뷰트: 모르는 이름, 인자 개수·타입")
  Updates: D-105(진단 번호표에 3045·3046 이 는다), jbroc-rules §3.2(이름·개수는 섰고 인자 **타입** 검사는 아직 없다).
  (1) 전에는 C++ 생성기(`CppEmitter.cpp`)만 이 둘을 보아서 `jbroc: C++ emit error: unknown reflected field attribute: rnage` 처럼 위치·코드·번역 없는 영어 한 줄로 빌드에서야 멈췄고, 언어 서버는 아무것도 보이지 않았다.
  (2) 목록은 요약·필드 설정 편집·생성기가 이미 쓰는 `FindFieldAttributeDefinition`(`Summary.cpp`) 하나다. 메시지 키 `jbroc.semantic.unknown_attribute`·`attribute_argument_count`, 두 번역표에 있다.
  (3) 분석으로 옮기지 않은 생성기 오류(지원하지 않는 모양·내부 상태)는 `jbroc: C++ emit error: <경로>(<줄>,<열>): <영어 글>` 이다. 빈 enum·소유 필드 순환을 언어 규칙(새 진단)으로 둘지는 사용자 결정 대기다. 분류는 jbroc-rules §16.
  (4) 시험: `lsp_process_tests.py` 의 `test_field_attribute_diagnostics_match_command_line`(같은 파일을 언어 서버와 `--emit-project` 로 - 코드·줄·열이 같다), `ScriptCompilerCommandLine` 의 `TestEmitErrorsNameTheSourcePosition`.

- **D-371. 스크립트 프렐류드(`<JBro/ScriptAPI.h>`, 2D·3D)가 값 필드의 리플렉션 설명서(`CoreTypeDescriptors.h`·`Math2DReflection.h`·`Math3DReflection.h`·`AssetTypesReflection.h`)를 들인다. 에디터 `새 스크립트` 의 틀은 필드 타입마다 include 를 더하지 않는다.**
  (2026-11-17, Script QA 결함 1. 사용자 승인 "CLI 에게 작업시키고 검수는 너가 해라" - 보고서 `F:\AI\scriptqa\REPORT.md` §2 결함 1)
  Updates: D-266 (6)(그때는 `Vector3` 만 틀이 `Math3DReflection.h` 를 더 들였다), D-334(SDK 사본은 입구에서 닿는 헤더만 옮기므로 프렐류드가 들이면 사본에도 들어간다).
  (1) 전에는 에디터가 내놓는 `Vector2`·`Color`·에셋 필드가 사용자 프로젝트에서 `TypeDescriptorOf.h C2338` 로 멈췄다 - 세 설명서를 include 하는 곳이 컴포넌트 데이터 헤더(스크립트 대상에서 `#error`)뿐이라
  SDK 사본(D-334)에 들어가지 않았고, 사용자가 직접 include 해도 C1083 이었다. D-266 (6) 의 "필드 타입 아홉이 모두 컴파일된다" 는 SDK 사본 전의 실측이다. JBroScript 의 `[prop] Vector2`·`Color` 도 같았다.
  (2) 설명서는 값 타입과 따로 두는 규칙(D-241)을 지킨다 - 값 타입 헤더(`Types/*`)는 그대로이고, 스크립트 입구인 프렐류드만 설명서를 들인다. 네 헤더는 `Field.h`·`Types/*`·`AssetTypes.h` 만 끌고 와서 데이터 헤더를 들이지 않는다.
  (3) 시험: `ScriptProject` 묶음의 `TestEveryOfferedFieldTypeBuilds` 가 `FieldType` 에서 에디터가 내놓는 종류를 읽어 한 스크립트에 모두 넣고(2D·3D), 2D 에는 JBroScript `[prop] Vector2`·`Color` 를 더해 실제 MSBuild 로 빌드한다. 고치기 전 코드에서 C2338 로 실패하는 것을 봤다.

- **D-370. 빌드 산출물은 `source/JBro.BuildPaths.props` 가 정한 한 자리에 쌓인다. `JBRO_BUILD_ROOT` 가 있으면 그 아래 체크아웃마다 `<폴더 이름>-<경로 해시>`, 없으면 체크아웃의 `BuildOutput` 이다.**
  (2026-11-05. 사용자 지시 "모든 산출물은 F에 쌓여야된다? 빠짐없이 빌드 경로 관리하게 바꿔" - 엔진 빌드 폴더가 C 드라이브의 체크아웃 안에 수 GB 쌓였다)
  Updates: D-334(스크립트 SDK 사본의 자리가 `Build/ScriptSdk` 에서 `<엔진 산출물>/ScriptSdk` 로), D-122(네트워크 산출물이 `source/JBroNetwork/Build` 에서 `<산출물>/Network` 로).
  (1) 전에는 엔진(`source/JBroEngine/Build`)·네트워크(`source/JBroNetwork/Build`)·런처(`bin`·`obj`)가 저마다 제 폴더 안에 썼고, 경로를 바꿀 수 있는 곳이 없었다(`JBroBuildDir` 에 조건이 없었다).
  이제 `JBro.BuildPaths.props` 가 `JBroOutputRoot` 를 정하고 그 아래 `Engine\`(엔진 모듈·시험·도구·디버그 어댑터·`ScriptSdk`)·`Network\`·`<csproj 이름>\bin`·`obj` 를 둔다.
  vcxproj 는 `JBro.Common.props` 로, csproj 는 `source/Directory.Build.props` 로 가져온다(`BaseIntermediateOutputPath` 는 SDK 가 읽기 전에 정해져야 해서 csproj 안에서는 늦다).
  (2) 자리를 환경 변수로 바꾼다 - 기계마다 드라이브가 달라 저장소에 드라이브를 적을 수 없다. 그 아래를 체크아웃의 폴더 이름과 경로 해시(`StableStringHash`)로 가른다 - 워크트리가 여럿이고
  `.codex/worktrees/*/JBroEngine` 처럼 폴더 이름이 같아도 서로 덮지 않는다.
  (3) 산출물이 체크아웃 밖이면 실행 파일에서 위로 올라가도 소스가 없고, 소스에서는 해시 든 폴더 이름을 모른다. 그래서 JBroCore 빌드(모든 프로젝트가 먼저 빌드한다 - 병렬 빌드가 같은 파일을 다투지 않게 한 곳)가
  체크아웃 뿌리의 `BuildOutput.txt`(산출물 자리)와 `Engine\EngineRoot.txt`(엔진 소스 자리)를 쓴다. `ScriptProject::FindEngineRoot` 는 위로 올라가며 표지를 따라가되 그 자리에 `JBro.GameScript.props` 가 있을 때만 믿는다.
  `mutate.py` 와 스크립트 편집기의 `JBroc` 찾기는 `BuildOutput.txt` 를 읽는다. 스크립트 API 카탈로그는 `__FILE__` 로 `Build/ScriptSdk` 를 짐작하던 것을 버리고 SDK 도구가 대응표에 적는 `ScriptSdk::Root` 를 쓴다.
  (4) 따르지 않는 것: 사용자 게임 프로젝트의 스크립트 DLL(`JBro.GameScript.props` 가 그 프로젝트 안에 둔다 - 엔진 산출물이 아니고 `.jproject` 의 `ScriptOutputLibraryPath` 가 그 자리를 안다),
  Visual Studio 의 `.vs`(MSBuild 밖), NuGet 패키지 캐시(`%USERPROFILE%\.nuget`), 커밋된 실행본 `build/`.

- **D-369. 셰이더 그래프는 노드 그래프 도메인 `Shader` 이고, 저장하면 그래프 옆에 `.hlsl` 을 쓴다. 머티리얼·패키지·렌더러는 그 파일만 본다.**
  (2026-11-03, [node-graph-plan.md](./node-graph-plan.md) §5. 사용자 지시 "남은거 전부 구현 ㄱ", 권고안대로 라이트 뒤에 했다)
  Updates: D-323(도메인이 하나 는다, 노드에 이름 `label` 이 는다), D-347(셰이더를 만드는 길이 하나 더 는다 - 계획이 말한 "그래프의 결과물").
  (1) 원본은 `.jgraph`(첫 키 `Domain: Shader`)이고 결과는 같은 이름의 `.hlsl` 이다. 머티리얼은 `.hlsl` 을 고른다. 만든 파일 첫 줄이 생성물임을 말하고, 저장할 때마다 덮어쓴다. 새 에셋 형식·새 로더를 두지 않아 패키지와 게임이 달라지지 않는다.
  (2) 노드: 입력 `UV`·`Tint`·`Source`·`Time`·`Normal`·`WorldPosition`·`Light`, 상수 `Float`·`Vector2`·`Vector3`·`Color`, 파라미터 `FloatParameter`·`ColorParameter`·`TextureParameter`, 수식 `Add`·`Subtract`·`Multiply`·`Divide`·`Lerp`·`Power`·`Sin`·`Cos`·`Saturate`·`Dot`, 벡터 `Combine`·`Split`, 결과 `Output`. 핀은 HLSL 처럼 서로 넓히고 좁혀 잇는다.
  (3) 만든 글자는 세 자리에서 모두 구워진다 - 자리에 없는 입력은 정해진 값이다(후처리의 `Normal` 은 +Z, `Light` 는 1). 결과에 닿지 않는 노드는 쓰지 않는다.
  (4) 파라미터 이름은 노드의 `label`(그래프 인스펙터의 `이름`)이고, 없으면 `param<번호>` 다. `ColorParameter` 는 이름이 `Color` 로 끝나도록 붙인다(머티리얼 인스펙터가 색 칸으로 보인다). 이름 겹침·`Output` 없음·텍스처 일곱은 만들지 않고 마지막 `.hlsl` 을 둔다. 까닭은 그래프 창에 보인다.
  **섰다 - 그래프 창 안의 미리보기와 셰이더 인스펙터에서 그래프로 가는 길은 없다.**

- **D-368. 오브젝트 하나의 머티리얼 파라미터는 렌더러의 머티리얼 인스턴스다. 파이프라인은 원본 것을 나눠 쓰고, 값을 모두 지우면 인스턴스도 사라진다.**
  (2026-11-03, [postprocess-plan.md](./postprocess-plan.md) §3.16. 사용자 지시 "남은거 전부 구현 ㄱ" - 권고안은 필요할 때까지 미루는 것이었으나 지시가 "전부" 였다)
  Updates: D-348(3)(덮어쓰기가 에셋 단위만이던 것), `SystemContextAbiVersion` 9.
  (1) 스크립트: `GetServiceContext().Material.FindParameter(렌더러 핸들, 머티리얼 아이디, 이름)`. 나머지 `Set*`·`Clear`·`ClearAll` 은 D-348 과 같다. 값은 파일 값 → 에셋 덮어쓰기 → 오브젝트 덮어쓰기 차례로 얹힌다.
  (2) 렌더러: `RegisterMaterialInstance(base, desc)`. 원본을 지우면 인스턴스도 사라진다. 스프라이트·메시는 인스턴스 핸들을 머티리얼처럼 내므로 오브젝트마다 배치가 끊긴다.
  (3) 라이브러리: `Resolve(asset, owner)` 는 인스턴스가 없으면 찾기가 늘지 않는다. 짓고 지우는 것은 `Update` 의 `SyncInstances` 가 덮어쓰기와 파라미터 판이 바뀔 때만 한다.
  **섰다 - 컴포넌트가 사라져도 그 오브젝트의 인스턴스는 `Clear`·`ClearAll` 전까지 남는다(자리 64 안에서). 인스펙터에서 오브젝트별 값을 고치는 길은 없다.**

- **D-367. `Light3D`(`Directional`·`Point`·`Ambient`) 컴포넌트가 뷰마다 라이트 블록으로 메시를 비춘다. 라이트가 하나도 없는 뷰는 지금까지의 고정 방향광이다.** **[대체됨 - D-406 (8): 원격의 D-407~D-409 로 대신했다.]**
  (2026-11-03, [framework3d-plan.md](./framework3d-plan.md) §4. 사용자 지시 "남은거 전부 구현 ㄱ", 권고안 "방향광과 점광부터, 그림자는 뒤로")
  Updates: D-348(1)(`JBroMeshLight(normal)` 이 `JBroMeshLight(normal, worldPosition)` 으로 바뀌고 `float3` 을 낸다 - 쓰던 셰이더는 호출을 고쳐야 한다), D-110.
  (1) 렌더러 `SubmitLight3D`, 뷰마다 16 개까지(넘치면 버리고 `droppedLight3DCount`). 블록은 빌트인 메시의 b1, 메시 머티리얼의 b2 이고 패스마다 상수 링에 올린다. 환경광만 있어도 고정 방향광을 쓰지 않는다.
  (2) 점광은 `(1 - 거리 / range)^2` 로 준다. 그림자는 없다.
  (3) 컴포넌트 `Component::Light3D`(오브젝트에 하나)·핸들 `Handle::Light3D`·`Light3DSystem`·`RenderWorld3D::SubmitLight`. 방향은 오브젝트의 앞(-Z)이다.
  **섰다 - 3D 그림자와 캔버스 뷰의 라이트 표시(2D 의 손잡이 같은 것)가 없다.**

- **D-366. 메시 에셋은 glTF(`.gltf`·`.glb`)다. 노드 변환까지 구워 한 덩어리로 싣고, 게임 패키지에는 푼 메시만 싣는다.** **[대체됨 - D-406(2026-11-19 main 통합)이 원격의 모델 임포트 D-391 로 대신했다. `MeshFile` 은 빠졌다.]**
  (2026-11-03, [framework3d-plan.md](./framework3d-plan.md) §4. 사용자 지시 "남은거 전부 구현 ㄱ", 권고안 "glTF 만")
  (번호: 커밋 메시지에는 D-365..D-368 로 적혔다. 합치기 전에 main 에 네트워크의 D-365 가 먼저 들어와 D-366..D-369 로 옮겼다.)
  Updates: D-111(`Mesh` 에셋이 실린다), D-232(패키지 블롭 `CookedMesh`), framework3d-plan §2.3.
  (1) 읽는 것: 기본 장면의 삼각형 프리미티브, POSITION·NORMAL·TEXCOORD_0, 임베드·GLB·바깥 버퍼. 법선이 없으면 면에서 만들고, 감김은 엔진의 앞면으로 뒤집으며, 음의 크기는 한 번 더 뒤집는다. 재질·스킨·애니메이션은 읽지 않는다. `.obj` 는 확장자만 `Mesh` 이고 읽기는 실패한다.
  (2) 서드파티를 새로 들이지 않았다 - 이미 있는 `nlohmann-json` 으로 직접 읽는다(cgltf 를 받지 않았다). `JBroAsset` 이 그 헤더에 기댄다.
  (3) 바깥 버퍼는 `IAssetSource::ReadSibling` 이고 에셋 폴더 밖(절대 경로·`..`)은 거절한다.
  (4) `MeshLibrary::ResolveHandle` 이 에셋을 렌더러에 올리고, 다시 읽히면(`dataGeneration`) 다시 올린다. 빌트인 정육면체는 그대로다.
  **섰다 - 메시마다 하나의 덩어리라 glTF 의 노드 나무는 오브젝트로 펼쳐지지 않는다. 에셋 썸네일도 없다.**
- **D-364. 레이어 에셋과 오브젝트 클립보드의 스크립트 필드도 캔버스 파일과 같이 읽는다. 에디터는 넣을 때 잇지 못한 필드를 로그와 경고 알림으로 알린다.**
  (2026-11-03, [cpp-script-plan.md](./cpp-script-plan.md) §3.5 남은 것. 사용자 지시 "고쳐" - D-349 가 남긴 것)
  Updates: D-349 (3)(둘을 엄격한 채로 둔 것), D-287(레이어 에셋 읽기), D-321(오브젝트 클립보드 읽기).
  (1) `ReadLayerText`·`ReadObjectsText` 도 `scriptNotes` 를 받는다. `ReadObjects` 가 스크립트 필드를 언제나 `ReadScriptFieldsLenient` 로 읽어, 엄격한 길이 없어졌다. 빌트인 컴포넌트는 그대로 엄격하다.
  (2) D-349 가 둘을 넓히지 않은 까닭은 알림을 받을 자리가 없어서였다. `AddLayerFromAssetCommand`·`PasteObjectsTextCommand` 가 첫 실행의 목록을 들고(`GetScriptNotes`) 에디터의 `AddLayerFromAsset`·`PasteLayer`·`PasteClipboard` 가 `NotifyScriptFieldsNotRead` 로 알린다. 다시 하기는 떠 둔 스냅샷을 되살리므로 다시 알리지 않는다.
  (3) 알림의 설명은 캔버스 열기와 다르다(`notify.script_fields_not_read_inserted`). 에셋과 클립보드의 글자는 그대로이고 값이 빠지는 것은 넣은 사본이라 "저장하면 파일에서 빠진다" 를 쓰지 않는다.
  (4) 시험(`ScriptHotReload`): `TestALayerAndTheClipboardReadAScriptThatLostAField` 가 한 판으로 쓴 레이어·오브젝트 글자를 필드를 지우고 타입을 바꾸고 더한 판으로 읽어 남은 값·기본값·켜짐·오브젝트 참조·알림 둘을 본다. `TestTheEditorWarnsWhenWhatItInsertsLostAField` 는 시험 DLL 을 실은 에디터에서 글자에 코드에 없는 필드를 넣어 붙여넣기·레이어 붙여넣기·레이어 에셋이 각각 경고하는지, 그대로인 글자와 다시 하기는 알리지 않는지 본다.
  뮤테이션 셋이 겨냥한 검사에서 죽었다: 레이어 에셋의 알림을 뺌("and the lost field is announced"), 레이어 붙여넣기의 알림을 뺌(같은 검사), 클립보드 읽기에 목록을 넘기지 않음("the removed field and the changed one are each reported once"). 붙여넣기의 알림을 뺀 변이는 돌리지 않았다.
  전체 시험(Debug, 이 PC 의 main 폴더, 기준 3c374755): 127 묶음이 모두 지났다(`all tests passed.`). Debug·Debug_Game2D 빌드 경고 0. 그 뒤 main 에 들어온 시험 `PostProcessPixel` 과의 합친 판은 그 묶음과 `ScriptHotReload` 만 다시 돌렸다.
  **섰다 - 실제 에디터 창에서 알림을 보는 확인은 남았다(시험은 알림의 무게와 제목까지 본다).**

- **D-363. 3D 스크립트를 돌리고 화면 UI 를 연다 - 스크립트 시스템을 새 공용 모듈 `JBroScriptRuntime` 으로 옮겨 3D 프레임워크도 세우고, 3D 스크립트의 기반 타입 `GameScript3D` 에 화면 UI 훅을 두며, 3D 스크립트 SDK 에 화면 UI 핸들만 연다.**
  (2026-11-01, [ui-plan.md](./ui-plan.md) §7.9. 사용자 지시 "열어줘", "둘 다 권고안대로" - 권고안은 런타임을 먼저 세우고 UI 훅·핸들을 여는 것이다.)
  Updates: D-362 (5)(3D 스크립트의 UI 핸들·훅은 열림 → 엶), D-207(2D 의 `GameScript2D` 규칙을 3D 의 `GameScript3D` 에도 둔다), ProjectRule §4 의 "선택하지 않은 Framework 의 헤더는 스크립트 타깃 include 경로에 넣지 않는다"(3D 는 화면 UI 핸들에 한해 2D 를 본다).
  찾은 것: 그때까지 3D 스크립트는 등록하고 붙일 수만 있고 돌지 않았다 - 수명 훅을 부르는 것은 2D 의 `ScriptSystem` 하나였다.
  (1) 런타임: `ScriptSystem` 은 차원 코드가 없어 그대로 새 Tier E 모듈 `JBroScriptRuntime` 으로 옮긴다(`<JBro/ScriptRuntime/ScriptSystem.h>`, 입력 체인 인터페이스만 `JBroScreenUi` 의 `UiHost.h` 에서 받는다).
      `Framework3D` 가 이것을 세운다: 시뮬레이션 켜고 끄기·한 프레임 진행·입력 체인(고정 스텝 앞)·중단점 프레임(`PrepareBreakFrames`·`EndBreakFrames`, 3D·화면 추출만 다시 돈다)이 2D 와 같다.
      화면 UI 의 버튼은 3D 에서도 이 체인의 `"UI"` 레이어에 선다(D-362 의 직접 넘기기를 대신한다).
  (2) `GameScript3D`(`Framework3D/Scripting/GameScript.h`): `GameScriptBase` 에서 파생하고 화면 UI 훅 열둘(`OnPointerEnter`~`OnListMeasure`, 2D 와 같은 이름·때)을 둔다. `RegisterScriptType3D` 는 `GameScriptBase` 에서 바로
      파생한 타입을 `static_assert` 로 거절한다. 가상 함수 표가 바뀌어 `Framework3DServiceContextAbiVersion` 을 3 으로 올린다. 훅은 `UiHookDispatcher3D` 가 `GameScript3D` 로 부른다. 3D 의 충돌 훅은 아직 없다.
  (3) 3D 스크립트 SDK: 3D 프렐류드가 `ComponentTypes2D.h` 와 화면 UI 핸들 스물다섯(트랜스폼·스프라이트·텍스트·위젯)을 include 하고, 3D 스크립트 타깃과 SDK 생성기의 뿌리에 `JBroFramework2D` 를 더하며,
      3D 스크립트 DLL 은 `JBroFramework2D.lib` 도 링크한다(핸들 구현). 사본에는 입구에서 닿는 헤더만 들어가므로 2D 의 월드 핸들(카메라·라이트·물리·오디오 리스너)과 2D 서비스는 3D 사본에 없다.
      2D 의 `Screen2DService`(`ScreenToLayer`·`IsPointerOverButton`)는 3D 에 열지 않았다(열림). 에디터의 3D 새 스크립트는 `GameScript3D` 에서 파생하고, 필드 종류는 화면 UI 핸들 넷(`Transform2D`·`SpriteRenderer2D`·
      `Text2D`·`Button2D`)을 3D 에도 내놓는다.
- **D-362. 5 부가 남긴 다섯을 세운다 - 둘째 뷰의 지우기는 브리지가 뷰포트를 덮는 빛 안 받는 사각형으로, 여러 줄 선택은 `Text2D` 의 강조 범위로, IME 는 실제 IMM 을 부르는 프로브로, 렌더 텍스처는 `.jrt` 에셋과 카메라의 대상으로, 3D 의 화면 레이어는 화면 UI 시스템을 새 모듈 `JBroScreenUi` 로 떼어 2D·3D 프레임워크가 같이 쓰게 한다.**
  (2026-10-31, [ui-plan.md](./ui-plan.md) §7.8. 사용자 지시 "1~5까지 작업 진행. 1번은 제안대로. 모듈을 뗌.")
  Updates: D-359 (2)(둘째 카메라의 지우기 색은 쓰이지 않음 → `clearViewport` 면 제 뷰포트를 칠한다), D-361 (7)(남긴 다섯 → 세움), D-237(3D 는 화면 레이어를 그리지 않음 → 그린다).
  (1) 둘째 뷰의 지우기: 렌더러는 그대로다(첫 뷰만 대상 전체를 지운다). 렌더 브리지가 첫 뷰가 아닌 카메라 뷰의 맨 앞에 그 카메라의 담는 영역(뷰의 역행렬로 옮긴 뷰 공간 사각형)을 덮는
      흰 스프라이트를 지우기 색·알파 1 로 낸다 - 뷰는 빛을 끈 채 시작하므로 빛을 받지 않고, 후처리는 지운 장면처럼 받는다. `Camera2D.clearViewport`(기본 참)로 끈다.
      제안(렌더러의 시저 패스)과 다른 까닭: 세 백엔드에 새 셰이더·파이프라인이 드는데, 스프라이트 경로가 이미 빛 안 받는 사각형을 그린다(에디터의 포커스 막과 같은 길).
  (2) 여러 줄 선택: `TextLayout::GetRangeRects(begin, end)`(바이트 구간이 걸친 줄마다 사각형) → `TextBlock::GetRangeRects` → `Text2D.highlightBegin`·`highlightEnd`(코드포인트 번호)·`highlightColor`.
      Text2DSystem 이 글리프보다 먼저 흰 스프라이트를 내 글자 뒤에 깐다(같은 소스는 낸 차례). 리치 텍스트·`textKey` 텍스트는 칠하지 않는다. 글자 칸은 `selection` 스프라이트가 비어 있으면
      `display` 의 강조 범위로 선택을 보인다.
  (3) 실제 IME: 시험 프로세스 안에서 한국어 자판을 올리고(`LoadKeyboardLayoutW("00000412")`) IMM(`ImmSetCompositionStringW`·`ImmNotifyIME`)으로 조합·확정·취소하면 IME 가 진짜
      `WM_IME_*` 를 보낸다. 플랫폼 시험(보통·인라인)과 사용자 시나리오 E(실제 에디터 창 → 글자 칸)가 이것을 쓴다. 한국어 IME 가 없는 기계는 건너뛴다. 후보 창의 모양·자리는 사람이 본다.
  (4) 렌더 텍스처: 새 에셋 종류 `RenderTexture`(`.jrt`, 본문은 `Width`·`Height`(1..4096)·`Filter`(Nearest·Linear) YAML, `RenderTextureFile`). 렌더러 `RegisterRenderTarget`(백버퍼 포맷,
      그리기·샘플링)·`GetRenderTargetTexture`, `SpriteLibrary::ResolveRenderTexture`(처음 만날 때 만들고 재로드면 다시 만든다). `Camera2D.renderTextureId` 면 그 카메라는 화면 대신 그 텍스처에 그린다 -
      주 카메라·포인터 카메라가 아니고, 브리지가 화면 카메라보다 먼저 그리며, 그 뷰는 제 텍스처를 쓰는 스프라이트를 빼고 그린다(그리는 텍스처를 같은 패스에서 읽을 수 없다).
      `SpriteRenderer2D.renderTextureId` 면 스프라이트 대신 그 텍스처 전체를 보인다(크기는 픽셀 / 100 유닛, 화면 레이어는 픽셀). 에디터는 `새 렌더 텍스처` 메뉴와 인스펙터의 `width`·`height`·`filter` 를 준다.
  (5) 화면 UI 모듈: 화면 UI 시스템(`Transform2DSystem`·`Mask2DSystem`·`Layout2DSystem`·`Tween2DSystem`·`Button2DSystem`·`SpriteRender2DSystem`·`Text2DSystem`)과 그 렌더 조각(`RenderWorld2D`·
      `SpriteLibrary`·`SpritePieces`·`ClipRect2D`·`GroupState2D`, 브리지에서 떼어 낸 `SpriteSubmit2D`(`BuildSprite`·`PushSprites`·`BuildScreenCamera`·`SubmitScreenViews`), `Parallax2D`)을 새 Tier E 모듈
      `JBroScreenUi` 로 옮긴다. 네임스페이스는 그대로(`JBro::System`·`JBro::Internal`)이고 공개 헤더만 `<JBro/ScreenUi/...>` 가 된다. 이 모듈은 2D·3D 프레임워크 시스템 모듈을 모른다 -
      차원의 것은 `UiHost.h` 의 인터페이스로 받는다: 스크립트 훅(`IUiHookDispatcher`, 2D 는 `GameScript2D` 로 부르는 `UiHookDispatcher2D`), 월드 레이어의 픽셀 ↔ 레이어 좌표(`IWorldLayerMapper`,
      2D 는 카메라 고르기와 패럴랙스를 아는 `WorldLayerMapper2D`), 입력 레이어 체인(`IUiInputChain`, 2D 는 `ScriptSystem`). 넘겨받지 못한 자리는 비어 있는 채로 돈다(훅 없음·화면 레이어만·
      체인 없이 부르는 쪽이 입력을 직접 넘김).
      3D 는 같은 모듈의 시스템을 제 캔버스의 화면 레이어에 돌린다: 3D 캔버스의 `Space = Screen` 레이어에만 2D 컴포넌트(`Transform2D`·`SpriteRenderer2D`·`Text2D`·위젯)를 허용하고, 3D 브리지는 제 뷰를
      다 그린 뒤 같은 `SubmitScreenViews` 로 화면 뷰를 붙인다. 이 때문에 Tier E 인 `JBroFramework3DSystem` 이 Tier S 인 `JBroFramework2D` 의 컴포넌트 타입을 본다 - Tier S 의 `JBroFramework2D` 와
      `JBroFramework3D` 는 여전히 서로 모르고, 3D 스크립트 SDK 에 2D 헤더는 들지 않는다(3D 스크립트에서 UI 핸들·훅을 쓰는 것은 열림). 2D·3D 시스템이 서로를 모른다는 §4 의 문장은 Tier S 두 모듈과
      두 프레임워크 시스템 모듈 사이의 것으로 좁힌다.
      붙이는 길: 화면 UI 컴포넌트(트랜스폼·스프라이트·텍스트·위젯 스물다섯)의 등록은 `RegisterScreenUiComponentTypes` 하나로 모아 2D·3D 가 같이 부른다(표는 이름 순이라 목록은 그대로다).
      3D 의 위젯 입력은 프레임워크가 고정 스텝 전에 버튼 시스템 하나에 직접 넘긴다(입력 체인이 없다). 3D 의 메시·월드 텍스트는 화면 레이어를 그리지 않는다.
      에디터: 3D 캔버스의 화면 레이어에서 만든 오브젝트는 `Transform2D` 를 갖고, 붙이기 목록은 화면 레이어면 화면 UI 컴포넌트만·월드 레이어면 그 밖의 것만 담는다.

- **D-361. 3·4 부가 열림으로 남긴 것 가운데 엔진 안에서 되는 것을 세운다 - 끌기 올리기는 올린 오브젝트만 내리고, 가변 목록은 늘어난 항목만 재며, 글자 칸은 조합 밑줄·더블 클릭 단어 선택·Ctrl+Z 한 단계를 얻고, 그룹은 `blocksRaycasts` 로 포인터만 막을 수 있고, 후처리 프로필은 카메라마다 풀며, 컴포넌트 추가 목록의 UI 갈래를 `UI`·`UI 배치` 로 나눈다. 3D 의 화면 레이어·렌더 텍스처·둘째 뷰의 지우기·실제 IME 실측은 남긴다.**
  (2026-10-30, [ui-plan.md](./ui-plan.md) §7.7. 사용자 지시 "남은거 해")
  Updates: D-360 (3)(올린 자손 모두 → `m_lifted` 에 적힌 것만 내린다), D-360 (6)(`count` 가 바뀌면 전부 → 늘어난 항목만), D-355(조합은 커서 자리뿐 → `composition` 스프라이트가 밑줄,
  포인터 누름은 커서만 → 0.3 초 안의 두 번째 누름이 단어 선택, Ctrl 단축키 넷 → Z 되돌리기까지), D-358(그룹은 `interactable` 하나 → `blocksRaycasts` 도), D-359 (2)(후처리 프로필은 주 카메라 하나 → 카메라마다),
  D-355 의 `UI` 갈래 하나(→ `UI`·`UiLayout`).
  (1) 끌기: `LiftSubtree` 가 올린 오브젝트의 핸들을 `m_lifted` 에 적고 `LowerLifted` 가 그것만(아직 있는 것) 내린다. 끌리는 동안 붙인 그림은 그대로이고, 뗀 자식도 올린 만큼 내린다.
  (2) 목록: `measuredCount == 끝 배열 길이` 인 채 `count` 만 늘면 끝에서 이어 재고, 줄면 잘라 낸다. `remeasure` 와 처음은 모두 잰다.
  (3) 글자 칸: `composition`(스프라이트, `display` 의 자식)은 조합 글자 구간의 아래 선(높이의 1/10)이다. 같은 칸을 `DoubleClickTime`(0.3 초) 안에 4 픽셀 안에서 두 번 누르면 커서 자리의 단어(공백이 아닌 글자의 이어짐)를 고른다.
      `undoText`·`undoCaret`(Hidden) 은 마지막 고치기 전의 글자이고 Ctrl+Z 가 지금 것과 바꾼다(다시 누르면 다시 하기). 깊이는 한 단계다.
  (4) 그룹: `blocksRaycasts` 가 거짓이면 그 아래의 위젯은 포인터가 지나간다(눌리지도 호버되지도 않고 게임이 본다) - 키보드·게임패드 포커스는 그대로다. `interactable` 은 전처럼 둘 다 막는다.
  (5) 후처리: `Framework2D::ResolvePostProcess` 가 그릴 카메라마다 제 프로필과 제 자리의 볼륨으로 섞어 `RenderWorld2D::SetCameraPostProcess(index)` 에 들고, 브리지가 뷰마다 그것을 건다. 주 카메라의 것은 전처럼 `GetPostProcess` 에도 있다.
      섞는 자리는 카메라 수만큼(`MaxCameraMixers` 8) 미리 잡는다.
  (6) 갈래: `ComponentCategory::UiLayout`("UiLayout", 한국어 `UI 배치`)에 `Layout2D`·`ContentSizeFitter2D`·`AspectRatioFitter2D`·`SafeArea2D`·`ListView2D` 가 간다. 나머지 열일곱은 `UI` 다.
  (7) 남긴 것: 3D 의 화면 레이어(`Framework3D` 에 스프라이트 경로가 없다), 렌더 텍스처 이미지(RHI 의 텍스처 수명), 둘째 뷰의 지우기(RHI 에 사각형 지우기가 없고 지우기 사각형을 스프라이트로 그리면 조명을 받는다),
      실제 IME 실측(사람이 OS IME 로 쳐 봐야 한다), 여러 줄 선택의 줄마다 조각, 버튼 소리의 실제 재생.

- **D-360. 3 부가 열림으로 남긴 일곱 - 드롭다운의 키보드·게임패드 항목 이동, 스크롤바 트랙의 페이지 넘김, 끌리는 동안 그림 올리기, 툴팁 따라가기, 가상 키보드의 게임패드, 가변 크기 목록 항목, 트윈 사슬 - 을 각각 위젯 필드 하나둘과 `Button2DSystem`·`Layout2DSystem`·`Tween2DSystem` 의 셈으로 세운다. 새 컴포넌트·서비스는 없다.**
  (2026-10-30, [ui-plan.md](./ui-plan.md) §7.6. 사용자 지시 "드롭다운 키보드 항목 이동, 스크롤바 트랙 페이지 넘김, 끌기 중 그리기 순서 올리기, 가변 크기 리스트 항목, 트윈 사슬, 툴팁 따라가기, 가상 키보드의 게임패드. ㄱㄱ")
  Updates: D-355(드롭다운은 포인터만 → 포커스가 있으면 Enter·`South` 가 펴고 ↑·↓·십자키가 `highlighted` 를 옮기며 고른다; 스크롤바의 손잡이 밖 누름은 뜀 → 한 페이지씩),
  D-357(끌리는 동안 `renderOrder` 는 손대지 않음 → `liftOrder` 만큼 올렸다 내림; 툴팁 대상은 제자리 → `follow` 면 포인터 + `followOffset`; 목록 항목은 고정 크기 → `variableSize` 면
  `OnListMeasure` 가 재는 크기; 트윈은 하나씩 → `next` 가 끝에서 이어진다), D-358(가상 키보드는 포인터만 → 게임패드 `South` 가 포커스 키를 누르고 `East` 가 지우며 대상 칸이 비면 마지막 포커스 칸).
  (1) 드롭다운: `highlighted` 는 펴진 동안만 0 이상이다(펴면 고른 항목, 없으면 첫 항목). 끝에서 멈추고 쥐면 되풀이한다(`NavigateRepeatInterval`). 돋운 항목 토글은 `hovered` 가 참이라 호버처럼 보인다.
      펴진 동안 키보드를 소비하고, 좌우 십자키는 아무것도 아니다(포커스가 목록을 떠나지 않는다).
  (2) 스크롤바: 손잡이 밖(손잡이 반 길이 = max(뷰포트/내용, 1/10)/2, 트랙 비율)을 누르면 포인터 쪽으로 뷰포트/(내용 - 뷰포트)만큼 가고, 쥐면 `RepeatDelay` 뒤 `NavigateRepeatInterval` 마다 -
      손잡이가 포인터에 닿거나 지나치거나 끝이면 멈춘다. 손잡이 위를 누르면 전처럼 끌기다. 스크롤 뷰의 막대가 아닌 슬라이더는 전처럼 뛴다.
  (3) 끌기: 시작에 이 오브젝트와 자손의 스프라이트·글자 `renderOrder` 에 `liftOrder` 를 더하고 `lifted` 에 적어, 놓을 때 `lifted` 만큼 뺀다. 끌리는 동안 붙인 그림은 올리지 않고 뗀 그림은 되돌리지 않는다.
  (4) 툴팁: `follow` 면 보이는 프레임마다 대상의 자리를 포인터(대상 부모의 좌표) + `followOffset` 으로 쓴다. 오프셋이 수가 아니면 그 프레임은 쓰지 않는다.
  (5) 가상 키보드: 게임패드 `South` 로 누른 키 버튼도 글자를 넣는다 - 대상 칸이 비면 포커스 칸, 그것도 없으면(포커스가 키에 있다) 마지막으로 포커스였던 칸이다. 포인터로 누른 키는 전처럼 포커스 칸까지다.
      포커스가 키보드 안에 있으면 `East` 가 지우기다.
  (6) 목록: `variableSize` 면 크기를 처음과 `count` 가 바뀔 때, 그리고 스크립트가 `Remeasure` 를 부른 뒤에 한 번 잰다 - 항목마다 `boundIndex` 를 두고 `OnListMeasure` 를 부르며 스크립트가 `measuredSize`
      (진행 축의 길이, 기본은 `itemSize`)를 쓴다. 누적 자리는 `Layout2DSystem` 이 목록마다 들고(리플렉션 밖, 잴 때만 할당) 걸치는 범위는 이분 탐색이다. 항목 `i` 의 풀 칸은 전처럼 `i % 풀 크기` 다.
  (7) 트윈: `Once` 가 끝에 닿은 프레임에 `next` 오브젝트의 `Tween2D` 를 처음부터 돌린다. 자기 자신이면 무시한다(되풀이는 `loop`). 사슬의 고리는 허용한다(A → B → A).

- **D-359. 카메라마다 뷰포트(`viewportOrigin`·`viewportSize`, 왼쪽 위 원점의 0..1)와 `depth` 가 있고, 켜진 카메라 모두가 `depth` 차례로 제 뷰포트에 뷰 하나씩 그린다. 화면 레이어·앵커는 대상 전체이고(주 카메라의 뷰포트가 전체일 때만 그 레터박스), 포인터는 그 픽셀이 든 뷰포트의 카메라로 역투영한다. 화면 레이어는 광원 맵 뒤에 그려진다(픽셀로 봤다).**
  (2026-10-30, [ui-plan.md](./ui-plan.md) §7.3·§7.5. 사용자 지시 "C까지 ㄱㄱ" - §4 의 분할 화면·조명 차례)
  Updates: D-237 (1)(2)(화면 뷰는 카메라 뷰 모두의 뒤, 앵커의 사각형은 전체 뷰포트의 주 카메라일 때만 레터박스), D-239(`ApplyCameraArea` 는 전체 뷰포트일 때만 - 뷰포트 안의
  레터박스는 `ApplyCameraViewport`), D-187(그리는 카메라는 주 카메라 하나 → 모두), D-286(패럴랙스는 뷰마다 그 카메라로).
  (1) 뷰포트 원점은 왼쪽 위다. 비율이 0 이거나 수가 아니면 그 카메라는 그리지 않는다(`HasDrawableViewport`). 넘치는 뷰포트는 대상에서 잘린다.
  (2) 렌더러는 대상을 첫 뷰에서 지운다 - 둘째 카메라의 지우기 색은 쓰이지 않는다. 후처리 프로필은 주 카메라 하나다. 디버그 선은 첫 뷰에만.
  (3) 포인터: `SelectCameraAt`(겹치면 `depth` 큰 것, 드는 뷰포트가 없으면 주 카메라). 월드 → 픽셀은 주 카메라다. 렌더 월드의 카메라 목록이 비면(카메라를 직접 건 시험) 주 카메라 하나다.
  (4) 3D 의 화면 레이어는 열림 - `Framework3D` 에 스프라이트 경로가 없다. 카메라마다 후처리 프로필도 열림.

- **D-358. 안전 영역은 루트의 `SafeArea2D` 가 앵커를 안쪽 사각형에서 재는 것이고, 그룹(`CanvasGroup2D`)은 추출의 알파 곱과 위젯 판정의 제외를 한 함수로 하며, 가상 키보드의 버튼은 포커스를 가져가지 않고, 탐색 연결(`Navigation2D`)은 방향 탐색보다 먼저다. 버튼은 들어올 때·클릭에 소리를 한 번 울린다.**
  (2026-10-30, [ui-plan.md](./ui-plan.md) §7.2·§7.3·§7.5. 사용자 지시 "C까지 ㄱㄱ" - B 3 순위, §4 의 안전 영역)
  Updates: D-249(안전 영역 값을 쓰는 쪽이 섰다 - 루트의 `SafeArea2D`), D-237 (3)(앵커는 루트의 `SafeArea2D` 가 있으면 안전 영역이다), D-352 (1)(탐색은 `Navigation2D` 가 먼저),
  D-351 (1)(추출의 알파에 그룹이 곱해진다).
  (1) 띠는 대상 픽셀이고 보이는 영역의 비율로 기준 픽셀로 옮긴다(`ComputeSafeAnchorPoint`). 가로·세로를 따로 끈다.
  (2) 그룹은 조상을 모두 본다(`GroupState2D`) - 추출과 판정이 같은 함수다(마스크의 `ComputeClipRect2D` 와 같은 까닭).
  (3) 가상 키보드의 버튼은 포커스를 가져가지 않는다 - 대상 칸은 `target`, 없으면 포커스 칸. 글자는 버튼 오브젝트의 `Text2D` 다. 게임패드로는 누를 수 없다(열림).
  (4) 렌더 텍스처 이미지는 넣지 않았다 - 렌더러의 일(카메라의 대상 텍스처)이다. 열림.
  (5) 소리는 `GetAudioServices().Audio.PlayOneShot` 이고 오디오가 없는 호스트에서는 아무 일도 없다.

- **D-357. 툴팁·모달·탭·끌어 놓기·트윈·가상화 목록은 모두 같은 틀의 컴포넌트다 - 툴팁은 포인터를 잡지 않고, 모달은 제 안의 위젯만 후보로 두며, 끌기는 레이어 단위로 따라오고 놓을 자리에 한 프레임 떨어지며, 트윈은 제 시스템(55)이 돌리고, 목록은 사용자가 둔 풀을 범위 셈으로 묶는다.**
  (2026-10-30, [ui-plan.md](./ui-plan.md) §7.2·§7.5. 사용자 지시 "C까지 ㄱㄱ" - B 2 순위)
  Updates: D-352 (1)(`"UI"` 체인의 위젯에 툴팁·모달·끌기·자리), D-237 (6)(모달은 장치를 모두 지운다), D-259(`EaseKind` 에 리플렉션).
  (1) 훅 넷 `OnDragBegin`·`OnDragEnd`·`OnDrop`·`OnListItem` 은 인자가 없다 - 상태 칸(`droppedOn`·`dropped`·`boundItem`·`boundIndex`)으로 읽는다(1 부의 다섯과 같은 꼴).
  (2) 가상화 목록의 풀은 사용자가 만든다 - 런타임 복제는 없다(프리팹은 에셋에서만). 항목 `i` 는 풀의 `i % 풀` 번째이고, 전에 묶였던 번호는 지난 범위 셋으로 되센다(배열 필드 없음 -
  `Array<Int32>` 는 리플렉션 타입이 없다).
  (3) 트윈은 한 오브젝트에 여럿이고 서비스는 두지 않는다(핸들의 `Play`·`Stop`·`Restart`). `Tween2DSystem` 은 55 - 위젯 뒤, 레이아웃 앞. 기본 시스템이 열둘이다.
  (4) 모달은 그리기를 손대지 않는다. 끌기는 부모의 회전·크기를 보지 않는다. 놓을 자리가 겹치면 먼저 찾은 것이다.
  (5) 열림: 끌기 중 그림 올리기, 목록 항목의 가변 크기, 트윈 사슬, 툴팁 자리 따라가기.

- **D-356. 토글·슬라이더·글자 칸·드롭다운의 전이는 버튼의 셈 하나다. 토글 그룹은 조상의 토글 가운데 하나만 켜고, 드롭다운의 항목은 목록(자식) 아래의 토글이며, 스크롤바는 스크롤 뷰가 가리키는 슬라이더다. 레이아웃은 자식의 보이는 크기로 칸을 잴 수 있고, 내용 크기 맞추기는 같은 오브젝트의 블록·글자로 스프라이트·마스크·위젯 사각형을 쓴다.**
  (2026-10-30, [ui-plan.md](./ui-plan.md) §7.2·§7.5. 사용자 지시 "C까지 ㄱㄱ" - B 1 순위)
  Updates: D-351 (1)(토글·슬라이더도 전이, 스크롤 뷰에 막대), D-352 (1)(레이아웃이 자식 크기를 보지 않는다 → `fitChildren` 이면 본다), D-237(`"UI"` 체인의 위젯에 드롭다운·토글 그룹).
  (1) 공통 선택 뼈대는 두지 않는다 - 위젯마다 전이 필드이고 셈은 `ApplyTransition<TWidget>` 하나다. 기본은 `ColorTint`.
  (2) `ToggleGroup2D` 는 오브젝트에 하나이고 이 오브젝트와 자손의 토글을 계층 차례로 센다(`value`). `allowOff` 는 사용자의 누름만 막는다. 둘 이상 켜지면 새로 켜진 쪽이 남는다.
  (3) `Dropdown2D` 의 목록은 자식이어야 켜고 끈다. 항목 토글의 `isOn`·캡션 글자는 시스템이 든다. 밖 누름·Esc·`South` 가 접는다. 같은 항목을 다시 골라도 알리지 않는다.
  (4) 스크롤바는 컴포넌트가 아니다 - `ScrollView2D.horizontalBar`·`verticalBar` 가 가리키는 슬라이더이고, 막대가 끌린 프레임은 내용이, 아니면 막대가 따라온다. 값 0 은 위·왼쪽.
  (5) `Layout2D.fitChildren` 과 `ContentSizeFitter2D` 는 `Layout2DSystem`(60) 한 자리에서 돈다. 글자 크기는 지난 프레임의 레이아웃이다. 에셋 크기의 스프라이트는 스프라이트 라이브러리로 잰다.
  (6) 열림: 드롭다운의 키보드 항목 이동, 스크롤바 트랙 누름의 한 페이지 이동.

- **D-355. 글자 칸은 누른 자리에 커서를 두고 끌어·Shift 로 고르며 Ctrl+A/C/X/V 를 호스트의 OS 클립보드로 한다. IME 조합은 플랫폼의 조합 이벤트로 받아 보이는 텍스트에만 끼우고, 게임의 글자 칸이 포커스를 가진 프레임에는 플랫폼의 조합 창을 띄우지 않는다. 스크립트가 월드 레이어에 붙이는 위젯도 픽셀 기본값을 나눈다.**
  (2026-10-30, [ui-plan.md](./ui-plan.md) §7(3 부)·§7.1·§7.5. 사용자 지시 "C까지 ㄱㄱ. 단위작업별 커밋. 큰 기능 단위별 적대적 테스트를 포함한 검증. 사용성 평가 및 수정까지" - A·B·C 가운데 A)
  Updates: D-354 (2)(5)(열림 다섯 - 포인터 커서·선택·커서 API·IME·스크립트 기본값 - 이 모두 섰다), D-352 (1)(커서는 늘 끝 → 누른 자리와 선택), D-214·§7.1(입력 상태에 조합 글자 `composition` 이
  는다 - 프레임을 넘어 남는다), D-62(플랫폼 이벤트에 `CompositionBegin`·`Composition`·`CompositionEnd`).
  (1) 포인터 → 커서는 `TextLayout::GetCaretOffsetAt`(y 로 줄, x 가 글자의 가운데를 넘으면 뒤) → `TextBlock::HitCaret` → `Text2DSystem::GetLocalCaretAt` 하나다. 레이아웃이 없으면 끝이다.
  스크롤 뷰 안의 글자 칸은 끌기가 스크롤이라 끌어 고르지 않는다.
  (2) 선택은 `selectionAnchor`(-1 없음)와 `caretIndex` 사이이고 `selection` 스프라이트(`display` 의 자식)를 두 커서 자리 사이로 늘린다(여러 줄은 둘러싼 사각형). 조합 중에는 선택이 없고,
  포커스를 잃으면 선택·조합이 없다. Alt 가 같이 눌린 Ctrl(AltGr)은 단축키가 아니다. 붙여넣기는 제어 글자·깨진 바이트를 버리고 상한에서 멈춘다.
  (3) 프레임워크는 플랫폼을 모른다 - `FrameworkContext.textInput`(`ITextInputHost`)으로 커서 자리(게임 픽셀)와 클립보드를 호스트에 넘기고, 호스트(`EngineInstance`)는 글자 칸이 포커스를 가진
  프레임에만 `SetCompositionInline(true)` 다. 플랫폼은 인라인이면 `WM_IME_COMPOSITION` 을 `DefWindowProc` 에 넘기지 않고 결과 글자를 제가 `Text` 로 낸다(아니면 `WM_CHAR` 가 온다).
  에디터 ImGui 의 글자 칸은 전처럼 플랫폼의 조합 창이고, ImGui 의 사설 클립보드와 OS 클립보드는 별개다.
  (4) 픽셀 기본값 나누기는 `JBroCanvas` 의 `ScalePixelFields` 하나이고 에디터의 컴포넌트 추가와 `CanvasObjectSystem::AddComponent`(스크립트)가 같이 쓴다. 비율은 프레임워크가
  `SetWorldPixelsPerUnit` 으로 준다(캔버스는 에셋 타입의 상수를 모른다).
  (5) 핸들에 `GetCaretIndex`·`SetCaretIndex`·`GetSelectionAnchor`·`SetSelection`·`IsComposing`, `KeyboardState` 에 `GetCompositionLength`·`GetComposition`. 에디터에 `GetSimulationViewMapping`(시험이
  게임 픽셀을 창 픽셀로 거꾸로 센다).
  (6) 열림: 실제 IME 로 조합하는 모습은 Windows 메시지 길을 코드로만 확인했다 - 시험은 이벤트를 플랫폼의 자리에 바로 넣는다(시나리오 E). 더블 클릭 단어 선택·Ctrl+Z 는 없다.

- **D-354. 쥔 키·십자키·스틱은 UI 시스템이 쥔 시간으로 되풀이한다(지연 0.4 초, 글자 키 0.05 초·탐색 0.1 초). 글자 칸의 커서(`caretIndex`)는 옮기고 그 자리에 끼우고 지운다. `Pixels()` 필드의 기본값은 에디터가 월드 레이어에 맨 컴포넌트를 붙일 때 PPU 로 나눈다. 새 에디터는 앞선 로그의 스크립트 오류를 알리지 않는다.**
  (2026-10-30, [ui-plan.md](./ui-plan.md) §6.6. 사용자 지시 "남은거 작업 ㄱ" - D-353 이 남긴 것을 모두 처리)
  Updates: D-353 (3)(열림 넷), D-352 (1)(2)(커서는 글자 끝 → `caretIndex` 가 옮긴다, Backspace·Delete·←·→ 반복), D-214·§7.1(입력 상태의 눌림 수는 그대로 OS 반복을 세지 않는다 -
  반복은 `Button2DSystem` 이 지난 갱신 훅의 델타로 센다), D-184(PPU 100 을 위젯 기본값에도 쓴다), D-317(재생 오류 알림은 에디터가 생긴 뒤의 로그만).
  (1) 반복의 상수는 시스템의 것(`RepeatDelay`·`KeyRepeatInterval`·`NavigateRepeatInterval`)이고 컴포넌트 필드가 아니다. 편집 중에는 델타가 0 이라 반복하지 않는다.
  (2) `caretIndex` 는 `State` 의 읽기 전용 필드이고 스크립트 핸들에는 아직 없다. 커서 자리는 `TextLayout::GetCaretPosition` → `TextBlock::GetCaret` → `Text2DSystem::GetLocalCaret`.
  한 프레임의 글자와 화살표는 글자가 먼저다.
  (3) `Pixels()` 는 리플렉션 어트리뷰트(`PropertyEditInfo.pixels`, 크기 48 그대로)다. 나누는 곳은 에디터 `AddComponentCommand` 의 맨 붙이기뿐이다 - 값을 들고 붙이는 길과 스크립트는 그대로.
  대안(컴포넌트의 레이어별 기본값·월드 레이어 UI 금지)은 컴포넌트가 레이어를 모르고 §2.1 이 월드 레이어를 허용해 접었다.
  (4) 빈 핸들의 `없음` 은 글자를 두고 툴팁으로 뜻을 적었다(글자를 바꾸면 모든 핸들 칸이 흔들린다).
  (5) 열림: IME 조합 표시(플랫폼에 조합 이벤트가 없다), 포인터로 커서 놓기, 선택·복사, 커서의 스크립트 API, 스크립트가 월드 레이어에 만드는 위젯의 기본값.

- **D-353. 위젯 시스템 핸들러는 스크립트가 없는 캔버스에서도 입력 체인에 선다. 슬라이더 손잡이·스크롤 내용·글자 칸 커서는 자식일 때만 놓고, 유한하지 않은 값과 NaN 사각형은 밖·0·건너뜀으로 접는다. 같은 프레임에 옮겨진 포커스가 훅을 받고, 키보드 훅은 풀 순회 밖에서 부른다.**
  (2026-10-30, [ui-plan.md](./ui-plan.md) §6.5. 사용자 지시 "코드리뷰 · 적대적 테스트를 포함한 사용자 시나리오 테스트 · 사용성 평가 - 진행하고 수정해서 반영")
  Updates: D-351 (1)(손잡이·내용에 더해 커서도 자식 조건, 클립 구간 거절은 뷰마다 한 번), D-352 (1)(2)(`focused` 거짓 쓰기와 둘 이상 참, 포커스 다시 풀기, 서러게이트 버림, `South` 쥔 동안 소비), D-214(시스템 핸들러는 스크립트 목록과 무관하게 체인에 있다).
  (1) 리뷰의 must·should 를 원본에서 확인한 것만 고쳤다(§6.5 목록). 기각: `std::min`/`std::max` 를 전부 `Min`/`Max` 로(규칙 원문에 없고 42 파일이 쓴다 - `Layout2DSystem` 의 원시 템플릿 인자 하나만 고쳤다),
  `droppedClipCount` 통계(브리지가 한 번만 묻게 하면 수가 뜻을 잃지 않는다).
  (2) 새 묶음 `UiScenario`(잘못 이음·엉뚱한 값·도중 삭제·한 프레임의 두 손짓)와 사용자 시나리오 D(`UserScenario`)가 섰다. 가장 큰 것은 스크립트 없는 캔버스에서 위젯이 입력을 못 받던 것이다.
  (3) 열림: 키·십자키·스틱의 자동 반복(리뷰 지적, 사용자 확인 전), 월드 레이어의 위젯 기본 크기, 빈 핸들의 `없음` 글자, 알림이 `EditorApplication` 인스턴스를 넘어 남는 것(UI 밖).
  → 넷 모두 D-354 가 처리했다.

- **D-352. 글자 칸(`InputField2D`)·게임패드 포커스·레이아웃(`Layout2D`)도 같은 `"UI"` 핸들러와 프레임워크 시스템이다. 포커스는 위젯 하나이고 게임패드가 방향으로 옮기며, 글자 칸은 포커스가 있을 때 키보드를 소비하고, 레이아웃은 자식을 고정 칸에 놓는다.**
  (2026-10-30, [ui-plan.md](./ui-plan.md) §6.2 4~6 단계. 사용자 지시 "나머지 단계 진행" - D-351 의 1~3 단계 뒤에 남겨 두었던 셋)
  Updates: D-351 (1)(위젯 목록에 글자 칸·레이아웃, `Button2DSystem` 이 포커스를 든다), D-237 (6)(`"UI"` 체인이 키보드·게임패드도 소비한다 - UI 가 쓴 프레임에만), D-214(UI 는 시스템 핸들러 하나).
  (1) 글자 칸: `text` 는 `TextStore` 번호(`Text2D` 와 같다), `display` 로 보이고 `caret` 이 끝에서 깜빡인다, Backspace·Enter(`OnSubmit`)·Esc, `maxLength`, 커서는 늘 끝(가운데 편집·선택·IME 조합 표시 없음).
  (2) 포커스: 포인터로 누른 위젯, 십자키·스틱은 `간 거리 + 옆 거리 x 2` 가 가장 작은 위젯, 없으면 왼쪽 위, `South` 가 누름, 슬라이더는 좌우가 값, 게임패드로 받은 포커스만 호버처럼 보인다.
  (3) 레이아웃: `Horizontal`·`Vertical`·`Grid`(`columns`), `cellSize`·`spacing`·`padding`·`pivot`, 자식의 크기는 보지 않고 `Layout2DSystem`(60)이 자리를 소유한다, `contentWidth`·`contentHeight`.
  기각: 자식 선호 크기의 레이아웃 그룹(크기 계약이 위젯마다 필요), 포커스 링 스프라이트(버튼 전이로 충분하다 - 토글·슬라이더는 `focused` 칸을 스크립트가 본다). 잰 것과 정한 것은 ui-plan §6.4.

- **D-351. 위젯은 1 부의 뼈대 위에 얹는다 - `Button2D` 의 전이 대상과 스프라이트 바꾸기, 스프라이트의 9-슬라이스·타일·채우기, `Slider2D`·`Toggle2D`, `Mask2D` 와 `ScrollView2D`. 포인터는 `"UI"` 체인의 시스템 핸들러 하나가 모든 위젯을 보고, 진행 막대는 별도 컴포넌트가 아니라 `Filled` 스프라이트다.**
  (2026-10-29, [ui-plan.md](./ui-plan.md) §6. 사용자 확인: "1~3단계로" - 버튼 보강과 저작 보조·그림 위젯·클리핑과 스크롤. 텍스트 입력·게임패드 포커스·레이아웃 컨테이너는 그대로 `[열림]`)
  Updates: D-237 (6)(`tintSprite` → `transition`·`targetGraphic`, 버튼 시스템이 위젯 전부를 본다), D-117(스프라이트 임포트 옵션에 테두리), D-304(고른 컴포넌트의 오버레이에 버튼 사각형).
  (1) **설계**는 ui-plan §6.2 다. 기각: 별도 `ProgressBar` 컴포넌트(값이 두 자리에 산다), 위젯마다 입력 핸들러(가장 위 하나를 고르는 자리가 여럿이 된다),
  셰이더에서 9-슬라이스(인스턴스·제출 패킷 크기 단언과 세 백엔드 셰이더·머티리얼 파이프라인까지 번진다), 스텐실 마스크(시저로 축 정렬 사각형이면 된다).
  (2) **1 단계가 섰다**(2026-10-29): `transition`·`targetGraphic`·상태 스프라이트 셋, 캔버스 뷰의 버튼 사각형 손잡이(`ButtonRectModel`), 인스펙터의 `스프라이트에 맞추기`,
  캔버스 파일 왕복. (3) **2 단계가 섰다**(2026-10-29): 테두리 옵션, `drawMode`(`Sliced`·`Tiled`·`Filled`, 조각 셈 `BuildSpritePieces` 와 브리지의 조각 제출),
  `Slider2D`·`Toggle2D`·`OnValueChanged`, 위젯 셋을 보는 `Button2DSystem`. (4) **3 단계가 섰다**(2026-10-29): `Mask2D`·`Mask2DSystem`·`ComputeClipRect2D`,
  렌더러의 클립 구간(`SetSpriteClip`, run 마다 시저), `ScrollView2D` 의 끌기·관성·휠. **세 단계가 모두 섰다.** 잰 것과 정한 것은 ui-plan §6.4.
  남은 `[열림]`(텍스트 입력·게임패드 포커스·레이아웃 컨테이너)은 ui-plan §4 그대로다.

- **D-350. 셰이더 오류의 파일 이름 앞에 fxc 가 붙이는 작업 폴더는 폴더 글자와 맞대지 않고, 절대 경로로 시작하는 줄의 `(줄,칸)` 앞을 에셋 경로로 바꿔 뗀다.**
  (2026-10-29, [postprocess-plan.md](./postprocess-plan.md) §3.15. 사용자 지시 "이어서 봐" - D-349 의 전체 시험이 셰이더 인스펙터 시험에서 멈춘 원인)
  Updates: D-347 (2)(fxc 오류의 작업 폴더 떼기), D-348 (5)(셰이더 인스펙터의 `편집기에서 열기`), D-349 (6)(VS·SDK 를 의심한 것).
  (1) **원인.** fxc 는 상대 소스 이름 앞에 작업 폴더를 붙이고, 컴파일러는 `GetCurrentDirectoryA` 의 글자를 찾아 지웠다. fxc 는 그 폴더를 ANSI 로 적어 한글 폴더(`C:\Users\박주형`)가 `??????` 로 깨져 나와 맞지 않았다 - 깨진 긴 경로가 그대로 남았다.
  셰이더 인스펙터는 자리 셋(`PostProcess`·`Sprite`·`Mesh`)의 오류를 모두 적은 뒤에 `편집기에서 열기` 를 그리므로, 긴 오류가 그 단추를 화면 밖으로 밀어 `EditorApplication` 의 "the shader inspector offers to open the file" 이 실패했다.
  D-348 의 전체 통과는 한글이 없는 경로에서 돌았다. 이 PC 의 main 폴더(한글 사용자 폴더 아래)에서는 그때부터 실패했을 것이다(재지 않았다).
  (2) **고침.** `StripWorkingFolder`: 줄이 `X:\` 로 시작하고 `: error`·`: warning` 이 있으면 그 앞의 마지막 `(` 부터를 남기고 앞을 소스 이름(에셋 경로)으로 바꾼다. 폴더가 어떻게 깨져 나오든 맞는다. 머리글(`JBro/MaterialEntry.hlsli`) 줄처럼 상대 이름으로 시작하는 줄은 그대로다.
  (3) 시험: `Material` 의 `TestTheCompilerReflectsTheShader` 가 한글 폴더(`JBro셰이더경로`)로 작업 폴더를 옮겨 깨진 셰이더를 굽고, 오류가 `Shaders/Broken.hlsl(3` 으로 시작하며 `:\` 와 `?` 가 남지 않는지 본다(시험 기계의 폴더와 무관하다).
  화면(`JBRO_EDITOR_SHOT`): 고치기 전 인스펙터의 오류가 `C:\Users\??????\Documents\...\NewShader.hlsl(3,16)` 이고 단추가 스크롤 아래였다. 고친 뒤 `NewShader.hlsl(3,16)` 이고 단추가 화면 안에 보인다.
  전체 시험(Debug, 이 PC 의 main 폴더 - 한글 경로): 123 묶음이 모두 지났다(`all tests passed.`, `EditorApplication` 465 초). Debug·Debug_Game2D 빌드 경고 0. D-349 의 변경도 함께 돈 판이다.
  **섰다 - 오류가 길면 단추가 여전히 밀릴 수 있다(단추를 오류 위로 올릴지는 정하지 않았다).**

- **D-349. 캔버스 파일을 읽을 때도 스크립트 필드는 핫 리로드와 같이 이름이 맞고 읽히는 것만 잇는다. 코드에서 지운 필드의 값은 버리고, 타입이 바뀌어 못 읽는 값은 기본값으로 두고, 에디터는 로그와 알림으로 알린다. 빌트인 컴포넌트는 그대로 엄격하다.**
  (2026-10-29, [cpp-script-plan.md](./cpp-script-plan.md) §3.5 남은 것·§4 `[열림]`. 사용자 지시 "그것부터 고쳐" - 사용자 흐름에서 막히는 곳을 물은 답의 첫째. 규칙은 D-300 (2) 의 사용자 결정 "맞는 것만 잇고 나머지는 경고" 를 파일 읽기로 넓힌 것이다)
  Updates: D-300 (2)(파일 읽기는 여전히 멈춘다던 것), D-264, cpp-script-plan §3.5·§4.
  (1) **왜.** 사용자는 에디터를 끈 채 스크립트를 고친다. 다음에 켜면 새 DLL 이 먼저 실려 캔버스의 스크립트가 곧바로 붙고, 그때 `JBRO_FIELD` 하나를 지웠거나 이름을 바꿨으면 `ReadCanvasText` 가 "this file has a field the engine no longer knows" 로 멈춰 **그 캔버스를 열 길이 없었다**. 에디터를 켠 채 빌드하면 핫 리로드가 경고만 하고 넘어가 같은 변경인데 여는 길에 따라 결과가 달랐다.
  (2) **한 함수.** 캔버스 모듈의 `ReadScriptFieldsLenient` 를 파일 읽기(`ReadCanvasText`)와 핫 리로드(`ResolveKeptScripts`)가 함께 쓴다. 잇지 못한 자리는 `ScriptResolveNote`(`FieldDropped`·`FieldUnreadable`)로 돌려준다 - `ReadCanvasText` 의 새 인자 `scriptNotes`(없으면 버린다).
  (3) **엄격한 채로 둔 것.** 빌트인 컴포넌트(엔진이 모두 안다 - 지운 필드는 엔진 개발자의 일이고 사람이 알아야 한다), 레이어 에셋(`ReadLayerText`)과 오브젝트 클립보드(`ReadObjectsText`)의 스크립트. 뒤의 둘은 이번에 넓히지 않았다 - 알림을 받을 자리가 없어 조용히 버리게 된다. → 뒤의 둘은 D-364 가 알림과 함께 넓혔다.
  (4) **알림.** 에디터는 캔버스를 열 때 필드마다 로그 한 줄과 경고 알림 하나(`저장된 스크립트 필드 값 N개를 불러오지 못했습니다`)를 낸다. 여는 것만으로 저장 안 됨으로 만들지 않는다 - 저장하면 버린 값이 파일에서도 빠지고, 저장하지 않으면 다음에 열 때 다시 알린다. 게임 실행 파일은 로그에만 남긴다(게임 빌드는 캔버스 파일을 그대로 묶는다).
  (5) 시험: `ScriptHotReload` 의 `TestACanvasOpensAfterItsScriptLostAField` - 한 판으로 저장한 캔버스를 필드를 지우고 타입을 바꾸고 더한 판으로 읽어, 남은 값·기본값·켜짐·오브젝트 참조·알림 둘·다시 저장한 글자에서 빠진 필드·목록 없이 부르는 쪽을 본다. 빌트인이 여전히 멈추는 것은 `CanvasFile` 의 `TestReadingRefusesRatherThanGuessing` 이 본다.
  (6) 검증(2026-10-29, 브랜치 `claude/script-fields-on-open`): Debug·Debug_Game2D 솔루션 빌드 경고 0, `JBRO_TESTS=ScriptHotReload,CanvasFile` 통과. 파일 읽기를 엄격하게 되돌린 변이(`ReadObjects` 에 목록 대신 nullptr)를 새 시험이 "the canvas opens although a field is gone" 에서 잡았다.
  전체 시험: 처음에는 2026-10-28 Windows 업데이트가 깐 VS 18.11.2 가 SDK 22621 의 레지스트리 키와 `System32\ucrtbased.dll` 을 지워 스크립트 빌드 시험(MSB8036)과 실행 파일을 옮겨 띄우는 시험(`0xC0000135`)이 실패했다. SDK 를 다시 깐 뒤
  `EditorApplication` 앞의 묶음 77 개와 뒤의 묶음 51 개(`UserScenario`·`ScriptBuild`·`EditorLocalization` 포함)가 지났다. `EditorApplication` 은 셰이더 인스펙터 시험의 "the shader inspector offers to open the file" 에서 멈춘다 -
  **main(72f500f2)도 같은 자리에서 같이 멈춘다**(같은 날 같은 PC 에서 잼). ~~D-348 의 전체 통과 뒤에 바뀐 것은 이 PC 의 VS·SDK 뿐이라 그쪽을 의심하지만 원인은 확인하지 않았다.~~ VS·SDK 탓이 아니었다 - 한글 작업 폴더에서 셰이더 오류의 경로를 떼지 못한 결함이다(D-350).
  **섰다 - ~~레이어 에셋·클립보드의 스크립트 필드와~~ 실제 에디터 창에서의 확인이 남았다(앞의 것은 D-364).**

- **D-348. 머티리얼의 자리에 `Mesh` 가 는다. 머티리얼 스프라이트는 엔진의 입구가 라이트맵을 곱해 빛을 받는다(머티리얼 텍스처는 t1..t6, t7 은 라이트맵). 스크립트는 공통 서비스 `Material` 로 머티리얼 에셋의 파라미터를 덮어쓰고, 볼륨은 같은 셰이더의 두 머티리얼을 파라미터로 섞는다. 셰이더 에셋에도 인스펙터가 선다.**
  (2026-10-28, [postprocess-plan.md](./postprocess-plan.md) §3.15. 사용자 지시 "남은작업 순차적으로 전부 진행 ㄱㄱ"·"위키제외", 사용자 결정: 메시 머티리얼 "최종 색 + 빛 도우미", 스프라이트 빛 "엔진이 자동으로 곱함", 파라미터 "에셋 단위 + 볼륨 섞기")
  Updates: D-347(1)(4)(머티리얼 텍스처는 t6 까지 - 질문 때는 라이트맵을 t8 에 둔다고 했으나 세 백엔드의 텍스처 자리가 8 이라 t7 에 두었다, 메시와 빛 받는 스프라이트), D-346(3)(공통 시스템 컨텍스트에 슬롯이 하나 더 는다), D-110(메시 구간이 머티리얼마다 나뉜다), D-108(메시 정점에 UV 가 붙는다).
  (1) 메시: 자리 `Mesh`(`JBRO_MATERIAL_MESH`). 사용자 `PSMain(JBroMeshInput)` 이 월드 위치·법선·UV·틴트를 받아 최종 색을 낸다. 엔진의 고정 방향광은 `JBroMeshLight(normal)` 이다(빌트인 메시와 같은 식). t0 은 없다(읽으면 거절). `MeshVertex` 에 UV 가 붙어 32 B 이고 빌트인 정육면체에 면마다 UV 가 있다. 렌더러는 뷰 안에서 머티리얼마다 메시 종류로 모아 그리고, `MeshRender3DSystem` 이 머티리얼 라이브러리로 렌더러 머티리얼을 푼다.
  (2) 스프라이트의 빛: 컴파일러가 스프라이트 자리의 사용자 글자 뒤에 엔진의 입구 `JBroSpriteMain`(`#line` 으로 제 이름을 단 맺음말)을 붙여 `PSMain` 의 색에 t7 의 라이트맵을 곱한다. 빛을 받지 않는 구간은 렌더러가 흰 텍스처를 묶는다 - 셰이더는 하나다. 라이트맵은 대상 크기의 UV 로 점 샘플한다(픽셀 자리로 `Load` 하면 1x1 흰 텍스처 밖이라 검정이었다). Vulkan 백엔드가 픽셀 단계를 `PSMain` 으로 부르므로 SPIR-V 의 입구 이름만 `-fspv-entrypoint-name=PSMain` 으로 맞춘다.
  (3) 스크립트: 공통 서비스 `Service::MaterialService`(`GetServiceContext().Material`) - `FindParameter(머티리얼 아이디, 이름)`·`SetFloat`·`SetInt`·`SetBool`·`SetVector2`·`SetColor`·`SetVector4`·`Clear`·`ClearAll`. 덮어쓰기는 **머티리얼 에셋 단위**(그 머티리얼을 쓰는 모든 것)이고 파일은 바뀌지 않는다. 형과 칸 수가 맞지 않으면 얹지 않는다. 구현은 `MaterialLibrary` 가 들고(자리 64), 머티리얼마다 파일의 블록과 얹은 블록을 따로 들어 덮어쓰기가 바뀌면 다시 짓지 않고 얹은 블록만 렌더러에 올린다. 시스템 인터페이스 `System::IMaterialSystem`(`SystemContext::Material`, 구현은 호스트의 `MaterialSystem`). `SystemContextAbiVersion` 8, `ServiceContextAbiVersion` 6.
  (4) 볼륨: 효과 종류가 블록을 스스로 섞는 고리(`PostProcessEffectType::mix`)를 가질 수 있다. `Material` 효과는 리플렉션 밖의 섞기 자료(셰이더 아이디·지금의 파라미터 블록·칸 종류)를 들고, 프로필 라이브러리가 머티리얼 라이브러리에서 떠 채운다(파라미터가 바뀌면 다시 뜬다). 같은 셰이더면 칸마다 보간(실수는 잇고, 정수는 반올림, 참거짓과 머티리얼은 반에서)하고 렌더러는 섞인 블록을 올린다. 셰이더가 다르면 반에서 통째로 바뀐다.
  (5) 에디터: 셰이더 에셋 인스펙터가 자리마다 구워 파라미터(형·초기값)와 텍스처(자리)를, 실패하면 그 오류를 보이고, `편집기에서 열기` 가 첫 오류 줄로 연다. 좁은 인스펙터의 색 칸은 네 채널이 들어가지 않으면 16 진수 한 칸, 그것도 안 되면 견본만 보인다(`Widget::ColorField`, 모든 인스펙터 공통).
  **섰다 - ~~머티리얼 스프라이트의 그림자 받기~~·~~메시의 실제 라이트(빛은 여전히 고정 방향광 하나)·오브젝트마다의 파라미터(머티리얼 인스턴스)·셰이더 그래프가 남았다.~~ → D-367·D-368·D-369.**
  (2026-11-03 고침) 그림자 받기는 남은 일이 아니었다 - 그림자가 라이트맵을 깎고 (2)의 입구가 라이트맵을 곱하므로 D-348 로 이미 된다. `PostProcessPixel` 의 `TestAMaterialSpriteFallsInShadow` 와 실제 에디터로 확인했다(postprocess-plan §3.15 끝).

- **D-347. 사용자 셰이더는 `.hlsl` 이 곧 Shader 에셋이고 픽셀 단계 하나만 적는다. 머티리얼(`.jmat`)은 셰이더·자리·적은 파라미터·텍스처를 들고, 후처리 효과 `Material` 과 스프라이트가 쓴다. 에디터가 그 자리에서 굽고 게임은 패키지의 구운 셰이더만 싣는다.**
  (2026-10-27, [postprocess-plan.md](./postprocess-plan.md) §3.14, 후처리 계획 11 단계. 사용자 지시 "11단계랑 ScriptSummaryPanel 크래시 조사해봐", 사용자 결정: Shader 에셋 "`.hlsl` 이 곧 에셋", 범위 "스프라이트까지", 효과 지점 "톤맵 뒤 + 레이어")
  Updates: D-111(Shader·Material 에셋이 실린다 - 빌트인 셰이더는 여전히 매니페스트의 `ShaderData` 다), D-322(3)(에디터 런타임 컴파일이 선다 - 계획의 `.jshader` 감싸개는 두지 않는다), D-329(`.jshader` 에셋 파일과 즉석 굽기를 11 단계로 미뤘던 것), D-342(효과 종류 `Material` 이 는다), D-232(패키지에 구운 셰이더 블롭이 는다).
  (1) Shader: 사용자는 `PSMain` 과 `cbuffer Material : register(b1)`·`Texture2D`(t1..t7)를 적고, 정점 단계·입력·엔진 값(b0)·샘플러 넷은 엔진 머리글 `JBro/Material.hlsli` 가 자리(`PostProcess`·`Sprite`)마다 준다. 같은 파일을 자리마다 따로 굽는다.
  (2) 굽기: 새 Tier E 모듈 `JBroShaderCompiler` 가 `d3dcompiler_47.dll`(DXBC·반사)과 `dxcompiler.dll`(DXIL·SPIR-V)을 실행 중에 연다. 빌드는 Vulkan SDK 의 `dxcompiler.dll`(SPIR-V 를 굽고 DXIL 을 스스로 서명한다, 실측)을, 없으면 Windows SDK 의 것을 출력 폴더에 둔다. 반사는 DXBC 에서 하고 머티리얼이 담지 못하는 것(다른 cbuffer·행렬·배열·UAV)은 거절한다.
  (3) Material: `.jmat` 는 `Shader`·`Domain`·`Parameters`(적은 것만, 나머지는 HLSL 초기값)·`Textures` 이고 에셋 모듈이 셰이더를 모르고 읽는다. `MaterialLibrary`(그래픽)가 렌더러 머티리얼로 풀고 바뀐 것을 프레임마다 한 번 다시 짓는다. 2D·3D 프레임워크가 하나씩 든다. 렌더러는 머티리얼마다 장면 포맷별 파이프라인을 미리 만든다.
  (4) 쓰는 곳: 후처리 효과 `Material`(`AfterTonemap`, 레이어에도 걸린다)과 `SpriteRenderer2D.materialId`(~~머티리얼 스프라이트는 빛을 받지 않는다. 메시는 아직 아니다.~~ → 빛과 메시 모두 D-348).
  (5) 게임 빌드: 쿡이 셰이더를 두 자리 모두 구워 구운 묶음만 싣는다(원본 없음). 게임 실행 파일은 컴파일러를 들지 않는다.
  (6) 에디터: `새 셰이더`·`새 머티리얼`, 머티리얼 인스펙터(`Shader`·`Domain`·덮어쓰기 체크가 붙은 파라미터·텍스처, 굽지 못한 까닭).
  함께 고친 것: 에디터가 위젯의 가이드 알림 자리(`Widget::SetGuideFocus`)를 걸기만 하고 떼지 않아, 에디터가 사라진 뒤 같은 프로세스의 ImGui 화면이 해제된 메모리를 읽었다 - 전체 시험마다 `ScriptSummaryPanel` 에서 죽던 까닭이다. 에디터의 자원 해제가 뗀다.
  **섰다 - ~~메시 머티리얼, 머티리얼 파라미터의 볼륨 섞기·스크립트 덮어쓰기, 머티리얼 스프라이트의 라이팅이 남았다.~~ → 넷 다 D-348 이 세웠다(셰이더 인스펙터와 함께).**

- **D-346. 후처리 볼륨(`PostProcessVolume2D`·`3D`)은 모양을 직접 들고, 게임 카메라 자리의 무게로 카메라의 프로필 위에 섞인다. 섞기는 필드의 리플렉션 종류로 정하고, 스크립트는 볼륨 핸들과 공통 서비스 `PostProcess` 로 바꾼다.**
  (2026-10-27, [postprocess-plan.md](./postprocess-plan.md) §3.13, 후처리 계획 10 단계. 사용자 지시 "9,10단계 ㄱㄱ", 사용자 결정: 볼륨 모양 "볼륨이 직접 든다", 스크립트 서비스 "계획대로 셋")
  Updates: D-322(2)(4)(볼륨 적용과 스크립트), D-344(프로필의 덮어쓴 필드가 섞기의 단위다), D-301(공통 시스템 컨텍스트에 캔버스를 가진 프레임워크가 꽂는 슬롯이 하나 더 는다).
  (1) 새 컴포넌트 둘 - `PostProcessVolume2D`(`Global`·`Box`·`Circle`)·`PostProcessVolume3D`(`Global`·`Box`·`Sphere`), 오브젝트에 하나. 모양은 오브젝트의 월드 위치·회전·크기를 따른다. 무게는 `weight` x 거리 비율(모양 안 1, 밖 `blendDistance` 안에서 0 으로, `Global` 은 1)이고 게임 카메라의 월드 위치에서 잰다.
  (2) `PostProcessMixer`(그래픽 모듈)가 카메라의 프로필을 기준으로 볼륨을 `priority` 차례로 섞는다. `Float`·`Float` 만 든 구조는 보간, `Int32` 는 보간해 반올림, 그 밖은 무게 절반에서 바꾼다. 덮어쓴 필드만 섞고, 저장하지 않는 필드는 그 항목의 에셋 아이디를 따라가며, 기준에 없는 종류는 기본값에서 더한다.
  (3) 스크립트: 볼륨의 무게·프로필은 볼륨 핸들이다. 효과 필드 덮어쓰기는 공통 서비스 `Service::PostProcessService`(`GetServiceContext().PostProcess`)이고 섞기의 맨 끝에 얹혀 지울 때까지 남는다. 시스템 인터페이스 `System::IPostProcessSystem` 은 공통 `SystemContext::PostProcess` 이고 구현은 호스트의 `PostProcessSystem` 이다. `SystemContextAbiVersion` 7, `ServiceContextAbiVersion` 5.
  (4) 2D 캔버스 뷰가 볼륨의 모양과 섞는 거리의 끝을 그린다.
  **섰다 - 3D 볼륨 기즈모와 JBroScript 카탈로그의 볼륨·서비스가 남았다.**

- **D-345. 레이어는 후처리 프로필을 들고, 그 레이어를 제 텍스처에 그린 뒤 레이어에 걸리는 효과(블러·외곽선·그림자·기본 조정·LUT)를 걸어 얹는다.**
  (2026-10-27, [postprocess-plan.md](./postprocess-plan.md) §3.12, 후처리 계획 9 단계. 사용자 지시 "9,10단계 ㄱㄱ", 사용자 결정: 레이어 효과 "새 레이어 효과 + 색 효과")
  Updates: D-322(4)(레이어 적용), D-342(`AfterLayer` 지점이 받는다 - 효과 종류에 `onLayer` 가 는다), D-279(효과가 있으면 `Normal`·1 인 레이어도 묶음을 연다), D-280(3D 레이어 뷰가 레이어 효과를 받는다), D-287(레이어 에셋이 프로필을 싣는다).
  (1) 캔버스의 `Layer` 가 프로필 아이디를 들고 캔버스 파일·레이어 에셋에 `PostProcessProfile` 로 적는다. 프레임워크가 처음 보는 아이디만 실어 레이어 차례 자리에 풀어 건다.
  (2) 새 `AfterLayer` 효과 `Blur`·`Outline`·`DropShadow`(화면 픽셀). 기본 조정·LUT 도 `onLayer` 이고, 레이어 텍스처가 곱한 알파라 색 효과는 알파로 나눠 바꾸고 다시 곱한다(`PostProcessBuilder::IsPremultiplied`). 노출·블룸·톤맵은 레이어에서 버리고 센다.
  (3) 렌더러: `BeginLayer` 가 효과 목록을 받고, 3D 레이어 뷰는 `CameraParams::layerPostProcess` 를 받는다. 효과는 레이어 텍스처 전체를 덮고, 걸 텍스처가 모자라면 그 프레임은 효과 없이 얹는다.
  (4) 레이어 인스펙터의 `후처리 프로필` 칸, 새 커맨드 `SetLayerPostProcessProfileCommand`. 캔버스 뷰의 후처리 단추가 레이어 효과도 끈다.
  **섰다.**

- **D-344. 후처리 프로필(`.jpost`)은 덮어쓴 필드만 적는 효과 목록이고, 카메라(`Camera2D`·`Camera3D` 의 `postProcessProfileId`)에 걸며, 인스펙터에서 고쳐 바로 저장한다.**
  (2026-10-27, [postprocess-plan.md](./postprocess-plan.md) §3.11, 후처리 계획 8 단계. 사용자 지시 "7, 8 단계 ㄱㄱ", 사용자 결정: 편집 자리 "인스펙터")
  Updates: D-322(2)(4)(프로필 에셋·카메라 적용), D-342(풀린 프로필을 넘기는 자리), D-306(본문을 고치는 에셋 - 이것은 자기 창이 아니라 인스펙터다).
  (1) 본문은 `Effects:` 목록이고 항목마다 `Type`·`Enabled`·덮어쓴 필드만 든 `Parameters` 다. 적히지 않은 필드는 그 종류의 기본값이다. 모르는 종류는 되쓰고, 모르는 필드·읽히지 않는 값은 경고로 버리고, 깨진 YAML 은 거절한다. 읽고 쓰기는 효과 종류 표가 있는 그래픽 모듈에 있고 에셋 모듈은 글자만 든다(새 에셋 종류 `PostProcessProfile`).
  (2) `PostProcessLibrary` 가 프로필 에셋을 뷰의 효과 목록으로 푼다 - 본문·LUT 의 세대가 바뀔 때만 다시 풀고, 블록 안의 `xxxId` 는 에셋 해석 패스로 싣고, `.cube` 는 3D 텍스처로 올린다. 2D·3D 프레임워크가 하나씩 든다.
  (3) 2D 는 게임 화면의 월드 뷰에 건다(화면 레이어는 그 뒤다). 3D 는 레이어 뷰를 다 얹은 뒤 빈 뷰 하나에서 한 번 건다 - 그래서 3D 의 장면은 백버퍼 포맷까지만 밝다. 캔버스 뷰는 게임 카메라의 프로필로 보이고 도구 막대 단추로 끈다. UI 보기는 늘 없다.
  (4) 인스펙터는 효과마다 머리·`사용`·필드마다 덮어쓰기 체크를 보이고, `효과 추가` 는 효과 종류 표를 늘어놓으며, 머리를 끌어 순서를 바꾼다. 편집은 새 커맨드 `SetAssetSourceCommand`(본문 글자 전체, 실린 에셋 제자리 재로드)다.
  (5) 게임 빌드의 패키지 모으기가 프로필 본문에서 아이디를 찾는다.
  **섰다 - ~~레이어 프로필(9 단계)과 볼륨(10 단계)이 남았다~~ → D-345·D-346.**

- **D-343. 블룸은 래스터 밉 체인이고, 컬러 그레이딩은 기본 조정과 `.cube` LUT 다. 효과가 만들 텍스처는 효과를 걸기 전에 패스 함수를 셈으로 돌려 미리 센다.**
  (2026-10-27, [postprocess-plan.md](./postprocess-plan.md) §3.10, 후처리 계획 7 단계. 사용자 지시 "7, 8 단계 ㄱㄱ", 사용자 결정: 블룸 "래스터 밉 체인", LUT "내장 값 + .cube 파일", 그레이딩 "기본 조정")
  Updates: D-342(효과 셋이 늘고 빌더가 넓어진다), D-339(풀 48 칸), D-327(3D 텍스처를 LUT 로 쓴다), D-322 의 미정(블룸의 길).
  (1) `Bloom`(HDR, 톤맵 앞): 절반 크기 밉 체인 - 선형 세기의 무릎 문턱으로 거르며 줄이기, 13 탭 줄이기, 9 탭 텐트로 키우며 `scatter` 만큼 섞기, 장면에 더하기. 거를 때 좌표를 뷰포트 안으로 묶는다. 컴퓨트 판은 만들지 않았다.
  (2) `ColorAdjustments`(톤맵 뒤): 대비·컬러 필터·HSV 색조·채도를 화면 값에서. `ColorLookup`(톤맵 뒤): `.cube` 의 3D LUT 를 삼선형으로 읽어 섞는다. 새 에셋 종류 `ColorLut`(`.cube`).
  (3) 빌더는 입력 둘·그래프 밖의 텍스처·효과가 만든 텍스처를 받는다. 렌더러는 패스 함수를 셈으로만 돌려 만들 텍스처를 세고, 풀에 모자라면 바라 두고 그 프레임은 후처리 없이 그린다 - 패스 함수는 같은 파라미터에 같은 텍스처를 같은 차례로 만들어야 한다.
  (4) 렌더러가 `RGBA16Float` 3D 텍스처를 올린다(`RegisterVolumeTexture`).
  **섰다.**

- **D-342. 후처리는 효과 종류 표의 효과를 주입 지점 차례로 뷰에 건다. HDR 효과가 있는 뷰는 장면을 `RGBA16Float` 로 그리고 톤맵에서 내린다. 빌트인은 노출과 톤맵(None·Reinhard·ACES·AgX)이다.**
  (2026-10-27, [postprocess-plan.md](./postprocess-plan.md) §3.9, 후처리 계획 6 단계. 사용자 지시 "후처리 6 단계 ㄱㄱ", 사용자 결정: HDR 포맷 "RGBA16Float", 톤맵 "추천방안대로. 고점 높은거로")
  Updates: D-322(효과 종류 표와 주입 지점의 모양을 세운다), D-339(그래프에 장면 텍스처와 효과 패스가 든다), D-291(라이트맵을 곱한 1 위의 값이 HDR 장면에 남는다).
  (1) 효과 종류 표(`PostProcessEffectRegistry`)는 프로세스에 하나이고 종류는 이름·지점·바라는 것·리플렉션 표·블록·기본값·패스 함수다. 빌트인과 사용자 효과가 같은 모양이다. 번호가 아이디다(`Exposure` 0·`Tonemap` 1).
  (2) 뷰는 `CameraParams::postProcess`(효과 목록 + 블록 바이트)로 받는다 - 쓰이지 않던 `postProcessProfile` 핸들을 대신한다. `BeginView` 가 복사한다. 효과는 지점 차례로, 같은 지점 안에서는 낸 차례로 돌고, 톤맵은 앞의 하나만 쓰며, HDR 인데 톤맵이 없으면 `None` 을 넣는다.
  (3) 효과가 있는 뷰는 장면을 `SceneColor` 에 그리고 마지막 효과가 타깃의 뷰포트 안에 쓴다. HDR 이면 장면·레이어·아래 그림 사본이 `RGBA16Float` 다. 앞 뷰가 그린 타깃은 장면으로 옮겨 이어 그린다. 장면에 그리는 파이프라인은 포맷마다 한 묶음이고 HDR 묶음은 처음 바란 프레임의 다음 `BeginFrame` 에 선다 - 그 프레임은 후처리 없이 그리고 센다.
  (4) 장면은 지금처럼 화면 값이다. 노출·곡선은 2.2 로 풀어 빛의 세기에서 재고 다시 싼다 - `None` 은 1 까지를 그대로 둔다(L4). 선형 작업 흐름으로 바꾸지 않았다.
  (5) `AfterLayer`·`AfterScreenLayers` 효과와 통째로 얹는 뷰의 후처리는 아직 받지 않고 센다(9 단계·뒤).
  **섰다 - 에디터에서 거는 길은 8 단계다.**

- **D-341. 렌더 그래프 창이 패스마다 GPU 시간을 보이고, 고른 패스가 끝난 직후의 텍스처를 미리 본다. 메뉴로 열면 붙은 도크를 창이 바라는 높이까지 넓힌다.**
  (2026-10-26, [postprocess-plan.md](./postprocess-plan.md) §3.8. 사용자 지시 "남은거 해", 고른 범위: "실제 에디터 확인·도크", "텍스처 미리보기·GPU 시간")
  Updates: D-340(남았던 내용 미리보기와 GPU 시간), D-339(그래프 실행이 시각과 사본을 끼운다), D-284(패널이 바라는 도크 높이).
  (1) RHI 에 GPU 시각을 더했다: `IRHICommandContext::WriteTimestamp(자리)`(렌더 패스 밖, 프레임마다 0 부터 빈틈없이, 512 자리)와 `IRHIDevice::ReadFrameTimestamps`(기다리지 않고 끝난 가장 최근 프레임의 것, 떠 있는 프레임 수만큼 늦다). 세 백엔드가 구현한다. 못 적는 장치는 `DeviceCaps::maxTimestampsPerFrame` 이 0 이다.
  (2) 그래프는 시각 자리를 받으면 살아남은 패스 앞(배리어 앞)뒤에 적고, 사본 요청(`SetCapture`)이 있으면 그 패스 직후에 복사한다. 렌더러는 창이 켠 동안만 재고, 미리보기 요청을 (뷰, 정적 이름 포인터, 몇 번째, 접근)으로 받아 프레임마다 찾는다 - 프레임 경로에 글자 만들기·견주기와 자원 만들기가 없다. 사본 텍스처는 장치 프레임 밖에서 만든다.
  (3) 창은 `GPU ms` 열·GPU 전체·미리보기(텍스처 줄을 누른다)를 보인다. 멈춘 그래프에도 늦게 온 시간을 (뷰, 이름, 몇 번째)로 짝지어 붙인다. 깊이는 미리보지 않는다.
  (4) `EditorPanel::GetPreferredDockHeight`·`RequestRoom`: 메뉴로 열 때 붙은 위아래 나눔을 그 높이까지 넓힌다(나뉜 높이의 60% 까지, 줄이지 않는다). 칸 경계를 끄는 값(`SizeRef`)을 고치므로 그 뒤는 사용자가 정한다.
  (5) 미리보기 요청이 바뀌면(다른 패스·텍스처) 새 사본이 뜰 때까지 상태는 `Waiting` 이다 - 앞 사본을 새 이름으로 보이지 않는다.
  **섰다.**

- **D-340. 디버그 메뉴의 `렌더 그래프` 창이 지난 프레임의 그래프를 보인다 - 패스와 건너뛴 까닭, 텍스처와 수명·나눠 쓰기, 패스마다 배리어, 풀. Vulkan 도 시험 셰이더의 SPIR-V 를 구워 그려서 잰다.**
  (2026-10-26, [postprocess-plan.md](./postprocess-plan.md) §3.7. 사용자 지시 "렌더 그래프 디버그 화면·Vulkan 복사 읽기 시험 직접 해", 사용자 결정: 자리 "디버그 메뉴의 새 패널", 내용 "패스·건너뛴 까닭·수명 막대·배리어·풀, 있어야 할 만한 것 모두, 사용자 시나리오대로")
  Updates: D-339(렌더 그래프 보기와 Vulkan 의 복사 읽기 시험), D-325~D-328(남았던 Vulkan 의 그리기·디스패치 시험), D-284(새 고유 패널 종류 `RenderGraph`).
  (1) 렌더러는 지난 프레임의 그래프·뷰·풀을 읽기 전용으로 내준다. 다음 `EndFrame` 이 다시 짓기 전까지 그대로이고, 짓다가 멈춘 프레임이면 그래프가 없다. 그래프는 패스마다 묶음 번호(뷰 번호)와 텍스처마다 진단 이름을 든다.
  (2) 창은 열려 있을 때만 그래프를 제 저장소로 떠 오고, 멈춤은 그 저장소를 그대로 둘 뿐 렌더러를 붙잡지 않는다. 한 프레임 받기는 새 그래프를 받으면 끝난다.
  (3) 수명 막대는 공용 위젯 `Widget::SpanBar` 이고, 같은 실제 텍스처를 쓰는 그래프 텍스처는 같은 색이다. 패스·엔진 텍스처 이름과 포맷 이름은 엔진 식별자라 번역하지 않는다.
  (4) Vulkan SDK 1.4.350 으로 시험 탐침의 SPIR-V 를 구웠다(`Tests/Shaders/Compile.ps1`, DXIL·DXBC 는 그대로). `ConstantBuffer`·`Subresource`·`Compute`·`RenderGraph` 가 세 백엔드 모두 그린다.
  **섰다 - 그래프 텍스처의 내용 미리보기와 GPU 시간은 D-341 로 섰다.**

- **D-339. 렌더러는 뷰를 렌더 그래프의 패스로 기록한다. 중간 텍스처는 그래프가 만들어 풀 하나에서 나눠 쓰고, 패스 앞의 배리어는 `IRHICommandContext::Barrier` 로 한 번에 건다 - "패스 밖의 텍스처는 늘 읽기 상태" 라는 RHI 계약은 그대로다.**
  (2026-10-26, [postprocess-plan.md](./postprocess-plan.md) §3.6, 후처리 계획 5 단계. 사용자 지시 "진행해", 사용자 결정: 배리어는 "계약 유지 + 일괄 전이")
  Updates: D-322(1)(그래프의 모양을 세운다), D-328(미뤄 둔 명시 `Barrier` 를 연다), D-279·D-283·D-291·D-288(레이어 텍스처·아래 그림 사본·라이트맵·그림자 마스크·깊이가 그래프 텍스처가 된다), D-283(`CopyTexture` 뒤의 상태).
  (1) 그래프(`<JBro/Graphics/RenderGraph.h>`, `JBroGraphics` 안)는 패스를 실행할 순서대로 받고, 패스마다 색·깊이 첨부와 읽기·복사·조건(`RunIfAvailable`·`RunIfMissing`)을 선언한다.
  컴파일이 수명을 재어 같은 모양(크기·포맷·쓰임)이고 수명이 겹치지 않는 텍스처를 하나로 나눠 쓰고, 없는 텍스처의 패스를 가리고 대신 그리기를 돌리며, 결과에 닿지 않는 패스를 버리고, 패스마다 배리어를 낸다.
  실행 순서는 더한 순서다(패스는 앞에서 쓴 것만 읽는다). 저장소는 `Initialize` 의 상한만큼 한 번 잡고 프레임마다 비운다 - 프레임 경로에 할당이 없다(시험이 잰다). 실행 함수는 함수 포인터 + 그래프에 복사한 자료다.
  (2) 풀(`RenderTargetPool`)은 12 칸이고 모양으로 찾는다. 컴파일이 모자란 수를 바라고 다음 `BeginFrame` 의 `Prepare` 가 만든다(디바이스는 프레임 안에서 자원을 만들지 않는다). 옛 레이어 풀 8 칸과 깊이 풀 4 칸을 대신한다.
  (3) `Barrier(JArrayView<TextureBarrier>)` 는 렌더 패스 밖에서만, 백버퍼는 받지 않고, 쓰임 규칙은 `IsTextureBarrierValid` 하나다. 이미 그 상태인 mip 은 건너뛰고 한 묶음의 같은 mip 은 하나로 합친다. 그래프는 제가 만든 텍스처만 옮긴다.
  (4) 처음 보는 크기의 첫 프레임들이 바뀌었다: 그림자 마스크를 라이트맵과 같은 프레임에 바라 둘째 프레임부터 그림자다(전에는 셋째), 레이어 묶음을 보지 않는 뷰는 내용(메시·월드 텍스트가 있는 뷰, 통째로 얹는 뷰)으로 정한다,
  레이어 묶음 뒤의 구간은 제 패스다(`Load`). 그림은 기존 픽셀 시험이 세 백엔드에서 그대로 지나는 것으로 쟀다.
  (5) D3D12 `CopyTexture` 가 `Sampled` 사본을 `COPY_DEST` 로 남겨 아래 그림 블렌드가 그것을 읽고 있었다(GPU 검증 942, D-283 부터). 복사 뒤에 원본·대상을 읽기 상태로 돌린다(Vulkan 도 원본을 돌린다). 그 픽셀 시험에 검증 레이어를 켰다.
  **섰다 - 렌더 그래프 보기와 Vulkan 의 복사 읽기 그리기 시험은 D-340 으로 섰다.**

- **D-338. 에디터 내장 AI는 Codex app-server와 엔진 도구·배포 스킬로 연결한다.** (2026-10-16, 사용자 승인 계획 구현)
  가이드 준비/시작 분리(2026-10-19, 구현·검증): AI의 guide_start가 즉시 단계를 실행해 인스펙터 탭을 가져가던 경로를 분리한다. 대화창에 준비된 가이드/시작 버튼을 표시하고 사용자 시작 전에는 대상 선택·포커스를 변경하지 않는다. 시작/취소/대상 재확인과 스킬/도구 응답을 함께 수정한다. 사용자 확정: 시작 뒤 탭 이동도 직접 수행한다. AI 가이드의 패널 경로를 User로 지정하고 자동 RequestFocus를 막으며 실제 탭/닫힌 창 메뉴를 강조한다. 내장 가이드의 기본 자동 부모 열기는 유지한다. Release 호스트/검사 오류0·기존 경고1, 관련 실제7묶음 통과와 최종 검사 코드의 Agent 재확인을 완료했다. 실제 TestProject 모델 응답/준비 카드/시작 뒤 탭 대기/직접 클릭 후 필드 안내를 캡처했고 최종 실행본도 Codex 연결 상태로 남겼다. 프로젝트·캔버스 해시는 동일하며 실계정 전체 AgentLive/세 질문 재실행은 이번 검증에 포함하지 않는다. 상세 로그와 실제 화면은 ai-agent-plan.md에 구분한다.
  TestProject 통합 검증(2026-10-19): Release 호스트/검사 빌드 오류0/기존 JBC3041 경고1, 관련4묶음 통과(AgentLive opt-in 별도 skip). 실제 TestProject 연결에서 발견한 상대 스킬 경로 거절을 제공자 경계의 UTF-8 절대 경로 정규화로 고쳤다. 수정 실행본에서 Codex 연결과 실제 대화2회, Shift+Enter 줄바꿈/Enter 전송/재첨부 없는 첨부 유지/AI 말풍선을 확인하고 원본 화면을 남겼다. 검증용 오브젝트를 실행 취소하고 첨부를 정리했으며 프로젝트/캔버스 파일 해시는 동일하다. 한글 절대 CLI 인자 실패는 상대 인자로 우회했으며 호스트 진입점은 미수정이다. 아래 작은 수정의 당시 빌드 대기 상태를 이번 결과로 갱신한다. 근거는 ai-agent-plan.md의 TestProject 절이다.
  AI 말풍선 후속(2026-10-19): 기존 메시지 컨테이너에서 AI 배경만 Clear였던 것을 공통 테마 Raised로 바꿨다. 사용자 말풍선과 같은 둥근 모서리/내부 여백/내용 높이 조절을 재사용한다. 소스 검수만 수행했고 실행 화면 확인·빌드·커밋은 다음 큰 변경 묶음에 남겼다.
  첨부 유지 후속(2026-10-19): 메시지 전송 성공 시 작성창 첨부 목록을 비우던 처리를 제거했다. 입력 글만 비우고 첨부 표시는 유지하며 다음 메시지에도 같은 참조를 전달한다. 표시·연속 Enter 전송·개별 제거를 확인하는 정식 회귀를 추가했다. 이번 작은 수정은 코드 검수까지 수행하고 빌드·실행·커밋은 다음 큰 변경 묶음의 검증 뒤 진행한다. 상세 범위는 ai-agent-plan.md에 기록한다.
  입력 키 후속(2026-10-19): Enter 전송·Shift+Enter 줄바꿈으로 변경한다. 공통 TextField의 CommitOnEnter/LiveText를 여러 줄 입력에도 적용하고 AI 작성창의 별도 Ctrl+Enter 감지를 제거한다. 다른 여러 줄 입력은 기본 동작을 유지한다. 검증 결과와 실행본 반영 여부는 ai-agent-plan.md의 입력 키 후속 절에 구분한다.
  메인 통합(2026-10-19): 기본 패널 기대 목록·12 고정 개수 누락과 DLL 해제 후 이전 PDB가 남는 진단 결함을 수정했다. 마지막 Release 전체 회귀는117묶음/종료 코드0/all tests passed이며 실계정·실오디오 opt-in과7개 Vulkan SPIR-V 부분 검증은 제외다. 로컬 main에18커밋을 fast-forward한 뒤 메인 Release 에디터를 경고0/오류0으로 빌드했다. PID51528 실행·응답·실제 화면 캡처를 확인했다. 원격 푸시/배포본 교체는 하지 않았다. 세부 로그·해시·화면·남은 검증 범위는 ai-agent-plan.md의 메인 통합 절에 둔다.
  검색 결과 없음 후속(2026-10-17): 공통 FilterCombo 폭 계산에 안내·검색 힌트를 반영하고 화면 가장자리에서는 빈 결과 안내를 줄바꿈한다. 사용자 testl 스크린샷에 대한 재현/회귀와 실제 렌더링 결과는 ai-agent-plan.md의 같은 절에 기록한다.
  툴팁/여백/모델 목록 후속(2026-10-17): 버튼용 색·글꼴이 툴팁에 전파되는 문제와 입력 폭 측정 불일치를 고쳤다. 모델 선택은 공통 FilterCombo의 기본 본문/배경/간격으로 돌리고 선택 항목에 따른 폭 변동을 없앴다. 공통 콤보의 글꼴/배율 변경 시 목록 폭 캐시도 갱신한다. Debug와 관련 네 formal 묶음 통과, AgentLive 미실행. 실제 모델 팝업·hover framebuffer를 확인했다. Windows 파일 대화상자 직접 확인은 사용자 입력 경합으로 미확인이다. 세부 증거와 미완료 범위는 ai-agent-plan.md의 + 파일 선택·전송 버튼 후속 절에 둔다.
  +/전송 후속(2026-10-17): 사용자는 +를 없애라는 뜻이 아니라 파일 선택 대화상자로 연결하라는 뜻이라고 정정했다. +를 파일 첨부로 복원하고 선택 대상 추가 동작과 구분한다. 전송은 번들 MDI의 send 아이콘으로 교체하고 본문 글자 크기와 분리해 읽기 쉬운 비율로 표시한다.
  입력부 후속(2026-10-17): 사용자 지시로 자동 줄바꿈·내용 높이 조절, 선택 대상 + 제거, 작은 모델 선택과 연결 전 상태/동작 표시를 수정한다. 단위 작업 검수는 코드/규칙/실제 화면 대조이며 매번 빌드한다는 뜻이 아니다. 수정이 모인 큰 단위에서 빌드한다. 최신 결과는 ai-agent-plan.md의 입력부 수정 절에 기록한다.
  UI 구현 착수(2026-10-16): 사용자가 시안대로 구현하도록 지시했고 재사용성을 판단해 공통/전용 위젯을 나누며 가독성 근거가 있는 유사 색을 허용했다. 엔진 타입 사용을 재강조했다. GUID 구조는 다른 워크트리 담당으로 이번 범위에서 제외한다. 이는 시안 구현 지시이며 실제 엔진 화면의 최종 검토 통과가 아니다.
  UI 시안 작성 당시 기록(2026-10-16, 구현 착수 전): 사용자 지시로 [HTML 시안 01](./ai-agent-ui-review.html)을 먼저 검토한다. 당시 승인 대기이며 엔진 UI 미반영이었다. 이후 구현 착수는 위 기록과 입력부 후속을 따른다. 승인 뒤 동일 폭·배율·상태의 실제 화면과 대조하고 차이를 수정한다. 이전 기능 시험·화면 가시성 확인을 디자인 승인으로 간주하지 않는다. 첨부 식별자/도구 응답 범위와 브라우저 확인·남은 일은 [시안 검토 기록](./ai-agent-plan.md#ai-패널-시안-검토-2026-10-16-사용자-승인-대기)에 둔다.
  Updates: D-267·D-270의 미구현 내장 에이전트 부분. D-251의 부모 자동 열기는 AI 가이드의 패널/탭에 한해 사용자 클릭 대기로 바꾼다(2026-10-19 사용자 확정). 실행 요청은 기존 커맨드/코드 문서로 처리하고, 사용법·위치 질문은 현재 행동 목록으로 YAML 가이드를 생성한다.
  인증 파일을 읽지 않고 app-server 인증 API와 계정 모델 카탈로그를 사용한다. 사용자 설치 CLI 탐색/경로 지정·모델 선택·프로젝트별 대화 복원·중단/재연결을 제공한다.
  AI JSON은 내부 통신 경계에 한정하고 프로젝트 YAML은 유지한다. 기존 인증 없는 제어 포트에 편집 명령을 추가하지 않는다.
  대상은 프로젝트·캔버스 세대와 InstanceId로 확인하고, 필드의 원래 값·소스 읽기 토큰/미저장/디스크 충돌을 검사한다. 중복 호출과 중단 뒤 호출은 다시 편집하지 않는다.
  `jbro-guide`·`jbro-create`는 엔진 콘텐츠로 함께 배포한다. 새 가이드 행동은 오브젝트 포커스 모드, 기존 스프라이트 순서 메뉴 네 개, 실제 새 스크립트 경로다.
  후속 사용자 요청의 에셋·오브젝트·컴포넌트 드래그 참조 첨부를 구현했다. 공용 위젯/꾸러미와 실제 식별자를 재사용하고 무효 참조·중복·제거·전송·기존 대화의 문맥 조회를 확인했다. 최종 Debug 빌드와 관련 6 suites, 실제 렌더링 화면 확인을 마쳤다. 이번 후속은 실제 모델 세션을 만들지 않았으며 검증 범위와 증거는 같은 작업 기록의 드래그 첨부 후속 절에 둔다.
  사용자 완료 기준: AI에 "오브젝트 포커스 모드를 어떻게 진입해?", "스프라이트 Z오더 안만지고 순서 조절 어떻게 해?", "스크립트 어떻게 만들어?"를 실제 전송하고 가이드를 확인한다.
  후속 코드 리뷰의 기능 결함 6건·UI 규칙 미준수 3건과 추가 소스 판번호/정션·NUL/첫 생성/가이드 교체·콜백 수명/기능 우회 결함을 수정했다(2026-10-16). Debug/Release 호스트·시험 빌드와 각 12개 관련 묶음, 마지막 Agent 재검증·로케일 회귀·원본 화면 확인을 마쳤다. 실제 모델 시험은 정확한 값 1로만 허용하며 수정 검증에서는 실행하지 않았다. 리뷰 중 잘못된 0 지정으로 추가 생성한 세션 1개는 사용자 지시로 영구 삭제하고 잔여 0개를 확인했다. 미변경부의 최초 Release 링크 경고와 실제 모델/게임 실행 미확인을 포함한 근거는 같은 작업 기록의 코드 리뷰 후 수정 절에 둔다.
  세 질문의 실제 Codex 가이드 생성·Windows 입력 완주·Python 원본 화면 확인을 마쳤다. 최종 Debug 호스트 빌드와 관련 10 suites가 통과했으며 기본 skip 1개와 실제 모델 실행을 구분한다. 검증에서 만든 세션 7개는 사용자 지시로 영구 삭제했다. 최종 Release/게임 기능 실행/푸시는 이 결과에 포함하지 않는다. 상세 근거는 [ai-agent-plan.md](./ai-agent-plan.md)에 둔다.

- **D-337. 읽기 전용 Markdown 문서 뷰를 공용 위젯과 전용 문서 독으로 제공한다.** (2026-10-16, 사용자 승인 계획 구현)
  재검토의 검색 직후 폭 변경·이미지 반영 반례는 정식 시험에서 실패를 먼저 확인한 뒤, 배치 후 검색 이동과 보이던 결과 유지로 수정했다. 수동 스크롤 존중 검사와 Markdown 구현·시험의 Min/Max 정리를 포함하며 최종 빌드·실행 결과는 [후속 기록](./markdown-viewer-plan.md#검색-재배치와-minmax-후속-수정-2026-10-16)에 구분한다.
  후속 코드 리뷰의 동작 결함 4건·규칙 미준수 2건은 같은 브랜치에서 수정하고 정식 Markdown 시험에 중첩·목록 순서·반복 제목·가로 검색·이미지/엔티티 반례를 추가했다. 관련 6 suites 통과와 전체 빌드·실제 실행의 최종 결과는 [수정 기록](./markdown-viewer-plan.md#코드-리뷰-6건-수정-2026-10-16)에 구분한다.
  구현과 Release x64 공용 수명 관련 7 suites·최종 문서/UI 관련 6 suites, 실제 파일 메뉴/탭/복사/검색/이미지/링크/닫기와 다시 열기 확인을 마쳤다. 정식 수명·DPI 회귀와 범위 밖 항목은 작업 기록에 구분한다. 메인 병합·푸시는 수행하지 않았다.
  MD4C 파서와 자체 렌더러를 사용하고 문서 전체 선택·복사·검색, 표·취소선·읽기 전용 체크 목록, 로컬 이미지, C++/JBroScript 어휘 강조를 포함한다. HTML·원격 이미지·편집·수식·Mermaid는 실행/지원 범위에서 제외한다.
  기존 InstancePanel·행동 표·공용 위젯·테마·로컬라이징·Task·IPlatform·ImageDecoder·RHI 경로를 사용한다. 문서는 에셋으로 임포트하지 않고, 언어 서버나 새 전역 문서 관리자를 만들지 않는다. 계약은 [ProjectRule §24](../docs/ProjectRule.md#24-읽기-전용-markdown-문서-뷰-2026-10-16-d-337), 진행과 검증은 [작업 기록](./markdown-viewer-plan.md)에 둔다.

- **D-336. 현재 JBroScript의 함수·멤버 요약을 오른쪽 독에 두고 소스 속성·초기값 편집과 기본 중단점을 연결한다.** (2026-10-15, 사용자 승인 계획의 구현 요청)
  2026-10-15 추가 검수에서 엔진 값 타입·컨테이너·단독 메뉴·성공 경로 추적 출력의 미준수와 파생 참조 저장 유실·연산자 선택 범위 결함을 확인하여 수정했다. 최종 Debug/Release 전체 빌드·각 31개 관련 suite·각 31개 실제 LSP 시험은 통과했으며 최초 Debug의 재로드 호출 스택 간헐 실패와 원인 미확인은 별도로 남긴다. 앞선 기능 검증은 규칙 전체 준수의 증거가 아니며, 수정과 최종 구성별 검증 결과는 [재검수 후 수정 기록](./script-summary-debugger.md#2026-10-15-규칙-재검수-후-수정)에 구분한다.
  Updates: D-335의 네이티브 편집기와 D-330의 엔진 중단점 프런트엔드. 요약 패널은 마지막 활성 파일을 유지하며 타입별 선언 순서로 접어 표시하고 소스로 이동한다. 이름·타입·접근 제한자·함수 선언은 읽기 전용이다.
  기존 컴파일러 AST·분석을 LSP의 `jbro/scriptSummary`·`jbro/editFieldSettings`로 노출하고 버전이 맞는 최소 범위 편집만 한 Undo로 버퍼에 적용한다. 자동 저장·빌드·게임 코드 실행은 하지 않는다. 주석·알 수 없는 속성과 `const`·`static`·구조체의 기존 의미를 보존한다.
  디버그 실행은 저장·빌드·DLL 반영·중단점 설치 응답 뒤 시작한다. 소스 불일치·미설치는 미확정 표시하고, 줄 이동·삭제/Undo·프로젝트 세션 수명·끊김 정리를 처리한다. 중단 상태에서는 코드·요약 편집을 잠근다.
  이번에는 JBroScript 요약과 기본 중단점을 추가하며 조건·감시·호출 스택 UI·재시작 후 저장은 제외한다. 사용자는 후속 확인에서 중첩 타입 언어 지원도 명시했으므로 파서·분석·C++ 이미터·중첩 요약·실제 생성 DLL 컴파일을 포함한다. 구현과 유한 검증은 [작업 기록](./script-summary-debugger.md), 계약은 [ProjectRule §22](../docs/ProjectRule.md#22-스크립트-요약-패널과-기본-중단점-2026-10-15-d-336)에 둔다.
  후속 UI 지적은 기능 계약을 바꾸지 않고 목록과 선택 상세를 분리하여 해결한다. 중첩 타입은 `Outer.Inner`로 구분하고 바깥 인스턴스를 암묵적으로 잡지 않으며, 중첩 `script`는 거절한다. 상세는 [문법 §21](./jbroscript-syntax.md#21-중첩-타입-선언과-이름-해석-2026-10-15-d-336), [컴파일러 §13](./jbroc-rules.md#13-중첩-타입과-소스-요약편집-2026-10-15-d-336)을 따른다.

- **D-335. 엔진의 네이티브 코드 편집기를 전용 도크·파일별 탭으로 제공하고 기존 JBroScript LSP를 재사용한다.** (2026-10-15, 사용자 승인: 엔진 내장 코드 편집기와 JBroScript·C++ 파일 편집, 문법/타입 강조 통합)
  2026-10-16 후속 요청으로 속성 이름을 AST에서 판별하여 LSP `decorator` 토큰과 공용 테마의 연보라 색으로 표시한다. 런타임 범위 제한 제안은 사용자가 보류했으며 이번 변경에 포함하지 않는다. 검증과 실행본 반영 범위는 [속성 강조 기록](./script-summary-debugger.md#2026-10-16-속성-이름-문법-강조)에 둔다.
  2026-10-16 실제 사용에서 숨겨진 독 탭의 선택값을 기다리며 매 프레임 포커스를 빼앗는 결함을 확인했다. 공통 `DrawDockAreas`에서 실제 표시 상태로 포커스 요청을 완료하도록 수정하고, 수정 전 실패한 정식 회귀가 수정 후 통과했다. 메뉴·우클릭·패널 전환·재선택·독 분리를 포함한 결과와 실행본 교체 상태는 [독 포커스 결함 기록](./script-summary-debugger.md#2026-10-16-독-포커스가-입력을-가로채는-결함)에 둔다.
  Updates: D-299의 기본 파일 열기 경로를 내부 코드 도크로 바꾸며 외부 편집기 열기는 명시적 옵션으로 유지한다. D-284의 비고유 패널·행동 등록·소속 도크 규칙을 적용하며 이를 폐기하지 않는다.
  스크립트 파일과 빌드 진단을 내부 탭에서 열고, 이미 열린 파일은 기존 탭을 앞으로 가져온다. JBroScript의 진단·타입 의미 강조는 기존 `JBroc --lsp`를 사용한다.
  C++ 파일 편집·어휘 강조와 C++ 언어 서버 지원은 구분하며 이번 구현에 C++ 언어 서버를 추가하지 않는다. 기존 빌드·핫 리로드 계약과 외부 편집기 설정은 유지한다.
  최종 Debug/Release 전체 빌드·CodeEditor suite·관련 회귀 10개·긴 회귀 5개, 실제 탭/진단/IME/저장/Undo/삭제/재연결과 최종 패치 재현을 확인해 요청 범위의 구현·검증을 마쳤다. 상세는 [통합 계획](./imgui-code-editor-integration.md), 후속 규칙은 [ProjectRule §21](../docs/ProjectRule.md#21-엔진-내장-코드-편집기-2026-10-15-d-335)에 둔다.

- **D-334. 사용자 스크립트 프로젝트는 엔진 소스 헤더가 아니라 주석을 지운 스크립트 SDK 사본을 include 한다.** (2026-10-15,
  사용자: "엔진 코드가 드러나는게 찝찝하긴 한데, 정확히는 코드는 상관없는데 니네가 주석단게 너무 신경쓰여. 막 D-102참고 이러고있으니까 유저입장에선 어이가 없을듯",
  "cpp에 옮기는건 나도 찬성하지 않아. 그럼 헤더만 보고 작업할 수 있던게 cpp도 봐야하니까", "스크립트 서비스만 사본으로 만들면 된다고 보는데? 유저가 엔진 내부까지 알 필요가 있나")
  Updates: D-266 의 사용자 프로젝트 include 경로(엔진 소스의 Tier S `Include` 폴더 → `Build/ScriptSdk/<차원>/Include`), D-42 의 "스크립트 타깃은 Tier S 의 Include 경로만 받는다" 를 사본으로 좁힌다.
  엔진 소스의 주석은 그대로 둔다 - 개발에 쓰는 주석이고, 옮기면 엔진 개발자가 헤더만 보고 일할 수 없다.
  새 도구 `Modules/JBroScriptSdk` 가 엔진 빌드 때 돌아 스크립트 입구(`JBro/ScriptAPI.h`·`ScriptModule.h`·JBroScript 가 내는 C++ 이 include 하는 헤더·Core 의 `JBro/Types`)에서 include 로 닿는 헤더만 옮긴다.
  서비스 헤더만으로는 컴파일되지 않아 닿는 것 전부다 - 2D 는 Tier S 헤더 191 개 중 121 개(실측). 주석은 모두 지우고(`///` 문서 주석은 엔진에 없다), 빈 줄은 한 줄로 접는다.
  JBroScript 에만 보이는 값(`InputCapture`)은 API 목록 모듈이 정의하므로 그 헤더도 `JBro/ScriptApiCatalog2D/ProjectedValues.h` 로 넣는다 - 정의로 가면 열리는 파일이다.
  입구에서 닿지 않지만 스크립트 대상 빌드를 `#error` 로 막는 컴포넌트 데이터 헤더는 그 `#error` 한 줄만 둔다 - "파일이 없다" 대신 핸들을 쓰라는 말을 본다.
  JBroScript 의 정의로 가기는 사본을 연다: API 목록의 위치표는 원본 헤더의 줄·열로 적고, 도구가 내는 줄 대응표(`ScriptSdkLineMap2D.inc`)로 사본 위치를 셈한다(표의 바이트 위치 열은 지웠다).
  Updated by: D-393(위치표는 줄 번호 대신 선언의 글자로 적고, 도구가 사본 줄의 해시를 낸다).
  엔진의 시험 프로브는 원본(`JBroScriptIncludes`)을 그대로 본다. 설치본에 SDK 를 싣는 모양은 그대로 열림이다(cpp-script-plan §4).
  확인: `ScriptProject` 묶음이 실제 사용자 프로젝트로 데이터 헤더(C1189, 사본의 `#error`)와 사본 밖 헤더(`JBro/Core/Log.h`, C1083)를 막는지 보고, 사용자 빌드를 원본 경로로 되돌린 변이를 잡았다.
  `ScriptApiCatalog` 묶음이 모든 정의가 사본의 그 이름을 가리키는지와 사본에 주석이 없는지를 본다.

- **D-333. 처음 쓰는 사람이 스크립트를 만들어 돌리기까지의 흐름을 시험으로 세우고, 그 길에서 막히는 것을 고친다.** (2026-10-15,
  사용자: "이제 유저가 에디터를 켜고, 스크립트 작성을 한다 할 때까지의 세부 시나리오를 작성하고, 적대적 유저 시나리오도 따로 작성해서 두개를 통과시켜 ... 개선사항이 보이면 일단 구현하고 나한테 보고만. UI/UX 이쁘고 깔끔하게",
  "과정속에 문서를 보고 확신하지 말고 의문이 들면 따로 다 메모해", "문서를 과신하지 말것")
  Updates: D-134 의 에디터 실행 파일(창 프로그램), D-160 의 새 프로젝트(빈 캔버스에 주 카메라), D-299 의 빌드 알림(성공 하나·실패에 첫 오류), D-300 의 다시 싣기 알림(빌드가 성공을 말한다).
  두 시나리오는 `UserScenario` 묶음(`TestScenarioAFirstScript`·`TestScenarioBHostileUser`)이다. 시험이 대화상자를 대신하는 함수로 폴더를 주고, 팝업에 글자와 키를, 인스펙터에 클릭을 넣고, 실제 MSBuild 로 빌드한다.
  정한 것: 에디터는 `SubSystem Windows`(진입점은 `main`)이고 터미널에서 띄우면 부모 콘솔에 붙는다. 새 프로젝트의 빈 캔버스에는 주 카메라 하나를 둔다. 닫기 단추가 있는 팝업은 Esc 로 닫힌다.
  모두 읽기 전용인 필드 분류(`Category`)는 인스펙터에서 접힌 한 줄 아래에 두고, 그 줄은 Id 를 쌓지 않는다. 스크립트 이름은 엔진 컴포넌트의 짧은 이름(`Transform2D`)도 받지 않는다.
  처음 배치를 지을 때 칸마다 처음 등록된 패널이 앞 탭이고 키보드는 캔버스 뷰에 남는다. 빌드가 실패하면 `빌드 결과` 가 앞에 서고 오류가 경고보다 먼저다. 에셋 핸들의 슬롯은 24 비트다 - `TextLibrary`·`SpriteLibrary` 가 `AssetSystem::SlotMask`(private)와 같은 값을 따로 적고, `TextRender` 가 폰트 표 칸 수로 지킨다.
  찾은 것: main 의 `NodeGraphAddNode` 키가 쓰이지 않아 `EditorLocalization` 묶음이 실패했다 - 지웠다. 상세는 [script-user-scenario.md](./script-user-scenario.md).
  시나리오 C(JBroScript 로 쓰는 사용자, main 에 컴파일러가 들어온 뒤): 새 프로젝트는 `Contents/Scripts` 를 만들고, `새 스크립트` 는 2D 프로젝트에서 `언어`(C++ / JBroScript)를 고른다 -
  JBroScript 는 빈 `OnStart`·`OnUpdate` 의 `.jscript` 하나다. 스크립트 폴더에 소스가 있는데 프로젝트가 없으면 빌드할 때 만든다. JBroScript 의 실행 오류(로그 그룹 `JBroScript`)는 실행 한 번에 자리마다 한 번 알린다.
  빌드 결과는 다른 오류가 있으면 `MSB3073` 을 빼고, 빌드가 성공하면 떠 있는 실패 알림을 닫는다. 엔진이 스크립트를 부르는 SEH 보호는 main 의 `ScriptGuard`(생성 코드의 검사)와 나눠 `ScriptCallGuard` 다.

- **D-332. JBroScript에서 미정이거나 애매한 동작은 가능한 한 C++에 맞춰 판단한다.** (2026-10-14)
  사용자 지시: "최대한 애매하면 c++에 맞춰". Updates: 언어의 미정·애매한 부분을 정하는 기준이며,
  단일 `ref`·실행 검사(D-317)와 초기화 전 필드 읽기 오류(D-331) 등 명시적으로 정한 의미는 유지한다.
  후속 계약은 [jbroscript-syntax.md §19](./jbroscript-syntax.md#19-미정애매한-동작의-판단-기준-2026-10-14-d-327)에 둔다.
  정적 초기화 시점 두 옵션의 질문에 사용자는 시점을 선택하지 않았다. 이 지시를 엔진 연결 뒤 초기화를 선택한 것으로 해석하지 않는다.
  C++ 기본 정적 초기화 경로와 엔진 연결 전 API 호출·실행 오류 로그의 충돌은 당시 검토 중이었다.
  **2026-10-15 후속 구현 판단:** 정적 값은 SDK `Load`가 호스트 컨텍스트·스키마·스크립트 타입 표를 연결한 뒤 생성하고 첫 사용자 콜백 전에 전체 생성을 마친다.
  타입 안의 선언 순서와 다른 타입 접근을 통한 초기화를 지키며, 미완료 필드의 간접 읽기는 `ScriptGuard` 오류와 `Load` 실패로 처리한다.
  `Unload`는 성공 생성한 타입을 역순으로 파괴한 뒤 바인딩을 푼다. 실패한 `Load`도 세대를 소비하며 실패 후 오래된 세대의 오류를 거절한다.
  이는 D-332을 적용한 구현 판단이며 사용자가 초기화 시점을 추가로 선택한 것으로 해석하지 않는다.
  상세 구현은 [언어 문법 §20](./jbroscript-syntax.md#20-정적-값의-초기화와-dll-수명-2026-10-15), Debug/Release 실제 DLL·선택 6개 suite 검증과 남은 전체 범위는 [두 단계 작업 계획](./jbroscript-ref-log-plan.md)에 둔다.

- **D-331. JBroScript 필드는 선언 순서대로 초기화하고, 아직 초기화하지 않은 필드를 읽으면 오류다.** (2026-10-14)
  사용자 결정: "앞선 필드부터 초기화하고, 아직 초기화하지 않은 필드의 읽기는 오류".
  질문에는 `Int first = second` 뒤에 `Int second = 2`가 오는 직접 읽기와, 초기화식이 호출한 메서드가 아직 초기화하지 않은 필드를 읽는 경우가 함께 포함됐다.
  Updates: [jbroscript-syntax.md §4.2](./jbroscript-syntax.md#42-필드-확정)의 필드 초깃값 계약. 후속 계약은 [§18](./jbroscript-syntax.md#18-필드-초기화-순서-2026-10-14-d-326)에 둔다.
  직접 확인 가능한 읽기는 편집·컴파일 진단으로 거절하고, 메서드 호출·빌린 접근을 통한 간접 읽기도 실행 오류로 처리한다.
  Rejected: 모든 필드에 기본값을 먼저 준비해 아직 초기화하지 않은 필드의 읽기를 허용하는 대안. 사용자는 이를 선택하지 않았다.
  이는 승인된 언어 계약이며 구현 완료 기록이 아니다. 실행 검사·정적 필드의 초기화 시점·전체 문법 조합의 검증은 아직 진행 중이며,
  현재 구현·검증 상태는 [jbroscript-ref-log-plan.md](./jbroscript-ref-log-plan.md)에 둔다.

- **D-330. 스크립트 중단점과 예외는 에디터 프로세스 안에서 엔진이 받는다. 시뮬레이션은 지금처럼 에디터에서 돌고, 중단점에서는 에디터 화면만 그리는 루프를, 스크립트 예외에서는 실행을 멈추고 되돌린다.** (2026-10-14,
  사용자: D-320 의 매 프레임 복사에 "아무리 들어봐도 에반데 이거 매 프레임 오브젝트를 복사해서 동기화한다고...?", 같은 프로세스 길에 "스크립트가 죽어도 엔진은 안죽게 하고싶은데. 정확히는 에디터", 시험 셋을 보인 뒤 "드가자")
  Obsoletes: D-320. Updates: D-319 의 붙는 방식(OS 디버거 → noninvasive no-suspend)과 중단점을 넣는 쪽(어댑터 → 엔진).
  에디터가 서는 것은 OS 디버거가 붙어 있어서다. 그래서 엔진이 스크립트 DLL 에 int 3 을 넣고 VEH 로 받아 그 자리에서 에디터 UI 와 그리기만 돌리고(프레임워크 갱신 없이), 어댑터는 프로세스를 세우지 않고 붙어 엔진이 넘긴 `CONTEXT` 로 `.cxr` 해서 읽는다.
  스크립트 훅 호출은 SEH 로 감싸 예외를 받으면 실행을 멈추고 실행 전 캔버스로 되돌린다. `__fastfail`·`abort`·메모리 덮어쓰기는 같은 프로세스로는 못 막는다.
  실측(임시 코드, 커밋하지 않음): 실제 에디터가 중단점에서 8 초 동안 1921 프레임을 그리며 오브젝트 선택과 인스펙터·캔버스 뷰가 됐고, 스크립트의 null 쓰기(`0xc0000005`)를 받고 살아 되돌렸다.
  스크래치 호스트에 noninvasive 로 붙어 줄 → 주소·int 3 넣기·`.cxr` 스택·natvis 값이 됐고 그동안 호스트가 돌았다. 상세는 [script-debug-plan.md](./script-debug-plan.md).

- **D-329. 빌트인 셰이더는 매니페스트 한 곳(`ShaderManifest.psd1`)에 적고, `Compile.ps1` 이 바이트코드 헤더와 프로그램 표를 만든다. 렌더러는 `GetBuiltinShader` 의 `ShaderData` 로 파이프라인을 채운다.**
  (2026-10-15, [postprocess-plan.md](./postprocess-plan.md) §3.5, 후처리 계획 4 단계. 사용자 결정: 범위는 "매니페스트+자료형" - `.jshader` 에셋 파일과 에디터의 즉석 굽기는 11 단계)
  Updates: D-111(빌트인 셰이더도 Shader 자료 - 이번에 선 것은 자료형 `ShaderData` 와 빌트인 표이고 에셋 레지스트리 등록은 아직이다), D-322(4 단계의 범위를 줄였다).
  (1) 매니페스트는 `Stages`(심볼·파일·진입점·단계)와 `Programs`(셰이더 둘·푸시 상수 크기와 단계·상수 버퍼·텍스처·샘플러 개수와 단계)다. 셰이더 하나를 더하는 일은 매니페스트 두 줄과 `Compile.ps1` 한 번이다.
  (2) `ShaderData`(`JBroAsset`)는 `[단계][백엔드]` 바이트코드와 자리표 다섯(`ShaderResourceRange{count, stageMask}`)을 든다. 단계 비트는 RHI 의 `ShaderStage` 와 같다. 파라미터 블록 레이아웃은 6 단계에서 더한다.
  (3) 렌더러의 `ApplyShader` 가 셰이더·푸시 상수·자리표를 파이프라인 서술자에 옮기고, 그 API 의 코드가 없거나 C++ 푸시 구조체 크기가 매니페스트와 다르면 렌더러 초기화가 실패한다.
  (4) 자리표는 셰이더가 실제로 읽는 자리와 정확히 같아야 한다. `BuiltinShaderTests` 가 DXBC 를 `D3DReflect` 로 열어 잰다. 처음 돌 때 쓰지 않는 자리 선언 다섯(외곽선 둘·레이어 합성 둘·그림자 빛의 샘플러와 외곽선 첫 패스의 t1)을 찾아 렌더러의 묶기와 함께 뺐다.
  **섰다 - SPIR-V 헤더는 Vulkan SDK 가 있는 기계에서 매니페스트로 다시 굽는다(이번엔 `-SkipSpirv`, 셰이더가 바뀌지 않아 옛 헤더가 그대로 맞다).**

- **D-328. 컴퓨트는 렌더 패스 밖에서 돌고 배리어는 `Dispatch` 가 건다. 읽고 쓰는 텍스처는 u0..u3, 구조화 버퍼는 u4..u7 이다. 명시 `Barrier` API 는 렌더 그래프(5 단계)와 함께 연다.**
  (2026-10-15, [postprocess-plan.md](./postprocess-plan.md) §3.4, 후처리 계획 3 단계. 사용자 결정: 명시 `Barrier` 는 "5단계로 미룸" - 쓰는 쪽이 생길 때 모양을 정한다)
  Updates: D-322(3 단계 중 `Barrier` 를 5 단계로 옮긴다), D-325(자리표에 `storageTextures`·`storageBuffers` 와 `Compute` 단계를 더한다), D-326(디스패치 뒤에도 "패스 밖의 텍스처는 읽기 상태").
  (1) `CreateComputePipeline`·`SetComputePipeline`·`Dispatch`. 렌더 패스 안에서는 거절한다. 상수 버퍼·텍스처·샘플러 묶기는 그래픽과 같은 함수이고 걸린 파이프라인의 자리표를 따른다.
  (2) 레지스터: 읽고 쓰는 텍스처 u0..u3(`SetStorageTexture`, mip 하나), 구조화 버퍼 u4..u7(`SetStorageBuffer`) - 텍스처 수와 상관없이 u4 부터라 레지스터가 밀리지 않는다.
  SPIR-V 는 `-fvk-u-shift 24 0` 으로 binding 24..31. 그래픽 자리표는 storage 를 받지 않는다.
  (3) 구조화 버퍼는 `BufferUsage::Storage` + `stride`, `Device` 메모리만이다. 읽고 쓰는 텍스처는 2D 이고 장치가 타입 있는 UAV 를 받는 포맷만이다(sRGB·깊이 안 됨).
  (4) `Dispatch` 앞에서 UAV 대상을 쓰기 상태로 옮기고 이미 쓰기 상태면 UAV 배리어를 걸며, 뒤에서 `Sampled` 텍스처를 읽기 상태로 되돌린다. 버퍼는 쓰기 상태에 남는다.
  디스패치 사이의 UAV 배리어가 빠지는 것은 시험이 잡지 못한다(뮤테이션이 살아남았다, 계획 §3.4) - 코드로 지킨다.
  **섰다 - 명시 `Barrier` 는 D-339 로, Vulkan 의 디스패치 시험은 D-340 으로 섰다.**

- **D-327. 3D 텍스처는 셰이더가 읽기만 하는 텍스처다 - mip 하나, `WriteTexture` 한 번에 조각 전부. 샘플러는 W 축을 받는다.**
  (2026-10-15, [postprocess-plan.md](./postprocess-plan.md) §3.3, 후처리 계획 2 단계의 끝. 컬러 그레이딩 LUT(7 단계)가 쓴다)
  Updates: D-326(차원 규칙을 세 백엔드가 같은 함수로 본다 - 2D 는 배열 없이).
  (1) `TextureDesc::dimension`, 3D 는 `depthOrLayers` 가 깊이다. 규칙은 공용 `IsTextureDimensionValid`: 읽기 쓰임만(`Sampled`·`CopySource`·`CopyDestination`), mip 하나,
  세 변 모두 `DeviceCaps::maxTexture3DSize`(D3D 2048, Vulkan 은 장치의 `maxImageDimension3D`) 까지, 깊이 포맷 안 됨. 3D 에 그리기·mip 사슬·UAV 는 필요한 단계(3 단계 컴퓨트 등)에서 연다.
  (2) `WriteTexture` 는 깊이 0 부터의 조각을 빽빽하게 이어 받는다. `WriteTextureRegion`·`ReadTexture` 는 3D 를 거절한다.
  (3) `SamplerDesc::addressW`. 전에는 세 백엔드 모두 W 를 늘 Clamp 로 두었다.
  **섰다 - Vulkan 의 그리기 시험도 D-340 으로 섰다.** 원격의 D-405 도 같은 시험을 세우며 Vulkan RHI 결함 둘을 고쳤다.

- **D-326. 텍스처는 mip 마다 그리고 읽는다 - 첨부의 `mipLevel`, mip 하나를 묶는 `SetTextureMip`, mip 마다의 상태. 읽기도 하는 깊이는 패스 뒤에 셰이더 읽기 상태로 돌아간다. 지금 패스가 그리는 자리는 읽지 못한다.**
  (2026-10-15, [postprocess-plan.md](./postprocess-plan.md) §3.2, 후처리 계획 2 단계 중 서브리소스·상태·깊이 읽기. 사용자 지시 "2단계 ㄱㄱ")
  Updates: D-325(자리표의 단계 - 정점 단계 텍스처 읽기가 이제 D3D12·Vulkan 에서 맞는 상태로 읽힌다), D-107·D-108(세 백엔드의 같은 계약).
  (1) `ColorAttachmentDesc::mipLevel` 로 mip 하나에 그린다. 렌더 영역과 기본 뷰포트는 그 mip 의 크기다. `SetTextureMip` 은 mip 하나만 묶고 셰이더에게는 mip 이 하나뿐인 텍스처로 보인다.
  (2) 백엔드는 mip 마다 RTV·SRV(Vulkan 은 이미지 뷰)를 텍스처를 만들 때 미리 만든다 - 그리기 경로에서 뷰를 만들지 않는다. 그래서 mip 수 상한 `MaxTextureMipLevels`(16)를 두고,
  mip 수 검사는 공용 `IsMipCountValid` 하나다. 깊이는 mip 1 개만 받는다.
  (3) D3D12 는 mip 마다 상태, Vulkan 은 mip 마다 레이아웃을 든다. 패스는 그리는 mip 만 옮기고 끝나면 그 mip 만 읽기 상태로 돌린다. D3D12 의 읽기 상태는 `PIXEL | NON_PIXEL` 이다.
  (4) `DepthStencil | Sampled` 깊이는 패스 뒤에 읽기 상태로 돌아가 다음 패스가 `SetTexture` 로 읽는다. 막혔던 까닭은 백엔드마다 달랐다 - D3D12 는 상태를 돌리지 않았고,
  D3D11 은 typeless 로 만들지 않아 생성이 실패했고, Vulkan 은 레이아웃을 돌리지 않았다.
  (5) 지금 패스가 그리는 mip·깊이를 같은 패스에서 읽으려 하면 `SetTexture`·`SetTextureMip` 이 거절한다(`RenderPassTargets`). 전에는 D3D12 가 받아 검증 오류, D3D11 은 몰래 떼어 냈다.
  (6) `CopyTexture` 는 mip 이 하나인 것만 받는다. 배열은 세 백엔드 모두 받지 않는다(`depthOrLayers == 1`) - D3D12 만 반쯤 받고 있었고 쓰는 곳이 없었다.
  **섰다 - 3D 텍스처는 D-327 로, Vulkan 의 그리기 시험은 D-340 으로 섰다.** 원격의 D-405 도 같은 시험을 세우며 Vulkan RHI 결함 둘을 고쳤다.

- **D-325. 상수 버퍼 슬롯은 b 레지스터 번호이고 b1..b7 이다(b0 은 푸시 상수). 파이프라인은 종류마다 개수와 단계를 적은 자리표를 들고, 프레임마다 바뀌는 상수는 슬롯마다의 업로드 링으로 올린다. 푸시 상수는 세 백엔드 모두 128 B 다.**
  (2026-10-14, [postprocess-plan.md](./postprocess-plan.md) §3.1, 후처리 계획 1 단계. 인계서 [handoff-postprocess.md](./handoff-postprocess.md) 의 "다음에 시작할 일")
  Updates: D-322(1 단계를 세운다), D-107·D-108(세 백엔드의 같은 계약에 상수 버퍼를 더한다).
  (1) `GraphicsPipelineDesc::bindings`(`BindingLayoutDesc`)가 `sampledTextureCount`·`samplerCount` 를 대신한다. 종류마다 `BindingRange{count, stages}` 이고 검사는 `IsBindingLayoutValid` 하나다.
  상한은 `IRHIDevice::GetCaps()` 의 `DeviceCaps` 가 말한다. UAV 는 3 단계에서 같은 표에 더한다.
  (2) 상수 버퍼 슬롯 번호는 HLSL `b` 레지스터 번호다. b0 은 푸시 상수(D3D12 루트 상수·D3D11 파이프라인 상수 버퍼·`[[vk::push_constant]]`)라 비워 두고 b1..b7 을 쓴다.
  SPIR-V 는 b-shift 없이 binding 1..7 이다 - 계획 §2.1 의 "binding 0~7 에 `-fvk-b-shift`" 를 이것이 대신한다(b0 이 binding 을 갖지 않으므로 옮길 것이 없다).
  (3) `SetConstantBuffer(slot, buffer, offset, size)` 의 오프셋·크기는 256 B 배수다. D3D12 는 루트 CBV, D3D11 은 11.1 의 `*SetConstantBuffers1`, Vulkan 은 동적 유니폼 버퍼다.
  (4) `ConstantRing`(JBroRHI)이 프레임 슬롯마다 `Upload` 상수 버퍼 하나에 정렬해 쌓는다. **`Upload` 상수 버퍼는 링으로만 쓴다** - 오프셋 0 쓰기가 새 바퀴(D3D11 은 `DISCARD`),
  그 뒤는 쓴 구간을 다시 쓰지 않는다(`NO_OVERWRITE`). D3D11 은 두 11.1 기능이 다 있어야 `constantBufferOffsets` 가 참이고, 아니면 링을 만들지 않는다.
  (5) 푸시 상수 상한을 세 백엔드 모두 128 B(`MaxPushConstantBytes`)로 둔다 - Vulkan 이 보장하는 최소다. 더 큰 것은 상수 버퍼로 올린다.
  (6) 인덱스 없는 그리기 `DrawInstanced` 와 포맷 `R11G11B10Float`·`R16Float`·`R32Float`·`RG16Float`·`RGBA32Float`(enum 끝). Vulkan 은 포맷의 쓰임을 장치에 묻고 없으면 만들지 않는다.
  (7) D3D11 이 선언하지 않은 텍스처·샘플러 슬롯을 거절한다(전에는 8·4 안이면 받았다) - 세 백엔드의 계약을 맞췄다.
  **섰다 - Vulkan 의 그리기 시험은 D-340 으로 섰다(그 전 사정은 아래).** 이 기계에 Vulkan SDK 의 dxc 가 없어 시험 셰이더의 SPIR-V 를 굽지 못했다(사용자 결정 "Vulkan은 나중에", 받지 않는다).
  Vulkan 은 상한·링 시험만 돌고 묶기·그리기·포맷은 컴파일만 됐다. 원격의 D-405 도 같은 시험을 세우며 Vulkan RHI 결함 둘을 고쳤다.

- **D-324. 노드 그래프 창을 기존 에디터 관례에 맞춘다 - 캔버스 뷰의 부드러운 카메라, 입력과 그리기의 분리, 도크마다의 창 클래스, 노드 인스펙터 패널, 저장하지 않은 것을 묻는 창.**
  (2026-10-07, [node-graph-plan.md](./node-graph-plan.md) §3, 사용자 지적: "왜 캔버스뷰처럼 부드러운 무브먼트로 안만들었는가", "노드 잡았다 뗐을 때 잠깐 순간이동했다 돌아옴",
  "왜 노드그래프가 메인 독에도 도킹이 됨?", "우측 사이드바는 인스펙터처럼 따로 나눠", "노드 더블 클릭하면 해당 인스펙터 포커스",
  "디스크에서 다시 읽기는 지금 작업한게 있으면 매우 위험한 동작인데 경고도 없음", "내가 지적한거의 흐름을 파악해서 알아서 전수 수정 해라")
  Updates: D-323(편집 화면), D-284(패널은 도크에 속한다 - 이제 다른 도크로 끌어 넣을 수도 없다), D-252(부드러운 카메라를 노드 그래프도 쓴다).
  (1) 카메라는 그리는 것과 가려는 것이 따로이고 `1 - exp(-10 x 초)` 로 따라간다. 휠 줌의 기준점은 가려는 카메라로 잰다. 맞춤은 스페이스바이고 고른 노드에 맞춘다.
  처음 연 그래프는 사람이 카메라를 건드리기 전에 캔버스 크기가 바뀌면(인스펙터가 서며 도크가 갈라진다) 다시 맞춘다.
  (2) 위젯은 `BeginNodeGraphCanvas`(입력 → 사건)와 `EndNodeGraphCanvas`(그리기)로 나뉘고 패널이 그 사이에 커맨드를 적용한다. 하나였을 때는 노드를 놓는 프레임에
  옛 자리가 한 번 그려졌다.
  (3) 도크마다 창 클래스(`DockAreaClass`)를 두고 도크 공간과 그 도크의 패널에 같은 클래스를 준다. 메인 도크·스프라이트 뷰어·사운드 이펙트·노드 그래프 모두다.
  떠 있는 창으로 빼는 것은 막지 않는다. 오른쪽을 바라는 패널(`GetPreferredDock() == Right`)은 처음 설 때 그 도크를 갈라 오른쪽 칸에 붙는다.
  (4) 노드 인스펙터(`NodeGraphInspectorPanel`, 노드 그래프 도크의 고유 패널)가 마지막으로 포커스를 가진 그래프의 고른 노드를 보인다. 노드를 두 번 누르면 앞으로 온다.
  인스펙터에 포커스가 있어도 실행 취소·다시 실행·저장은 그 그래프의 것이다(`node_inspector.*`).
  (5) 저장하지 않은 것이 있으면 디스크에서 다시 읽기·닫기·탭의 닫기 단추가 먼저 묻는다(`ConfirmPopup`). 패널은 `EditorPanel::OnCloseRequested` 로 닫기를 미룰 수 있다.
  **같은 흐름을 에디터 전체에서 고쳤다**("내가 지적한거의 흐름을 파악해서 알아서 전수 수정 해라"). 조사로 찾은 곳과 고친 것:
  (6) 저장하지 않은 작업. 패널은 `HasUnsavedChanges`·`SaveChanges` 를 둔다(노드 그래프·사운드 이펙트·프로젝트 설정). 에디터의 `HasUnsavedWork` 가 캔버스와
  패널을 모아 보고, 끝내기(메뉴와 창의 닫기 단추)·다른 프로젝트 열기·새 프로젝트가 먼저 묻는다(모두 저장 / 저장하지 않음 / 취소, 저장하지 않은 것을 이름으로 적는다).
  창의 닫기 단추를 거두려고 플랫폼에 `IPlatform::CancelClose` 를 더했다(기본은 아무것도 하지 않는다, Windows 는 닫기 표시를 지운다).
  재생 정지와 스크립트 필드가 바뀐 리로드는 `EditorCommandManager::Clear` 대신 `ClearHistory` 를 쓴다 - `Clear` 는 저장 기준까지 0 으로 돌려, 저장하지 않은 캔버스를
  저장된 것으로 보이게 했고 그 뒤 다른 캔버스를 열면 묻지 않고 버렸다. 프로젝트를 닫으면 메인 도크 밖의 패널을 모두 닫는다(전에는 스프라이트 뷰어만 닫아
  사운드 이펙트 창이 지난 프로젝트의 에셋 번호와 초안을 들고 남았다).
  (7) 단축키가 캔버스로 새는 것. 캔버스를 고치는 전역 행동(`canvas.*`·`edit.*`·`object.*`)은 `mainDockOnly` 이고 메인 도크 밖의 창에 포커스가 있으면 돌지 않는다 -
  사운드 이펙트·스프라이트 뷰어에서 Delete 가 캔버스 오브젝트를 지웠고 Ctrl+Z·Ctrl+S 가 캔버스를 되돌리고 저장했다. 사운드 이펙트 창은 편집을 창마다의 커맨드로 하고
  (`sound_effect.undo`·`redo`·`save`, 슬라이더 끌기는 하나로 합친다) 다시 읽기·닫기·탭 닫기 전에 묻는다. 프로젝트 설정은 Ctrl+S 가 설정을 저장하고(`project_settings.save`),
  탭 이름에 `*` 가 붙고, 되돌리기 전에 묻는다. 묻는 창의 문구는 파일 창이 함께 쓰는 `file_window.*` 키다.
  (8) 부드러운 카메라를 `ViewCamera`(에디터 공용)로 떼었다. 노드 그래프와 스프라이트 뷰어의 시트가 쓴다. 시트는 휠이 마우스 아래를 고정한 채 줌하고, 오른쪽·가운데
  단추로 끌면 옮기고, 맞춤(단추·스페이스바 `sprite_viewer.frame`)은 미끄러져 간다. 스크롤바는 없다.
  (9) 그린 뒤에 바꿔 한 프레임 늦던 것. 캔버스 뷰는 손잡이(폴리곤·라이트 편집·기즈모·고르기)를 먼저 돌리고 표시(격자·콜라이더·선택 테두리·피벗)를 뒤에 그린다 -
  그리기 목록을 두 칸으로 나눠 화면의 겹침은 그대로다. 스프라이트 뷰어는 누른 칸을 그리기 전에 고른다. 계층 드롭과 목록 재정렬은 고치지 않았다 - 끄는 동안 줄이
  그대로이고 끼울 선만 그어져, 놓는 프레임에 옛 순서가 보여도 끄는 동안의 모습과 같다(노드 그래프처럼 미리 옮겼다 되돌아가지 않는다).
  (10) 도크 가두기는 (3) 이 모든 도크에 걸었다. 조사에서 다른 길은 찾지 못했다.
  검증: 노드 그래프 통합 시험에 다른 프로젝트 열기·창의 닫기 단추가 묻는지, 그래프에 포커스가 있을 때 Delete·Ctrl+Z 가 캔버스에 닿지 않는지를 더했고,
  `EditorCommandTests` 에 `ClearHistory` 가 저장 안 됨을 지키는지를 더했다. 스프라이트 뷰어 시험은 맞춤이 미끄러져 간 뒤에 잰다. 관련 에디터 시험 스물두 개
  (노드 그래프·스프라이트 뷰어·사운드 이펙트·기즈모·고르기·폴리곤·라이트·선택 테두리·패널 닫기·재생 정지·프로젝트 설정·단축키 포커스)가 지난다.
  `TestTheEditorEditsPicksAndWarnsAboutText` 는 혼자 돌리면 폰트 옵션 줄을 찾다 15 분 안에 끝나지 않는다 - 이번 작업 전 커밋(`bbee7465`)에서도 같아 원래 있던 것이다.
  전체 스위트에서 그 줄을 찾지 못한 실패가 한 번 났다. main 에 합치기 전의 전체 실행에서 다시 본다.

- **D-323. 노드 그래프 프레임워크를 따로 먼저 세운다 - 모델은 새 Tier E 모듈 `JBroNodeGraph`, 편집은 그래프 창마다의 커맨드 스택, 다듬기는 샘플 도메인 `Math` 와 `.jgraph` 에셋으로.**
  (2026-10-07, [node-graph-plan.md](./node-graph-plan.md), 사용자 지시: "노드그래프 에디터 프레임워크를 제공해줬으면 해?", "따로 먼저 진행하고, 노드 그래프를 제작 후 너를 통해 폴리싱하는 느낌으로",
  고른 것: 구현 "직접, 위젯 계층 위에", 모델 "새 Tier E 모듈 JBroNodeGraph", 되돌리기 "커맨드, 그래프 창마다 스택", 시험 대상 "수식 샘플 도메인 + .jgraph 에셋")
  Updates: D-322(셰이더 그래프의 그래프 모델과 편집 화면을 이것이 맡는다).
  (1) 서드파티(imgui-node-editor)를 쓰지 않는다 - 노드 자리·선택을 제 쪽에 따로 두어 "편집은 커맨드로만"·"대상은 번호로" 와 부딪힌다.
  (2) 그래프는 늘 DAG 다. 입력 하나에 링크 하나, 잇기는 핀 타입 변환·순환을 본다. 파일에는 핀을 이름으로 적는다.
  (3) 그래프 창마다 제 커맨드 스택을 든다. 캔버스 스택과 섞이지 않아 캔버스를 바꿔도 그래프 이력이 남는다. 저장은 따로다.
  1 단계(모델 모듈 `Modules/JBroNodeGraph`)와 2 단계(화면 모델·`Widget::NodeGraphCanvas`·`NodeGraphPanel`·`.jgraph` 에셋)가 섰다.
  남은 것은 사용자와 다듬기(3 단계)다.

- **D-322. 후처리는 초석부터 깐다 - RHI 확장, DAG 렌더 그래프(지금 패스까지 옮긴다), 효과 종류 표와 주입 지점, 프로필·Shader·Material 에셋, 카메라·레이어·볼륨 적용.**
  (2026-10-07, [postprocess-plan.md](./postprocess-plan.md), 사용자 지시: "무조건 확장성우선. 지금 당장 어차피 엔진 쓰지도 않음. 지금 당장은 나중에를 위한 초석을 다 깔아놓아야함",
  고른 것: 렌더 그래프 "DAG", 에셋 타입 비트 "8비트로", 셰이더 빌드 "매니페스트 + 에디터 런타임 컴파일", 적용 단위 "카메라·레이어·볼륨 모두")
  Updates: D-33(Render Graph 가 패스 순서·수명·배리어를 맡는다 - 그 그래프의 모양을 정한다), D-111(빌트인 셰이더도 Shader 에셋 - 굽는 길을 정한다),
  공용 todo 의 "렌더 패스 그래프는 선형, 완전한 DAG 는 과하다"(이 결정이 대신한다).
  (1) 렌더 그래프는 패스마다 읽기·쓰기를 선언하는 DAG 다. 실행 순서·수명·배리어·transient 공유·닿지 않는 패스 버리기를 그래프가 낸다. 저장소는 프레임 시작에 비우는 고정 용량 아레나이고
  실행 함수는 함수 포인터 + 자료 포인터다(프레임 경로 할당 없음). 지금의 라이트맵·그림자·레이어 묶음·뷰 합성·외곽선도 그래프 패스로 옮겨 중간 텍스처 풀을 하나로 한다.
  (2) 에셋 핸들의 타입 비트를 4 에서 8 로 넓힌다(`Asset.h` `TypeShift` 28 → 24). 타입 256, 타입마다 슬롯 1,600 만이다. **섰다**(2026-10-07) -
  `Asset.cpp` 의 `MakeHandle` 이 28 을 따로 적고 있어 같은 상수로 묶고 `GetType` 에 `static_assert` 를 두었다. 노드 그래프(D-323)가 열여섯째 타입이라 먼저 했다.
  (3) 셰이더는 목록 한 곳(매니페스트)에서 굽는다. 에디터는 dxc·d3dcompiler 로 Shader 에셋을 그 자리에서 굽고, 게임은 `.jpak` 에 미리 구운 것만 싣는다.
  (4) 적용은 카메라의 기준 프로필, 레이어의 프로필, 볼륨 컴포넌트(`PostProcessVolume2D`·`3D`, 새 컴포넌트)를 모두 받는다. 스크립트에는 볼륨 무게·프로필·필드 덮어쓰기만 여는 서비스를 둔다(새 서비스).
  게임 스크립트에 렌더러·RHI·GPU 콜백은 열지 않는다(D-33).
  **계획만 섰다 - 구현 전이다.**

- **D-321. 휠 줌은 가는 내내 마우스 아래를 붙잡고, 오브젝트·레이어 복사는 시스템 클립보드의 YAML 글자다.**
  (2026-10-07, 사용자 지적: "캔버스뷰 따라하면 되는데 왜 못해 이걸. 타겟포지션으로 관리안해? 왜 자꾸 마우스 휠 드르륵하니까 현재포지션 기준으로 가서",
  D-324 의 "노드 복사/붙여넣기 등등은 오브젝트처럼 YML문자열로" - 기존 엔진의 오브젝트 복사가 YAML 글자를 시스템 클립보드에 두었다(`EditorGuiActions.cpp:315`))
  Updates: D-324(카메라), D-252(따라가는 값), D-298(레이어 클립보드), D-233(붙여넣은 나무 밖의 참조).
  (1) `ViewCamera::Follow` 가 줌이 아니라 **보이는 크기(1/줌)** 를 따라간다. 휠의 기준점은 가려는 카메라로 재고 있었지만, 줌과 팬을 같은 몫으로 옮기면
  `pan = 기준점 - (마우스 - 원점) x 크기` 가 가는 도중에 깨져 화면이 지금 자리에서 커졌다가 옆으로 미끄러졌다. 캔버스 뷰는 직교 크기를 따라가서 그 식이
  지켜진다 - 같은 것을 따랐다. 노드 그래프와 스프라이트 뷰어가 함께 고쳐진다. 시험은 다 간 뒤만이 아니라 따라가는 프레임마다 마우스 아래 점을 잰다(옛 식에서 실패했다).
  (2) 오브젝트 복사는 고른 나무를 캔버스 파일 모양의 YAML(`WriteObjectsText`, 맨 앞 키 `ObjectsVersion`)로 적어 시스템 클립보드에 둔다. 붙여넣기는
  `PasteObjectsTextCommand` 가 `ReadObjectsText` 로 새 오브젝트를 만들고 그 나무를 떠 둔다(되돌리기·다시 하기는 `AddLayerFromAssetCommand` 와 같은 길).
  다른 에디터 창에 붙이거나 글 편집기에서 고친 글자도 읽힌다. 레이어 복사도 같은 클립보드에 레이어 에셋 글자를 둔다 - Ctrl+V 는 클립보드의 글자가 무엇인지로 가른다.
  (3) 나무 안의 참조는 파일 안 번호, 나무 밖의 참조는 이번 실행의 번호(`@123`)로 적는다. 글자에 프로세스 표시(`Session`)가 있어, 다른 프로세스가 쓴 글자면
  `@` 번호를 버린다(그 번호는 이 프로세스의 아무 오브젝트나 가리킬 수 있다). 레이어는 고른 레이어 → 부모의 레이어 → 적힌 레이어(이 캔버스에 있으면) → 기본 레이어 순이고,
  자식은 뿌리를 따른다(D-135).
  (4) 숨은 창으로 뜬 에디터(시험·도구)는 UI 안의 클립보드를 쓴다(`EditorUI::UsePrivateClipboard`) - 시험이 사용자가 복사해 둔 것을 덮지 않고, 다른 에디터와 섞이지 않는다.
  프로젝트를 닫아도 클립보드 글자는 남는다(전에는 스냅샷의 번호가 그 프로젝트의 것이라 비웠다).
  (5) 노드 그래프 둘째 다듬기(2026-10-14, [node-graph-plan.md](./node-graph-plan.md) §3): 노드 찾기 메뉴·주석(`Graph::Comment`, C 로 감싸기)·링크 경유점(`Link::waypoints`)·
  미니맵·노드 안 값 칸. 찾기 메뉴가 하위 메뉴 "노드 추가" 를 갈음해서 아무도 부르지 않게 된 키 `node_graph.add_node` 를 뺐다(`EditorLocalization` 의 안 쓰는 키 검사). 주석과 경유점은 그래프 YAML 에 있을 때만 적힌다. 복사·붙여넣기는 고른 것 사이의 링크만 옮긴다 - 고르지 않은 노드에서 오던 링크를 잇는
  붙여넣기는 만들었다가 뺐다(사용자: "필요없어").
  남긴 것: 컴포넌트 복사는 D-167 대로 에디터 안의 스냅샷이다(오브젝트 클립보드와 따로 산다는 결정이라 이번에 바꾸지 않았다).
  검증: `CanvasFileTests` 의 `TestObjectsTextCopiesATreeAsYaml`(나무만 적힘·뿌리는 뿌리로·바깥 참조 `@`·같은 프로세스는 원본을 잡고 다른 프로세스는 버림·부모 아래와 레이어·
  손으로 고친 글자·읽지 못하면 그대로). 바깥 참조를 `@` 로 적는 줄을 빼는 뮤테이션이 그 단언에서 죽었다. 복사·붙여넣기를 쓰는 에디터 시험 아홉과 가이드 스위트가 지난다.

- ~~**D-320. 에디터의 실행은 시뮬레이션 프로세스에서 돈다. 그냥 실행과 디버그 실행이 같은 길이고, 사용자가 보는 실행 동작은 지금과 같다.**~~ → D-330 가 대체했다(매 프레임 상태 복사를 받아들이지 않았다). (2026-10-14,
  사용자: "중단점에서 서면 에디터 전체가 멈춥니다 이건 무조건 해결해야하는데", 실행 중 캔버스 뷰·하이어라키·인스펙터가 도는 상태를 보이고 고칠 수 있어야 하고 스크립트가 도는 곳만 옮긴다는 물음에 "1. ㅇㅇ 2. ㅇㅇ",
  디버그 실행만 옮기는 갈래를 보인 뒤 "그냥 프로세스로 통합해. 시뮬레이션 프로세스라고 명명하고")
  Updates: D-319 의 어댑터 대상(에디터 → 시뮬레이션 프로세스).
  OS 디버거는 중단점에서 프로세스의 모든 스레드를 세우므로 같은 프로세스의 다른 스레드로는 에디터가 서는 것을 막지 못한다. 스크립트만 밖에 두면 엔진 호출마다 프로세스를 건너야 해서,
  시뮬레이션 라이프 사이클 전체(캔버스 사본·시간·물리·스크립트·입력·오디오·게임 화면)를 옮긴다. 에디터는 받은 상태를 자기 캔버스에 비추고 편집은 명령으로 보낸다.
  게임 화면은 사용자 설정으로 별도 창(기본) 또는 ImGui 시뮬레이션 뷰다. 실행 파일·통로·미러 방식은 `[제안]` 이었다. 계획서는 [script-debug-plan.md](./script-debug-plan.md) 로 바뀌었다.

- **D-319. 스크립트 디버거는 재배포용 DbgEng 으로 만든 DAP 어댑터 `source/JBroDebugAdapter` 이고, 스크립트 PDB 는 빌드마다 다른 이름이다.** (2026-10-14,
  사용자: "디버거 어댑터 만들기 진행해줘", 결정 넷 - PDB 잠금은 "빌드마다 다른 PDB 이름", 위치는 "source/JBroDebugAdapter", 확장 연결은 "어댑터만 만들고 넘기기", DLL 은 "리포에 DLL을 넣기")
  Updates: D-299 의 스크립트 빌드 산출물(PDB 이름), D-318 의 디버거 남은 일.
  **PDB:** `JBro.GameScript.targets` 가 `ProgramDatabaseFile` 을 `$(TargetName).<빌드 시각>.pdb` 로 두고, 링크 전에 지울 수 있는 옛 PDB 를 조용히 지운다. 디버거가 PDB 를 쥐고 있으면
  같은 이름으로 다시 쓰다 LNK1201 로 실패하고 링커가 DLL 까지 지웠다(실측). 이름이 링크 명령줄에 들어가 바뀐 것이 없어도 빌드마다 다시 링크한다.
  **DbgEng:** NuGet `Microsoft.Debugging.Platform.DbgEng` 20260319.1511.0 의 `dbgeng`·`dbgcore`·`dbgmodel`·`dbghelp` 를 리포에 둔다. Windows SDK 라이선스의 REDIST 목록
  "Debugging Tools for Windows" 가 이 넷을 프로그램의 일부로 배포하도록 허락한다. 목록에 없는 `msdia140.dll` 은 넣지 않았고 없이 PDB 를 읽는다. `System32` 의 DbgEng 은 dbghelp 를 거절해 쓰지 않는다.
  **어댑터:** 엔진 모듈은 JBroCore(값 타입)만 링크한다. DbgEng 은 한 스레드에서만 부르고, 읽기 스레드는 요청을 큐에 넣는다. 도는 동안 온 요청은 `DebugBreakProcess` 로 몰래 세워 처리한다.
  중단점은 소스 줄로 들고 스크립트 모듈(파일 이름이 `GameScript` 로 시작)이 실릴 때마다 대상을 세우고 `ld` 로 심볼을 읽어 그 모듈에 다시 건다. 변수는 데이터 모델로 읽고 `JBro.natvis` 를 싣는다.
  `DEBUG_PROCESS_DETACH_ON_EXIT` 로 어댑터가 죽어도 에디터를 끝내지 않는다(`DebugSetProcessKillOnExit` 는 듣지 않았다). 라이브러리로 쓸 때는 `DEBUG_ENGOPT_INITIAL_BREAK` 를 켜야 붙는다.
  **고친 것(실측으로 찾음):** 붙을 때의 끼어들기 int 3 이 첫 사용자 멈춤으로 보고됐다, 합성 객체(매개변수 목록)에 `EnumerateRawValues` 를 부르면 dbgmodel 안에서 죽었다, 기호 경로가 비면 심볼을 읽지 않았다,
  `.reload /f` 는 복사본의 모듈 이름을 받지 않았다, 소멸자에서 출력 콜백이 COM 포인터보다 먼저 지워져 죽었다, `Array` 크기가 16 진수로 보였다.
  확장(`jbro-engine` 의 `debuggers` 기여)은 이 결정에 넣지 않았다 - [debug-adapter.md](./debug-adapter.md) 를 보고 확장 담당자가 붙인다.

- **D-318. 스크립트 컴파일러는 MSVC 다. 에디터는 스크립트 툴셋의 컴파일러가 든 설치만 빌드 도구로 보고, 없으면 무엇을 깔지 말하고 받는 곳을 연다.** (2026-10-14,
  사용자: "MSVC를 그러니까 마이크로소프트가 만든 컴파일러를 쓰는 게 좋다고 생각하기는 해", 이어서 감지·안내 → 디버거 실측 순서에 "그 순서대로 진행해 줘")
  Updates: D-299 의 MSBuild 찾기와 빌드 도구가 없을 때의 알림.
  사용자는 "이 엔진 쓰려고 Visual Studio 까지 깔아야 해?" 가 나오지 않기를 바란다. 마이크로소프트 도구를 쓰는 것은 괜찮다. clang-cl(엔진에 실을 수 있으나 C 런타임 라이브러리의
  라이선스가 열려 있다)·llvm-mingw(라이선스 문제는 없으나 엔진을 한 벌 더 빌드해야 한다)와 견준 뒤 MSVC 로 정했다 - 엔진도 MSVC 로 빌드해 스크립트 DLL 과 그대로 맞물린다.
  사용자에게 필요한 것은 IDE 가 아니라 Build Tools for Visual Studio 2026 의 `C++를 사용한 데스크톱 개발` 과 `Windows 11 SDK(10.0.22621.0)` 다
  (`JBro.Common.props` 가 `v145`·`10.0.22621.0` 을 박아 두었고 스크립트 프로젝트가 그것을 가져간다).
  마이크로소프트 C++ 블로그(2022-08-18)는 자기 C++ 코드를 개발하는 데 Build Tools 를 쓰려면 Visual Studio 라이선스가 있어야 한다고 적었다 - 지금의 라이선스 원문은 확인하지 않았다.
  에디터는 `vswhere -all -prerelease -products *` 가 아는 설치마다 MSBuild 가 컴파일러를 찾는 길(`Microsoft.VCToolsVersion.v145.default.txt` → `cl.exe`)을 따라 보고,
  `-requires` 로 거르지 않는다. 툴셋 이름과 SDK 는 `ScriptBuild::ScriptToolset`·`ScriptWindowsSdk` 이고 시험이 `JBro.Common.props` 와 맞춘다.
  SDK 는 미리 재지 않고 MSBuild 의 `MSB8036` 을 받아 알린다. 알림은 닫을 때까지 남고 누르면 받는 곳(`BuildToolsDownloadUrl`)을 브라우저로 연다.
  디버거는 VS Code 의 C++ 디버거가 라이선스상 마이크로소프트 제품 전용이라 DbgEng 을 실측한다(남은 일 표).

- **D-317. JBroScript는 `ref` 하나로 nullable과 빌림을 표기하고, 실행 시 첫 무효 접근을 기록한 뒤 콜백을 중단한다.** (2026-10-14)
  사용자 결정: `?`와 `ref`를 나누지 않으며 값의 원본을 수정하는 `ref`와 nullable 값도 유지한다.
  자동 검사는 `ref`에만 적용한다. 로그 반복은 작성자가 명시한 키로만 묶고 엔진·외부 편집기가 같은 호스트 로그를 본다.
  Updates: D-262의 `?`/빌림 분리와 검사 없는 접근의 편집 오류, D-316의 분석 범위.
  Rejected: 옛 자동 검사의 문장만 건너뛰기(뒤 코드가 기본값으로 계속 실행됨), 타입 표기 `?` 유지,
  메시지·객체의 자동 유사도에 따른 묶기. 두 단계 모두 구현하고 각 단계 뒤 시나리오·아키텍처 검토를 한다.
  현재 구현 범위·검증 상태는 [jbroscript-ref-log-plan.md](./jbroscript-ref-log-plan.md)에 기록한다.

- **D-316. JBroScript의 분석·독립 언어 서버를 공용·2D 범위로 재개한다. C++ 이미터는 유보한다.** (2026-10-14)
  사용자 요청: "Jbroscript용 언어서버 지금 미리 만들어두자. 계획세워", 계획 확인 뒤 "목표대로 진행해".
  Updates: D-263의 타입체커·LSP 중단, D-262의 null 좁히기 해제·서비스 이름표·출력 인자 투영.
  (1) **승인 범위.** 독립 서버만 만든다. 진단·완성·정의/타입 정의·문서/워크스페이스 심볼·호버·인자 도움말·참조·이름 변경·
  의미 토큰·접기·포맷을 포함한다. C++ emitter·에디터/엔진 클라이언트·UI/webview·게임 실행·디버거·멀티클라이언트·3D Framework는 포함하지 않는다.
  (2) **경계.** Compiler의 공용 분석, `JBroScriptApiCatalog2D`의 실제 native 타입 기반 공개 선언 표,
  `JBroScriptLanguageServer`의 LSP, `JBroc`의 stdio·파일 호스트로 나눈다. 표준 JSON-RPC는 통신 경계이고 `.jproject`는 YAML이다.
  프로세스 하나/클라이언트 하나/활성 프로젝트 하나이며 초기화에서 프로젝트·2D·엔진 버전을 확인한다.
  (3) **분석.** D-262 문법과 사용자/엔진 오버로드를 검사한다. 변경 가능한 호출·대입 뒤 null 보장을 보수적으로 지우고,
  `Time`·`Physics` 등 서비스 이름과 출력 반환 투영을 카탈로그로 제공한다. 공용 수학 값의 3D 좌표 사용은 3D Framework 지원과 다르다.
  nullable 런타임 타입과 `!`의 실제 콜백 중단은 이미터 때 정한다.
  (4) **편집.** 저장하지 않은 버퍼와 문서 버전·UTF-16 좌표를 사용한다. 서버는 프로젝트 파일을 쓰지 않고
  사용자 심볼만 버전이 있는 편집으로 이름 변경한다. 포맷은 주석·토큰·BOM·줄바꿈을 보존하는 들여쓰기 변경이다.
  **기각/유보:** 웹뷰와 클라이언트 UI부터 구현하기는 승인 범위 밖이다. 엔진 헤더 문자열 파싱으로 native 시그니처를 복제하는 대신
  실제 타입을 컴파일로 검사하며, 출력 인자를 그대로 언어에 노출하지 않는다. C++ 생성 및 게임 실행의 검증은 서버 시험으로 대체하지 않는다.
  구현 위치·사용 계약·검증·남은 범위는 [jbroscript-language-server-plan.md](./jbroscript-language-server-plan.md)에 있다.
  D-263의 C++ 스크립트 우선 경로와 당시 중단 본문은 이력으로 남긴다.

- **D-315. 한국어 우선은 Code-OSS 본체·내장 UI도 포함하고, 폴더 아이콘은 실제 트리 표시까지 확인한다.** (2026-10-14)
  반복된 내장 UI 영어 표시 지적과 폴더 아이콘 누락의 후속 기록이다. Updates: D-312의 한국어 우선 적용 범위, D-314의 워크스페이스 표시 확인 범위.
  JBro 메뉴만 번역한 결과를 편집기 한국어 제공 완료로 판단하지 않는다. 본체·내장 UI도 번역 파일·영어 폴백과 함께 제공하고 실제 화면에서 확인한다.
  폴더 SVG가 존재하는 것만으로 아이콘 표시를 완료로 판단하지 않는다. 루트·하위 폴더와 열린/닫힌 역할을 실제 트리에서 확인한다.
  고정 Microsoft 한국어 팩 95개·개발 대응표 22,422개·MDI 7.4.47 폴더 SVG는 이번 구현 선택이며 [계획 §14](./script-editor-integration-plan.md#14-2026-10-14-후속--본체-한국어폴더-아이콘)에 출처·검증을 기록한다.
  설치본·전 화면 완전 한국어·실제 Git 인증은 아직 확인하지 않았다. 과거 영어 미완료 기록은 당시 이력으로 보존한다.

- **D-314. 메뉴와 함께 왼쪽 워크스페이스만 먼저 제공하고 코드 에디터를 JBroEngine 테마에 맞춘다.** (2026-10-14)
  사용자 요청: "메뉴 하고 좌측사이드바에 워크스페이스만 일단 넣어서 띄워줘", 코드 에디터를 JBroEngine 테마에 맞추고 색상 공용 구조 또는 더 나은 구조를 채택한다. 이어 진행을 승인했다.
  Updates: D-313의 최초 메뉴만 구현하는 범위. 이번 추가는 워크스페이스 사이드바와 테마이며 자유 도킹·드래그드롭 위젯·로딩 UI는 계속 후속이다.
  초기 워크스페이스만 표시·테마 정합 목표는 사용자 결정이다. native TreeView의 읽기 전용 탐색·파일 열기, Node 생성기의 `EditorTheme.h` 상수 읽기와
  native ThemeService/CSS 변수 사용은 [계획 §13](./script-editor-integration-plan.md#13-2026-10-14-추가-계획--워크스페이스사이드바테마)의 구현 판단이다.
  엔진 C++ 팔레트는 수정하지 않는다. 코드 문법 색은 별도 이름 붙은 토큰 파일에 두고 엔진 UI 의미별 상태색과 구분한다.
  실제 계정 인증 유보와 기존 native 명령·신뢰·사용자 설정 계약은 유지한다. 최종 화면의 메뉴·워크스페이스·테마 확인은 계획 §12.5·§13.4에 기록하며, 초기 Explorer 전환과 전체 UI 한국어는 미완료다.

- **D-313. 스크립트 편집기는 메뉴를 먼저 구현하고, 반복되는 UI 동작은 공통 UI 프레임워크를 사용한다.** (2026-10-14)
  사용자 지시: "일단 메뉴만 우선 구현해봐", 메뉴·드래그드롭 위젯·로딩 UI 등은 공통 재사용 가능한 UI 프레임워크로 만들고 같이 사용한다.
  Updates: D-311의 상단 직접 버튼 구현 방식. 기존 `supportsSubmenus: false`는 하위 메뉴 기여를 막았으며, 직접 버튼 검증 통과를 메뉴 완료로 판단한 것은 교정한다.
  **이번에는 메뉴만 구현한다.** 자유 도킹·드래그드롭 위젯·로딩 UI 구현은 후속 범위이며, 공통화 방향의 확인을 지금 모든 UI를 구현하라는 승인으로 확대하지 않는다.
  공통 계층은 **ScriptEditorNativeUI**이며 엔진 C++·ImGui `JBroWidget`과 별개다. Titlebar·제품별 화면이 재사용할 UI 동작을 각자 구현하지 않는 방향은 사용자 결정이다.
  `workbench/browser/jbroUi`·`JBroMenuBar`·확장 하위 메뉴 기여의 파일·API 구성은 [계획 §12](./script-editor-integration-plan.md#12-2026-10-14-후속-계획--메뉴-우선공통-ui-구조)의 구현 판단이다.
  화면 글자는 번역키와 한국어·영어 파일을 사용하며 공통 UI는 번역된 문구를 받아 그린다. D-312의 한국어 우선과 기존 인증·신뢰·설정 경계는 유지한다.

- **D-312. JBro 화면 작업은 한국어를 우선하고, 개발 실행의 JBroEngine manifest 기본 문구를 한국어로 제공한다.** (2026-10-14)
  사용자 지시: "그리고 한국어를 우선적으로 작업해". 한국어 우선은 사용자 결정이며 파일 구성은 실행 소스 확인에 따른 구현 판단이다.
  Updates: D-87·ide-plan §5.5의 영어 manifest 기본 문구 방식을 `jbro-engine`의 개발 실행 표시 범위에서 한정해 대체한다.
  현재 upstream 개발 모드는 locale을 무시하고 manifest 기본 문구를 읽으므로 `package.nls.json`을 한국어로 바꿨다.
  영어 문구는 `package.nls.en.json`, 한국어 번역은 `package.nls.ko.json`에 보존한다. 소스의 한국어 문자열 하드코딩이나 기존 `.jscript` 확장 변경으로 확대하지 않는다.
  도구막대의 한국어 표시와 번역 검사 통과는 [계획 §10.6·§11](./script-editor-integration-plan.md#11-2026-10-14-후속--한국어-우선-작업)에 기록한다.
  계정 runtime 상태·Code-OSS 내부 패널은 개발 실행에서 영어로 남아 있으며, 전체 한국어·설치본 언어 전환 완료로 세지 않는다.

- **D-311. 스크립트 편집기의 기본 Activity Bar·메뉴를 치우고 프로젝트·Git·빌드·실행·오류/로그 항목을 기본으로 드러낸다.** (2026-10-14)
  사용자 요청: 첨부한 Activity Bar와 File/Edit/... 메뉴를 치워 원하는 항목만 배치한다. 항상 보여야 하는 항목 질문에 `프로젝트·Git·빌드·실행·오류/로그`를 선택했다.
  Updates: D-102의 기본 레이아웃 유지·0004 항목 미정, [ide-plan.md](./ide-plan.md) §5.2·§7, [script-editor-integration-plan.md](./script-editor-integration-plan.md) §5.1의 미확정 배치안.
  **2026-10-14부터 위 화면 작업에 기존 기본 레이아웃 유지 방침을 적용하지 않는다.** 옛 설명은 이력으로 보존한다.
  다섯 항목 선택과 기존 Activity Bar·메뉴 숨김은 사용자 결정이다. 네이티브 제목줄의 상단 도구막대·기존 패널 재사용·연결 명령·개별 숨김 설정은
  코사원의 구현 판단으로 [계획 §10](./script-editor-integration-plan.md#10-2026-10-14-후속-계획--기본-화면-변경)에 구분해서 기록한다.
  본체는 메뉴를 놓는 자리, JBro 기능·명령·화면 글자는 내장 확장이 제공한다는 기존 경계는 유지한다.
  이번 화면 변경은 엔진 전용 빌드·실행 태스크 자동 생성, C++ 언어 서비스·디버거, 실제 계정 인증이나 설치본 완료를 뜻하지 않는다.

- **D-310. 이번에 제작할 JBro Script Editor는 C++ 스크립트용이며, 코사원은 JBroEngine 확장·Git 등 도구 연동·Code-OSS 전체 레이아웃을 맡는다.** (2026-10-13)
  사용자 확인: "C++ 스크립트용", "너는 JBroEngine의 확장이나 Git 등 도구와 Code-OSS의 전반적인 레이아웃을 담당할거야."
  Updates: D-87의 `.jscript` 전용·C++ 편집 지원 제외 범위, D-263의 C++ 스크립트 우선 지원에 따른 편집기 대상.
  **2026-10-13부터 이번 편집기 작업에 D-87의 `.jscript` 전용 제한을 적용하지 않는다.** D-87·[ide-plan.md](./ide-plan.md)는 당시 결정과 구현 이력으로 보존하며,
  기존 `.jscript` 문법 확장·자산을 지우거나 새 C++용 자산으로 바꾸라는 결정은 아니다. `.jscript` 언어 서비스의 `jbroc --lsp` 계획은 당시 대상으로 남고,
  C++용 편집기 제작의 선행 조건으로 삼지 않는다. C++ 언어 서비스·디버거의 선택과 담당은 이 결정으로 확정하지 않는다.
  **Code-OSS 기반, JBro 기능의 내장 확장 구현, 코어 패치의 제품 모양 한정, 확장 마켓플레이스 미연결 정책은 그대로다.** D-102·D-261의 나머지 결정도 바꾸지 않는다.
  사용자는 "현재 상태랑 남은 일을 확인하고 작업 계획부터" 요청했다. 조사와 단계 계획은 [script-editor-integration-plan.md](./script-editor-integration-plan.md)에 두며,
  그 문서의 제안 메뉴·확장 구조·인증 정책은 사용자 확정 사항으로 취급하지 않는다.

- **D-309. 해석된 핸들은 인스펙터에 없고, 스위치에 매인 필드는 스위치가 켜졌을 때만 보이며, 목록은 줄 전체를 쓰고 좁으면 번호를 뺀다.** (2026-10-07,
  사용자 지시: "AudioSource 인스펙터 정리부터 해 / 특히 내부 값이랑 audioEffectIds리스트는 그 동일위젯API를 사용할텐데, 폭이 좁으면 원소 번호는 생략하게 해줘. /
  그 외에 해야할 거 해. / 이펙터는 좀 예쁘게 만들었으면 좋겠네")
  Updates: D-89(목록을 끊는 것은 구조체 원소의 목록만이었다), D-296(`Hidden`), D-306(사운드 이펙트 창의 모양).
  **까닭.** 1024 창의 인스펙터에서 `audioEffectIds` 원소 칸이 8 픽셀쯤이었다(스크린숏으로 쟀다) - 값 칸 안의 목록이 손잡이·번호·지우기 단추에 폭을 먼저 썼다.
  `clip` 은 `index`·`generation` 두 줄로 펼쳐졌고, `spatial` 이 꺼진 소스에도 거리 다섯 줄이 보였다. 기존 엔진의 `AudioPlayer` 는 핸들 필드가 없었고(런타임 값은
  `CAudioSystem` 에 있었다), 거리는 임포터 창에서만 `Is3D` 를 켰을 때 보였다(`AudioImporterWindow.cpp:43`).
  (1) **해석된 핸들은 `Hidden()` 이다** - 고르는 칸은 `xxxId` 이고 핸들은 해석 패스의 결과다. 같은 꼴인 `SpriteRenderer2D.sprite`·`material`, `Text2D.font`,
  `Text3D.font`, `MeshRenderer3D.mesh`·`material` 도 같이 숨겼다.
  (2) **새 어트리뷰트 `VisibleWhen("bool 필드")`** - 같은 타입의 `Bool` 필드가 거짓이면 인스펙터가 줄을 두지 않는다. 저장과 값은 그대로다(끄고 켜도 값이 남는다).
  이름이 없거나 `Bool` 이 아니면 줄을 남긴다 - 오타가 필드를 숨기지 않게. 타입은 서술자 주소가 아니라 이름으로 견준다(스크립트 DLL 의 표). `PropertyEditInfo` 가
  40 에서 48 바이트가 됐다(DLL 경계 단언을 고쳤다). 기각: 인스펙터에 `AudioSource` 이름으로 고정한 분기(앵커처럼) - 한 자리에만 생기고 다른 컴포넌트가 쓸 수 없다.
  (3) **목록 필드는 모두 표를 끊고 줄 전체를 쓴다**(D-89 를 넓힘). **목록 위젯은 원소 칸이 글자 여덟 자보다 좁아지면 번호를 뺀다** - 번호는 차례를 알리는 덤이고
  차례는 줄의 위아래가 여전히 말한다.
  (4) **사운드 이펙트 창**: 종류는 칩(`Widget::ChoiceChips`), 종류의 한 줄 설명, 응답 그래프(`Widget::Graph`), 단위와 로그 눈금이 붙은 슬라이더(`AudioEffectParam::format`·
  `logarithmic` - 이름·범위와 같은 표 한 곳), `되돌리기`·`바이패스`·`출력` 미터. **그래프는 DSP 와 같은 식으로 잰다**(`JBro/Audio/AudioEffectResponse.h`) -
  보이스 사슬에 사인을 넣어 잰 크기와 0.21 dB 안에서 맞는다(오디오 계획 §3-16). 종류 이름과 파라미터 이름은 파일의 값이라 번역하지 않는다.
  **같이 지운 것.** D-307 이 메뉴에서 뺀 항목의 번역 키 다섯(`hierarchy.draw_order`, `inspector.move_up`·`move_down`·`move_top`·`move_bottom`)이 남아
  main 의 전체 시험이 로컬라이징 ③ 에서 멈춰 있었다. 키를 지우고, 그 키로 "메뉴에 없다" 를 보던 시험 셋은 옛 영어·한국어 이름을 글자로 적어 본다.
- **D-308. 사용자에게 스크립트는 컴포넌트다 - 추가 버튼은 하나이고 `+` 는 버튼 안에 선다.** (2026-10-07, 사용자 지시: "컴포넌트 스크립트 구분한다는게 말이 그렇지 엔진 내부에서만 구분하는거고 유저는 몰라야해. 컴포넌트 추가 버튼이랑 스크립트 추가 나누지 말고, 유니티처럼 합쳐 그리고 앞에 +도 왜 버튼 안에 안두는거야")
  Updates: D-302(에디터의 `스크립트 추가` 를 따로 두던 것), D-278(`+` 를 고르기 칸 앞에 두던 것).
  (1) `BuildAddComponentList` 가 빌트인 갈래들 뒤 마지막 `스크립트` 갈래(`component_category.Scripts`)에 스크립트 DLL 이 등록한 것을 이름 순으로 담는다 - 유니티의 Scripts 갈래와
  같은 자리다. `BuildAddScriptList`·인스펙터의 `##AddScript`·오브젝트 메뉴의 `스크립트 추가` 하위 메뉴는 없앴다. 붙이는 길은 그대로 `AddComponent`(이름으로 어느 목록인지 안다, D-302).
  (2) 인스펙터는 컴포넌트 뒤에 스크립트를 같은 모양으로 잇고(사이의 구분선을 뺐다) 맨 아래에 `컴포넌트 추가` 하나를 둔다.
  (3) `+` 는 버튼 안이다 - `FilterCombo::Icon` 이 트리거 안을 손수 그린다(`ImGuiComboFlags_CustomPreview`: 아이콘, 그다음 글). 기존 엔진도 `+ 컴포넌트 추가` 한 줄이었다.
  (4) 컴포넌트 메뉴의 글자도 가르지 않는다 - 스크립트도 `컴포넌트 복사`·`컴포넌트 붙여넣기`·`컴포넌트 제거` 다. 키 `inspector.add_script`·`no_script_types`·`copy_script`·
  `paste_script`·`remove_script` 는 지웠다. 모르는 스크립트의 안내("이 스크립트를 찾을 수 없습니다")는 남겼다 - 유니티도 그 자리에서 스크립트라고 말한다.
  시험: `TestOneAddComponentButtonOffersScriptsToo`(버튼 하나·`##AddScript` 없음·목록에서 스크립트 이름을 쳐 Enter 로 붙이면 오브젝트의 스크립트 목록에 붙는다),
  `TestAScriptIsAddedRemovedAndRestoredLikeAnyComponent` 의 목록 절(스크립트가 마지막 `Scripts` 갈래에 있다). 스크린숏 `add_component_button`·`add_component_list_script`·
  `add_component_script_attached` 로 버튼 안의 `+`, `스크립트` 갈래, 붙은 스크립트가 컴포넌트 모양인 것을 봤다.
  (5) **검색 목록이 버튼보다 왼쪽에서 열리던 것.** 목록 창은 최소 폭만 걸려 있어 세로 스크롤바가 서면 그만큼 넓어졌고, 오른쪽 끝에 붙은 인스펙터에서는 화면을 넘어
  ImGui 가 창을 왼쪽으로 밀었다(스크린숏에서 8 픽셀, 사용자가 찾았다 - 처음 스크린숏을 보고도 놓쳤다). `FilterCombo` 가 목록 폭을 "트리거 왼쪽 끝부터 화면 오른쪽 끝까지" 를
  넘지 않게 하고 폭을 고정한다(스크롤바는 그 안에 선다). 긴 이름은 잘린다. 스크린숏 `add_component_list` 에서 트리거와 목록의 왼쪽 끝이 같은 픽셀(1036)인 것을 쟀다.

- **D-307. 컴포넌트 메뉴에서 `사용` 과 자리 옮기기를 빼고, 그리는 차례는 `SpriteRenderer2D` 의 메뉴로 옮긴다.** (2026-10-07, 처음에 D-305 로 적었다가 audio 브랜치의 D-305 와 겹쳐 옮겼다. 사용자 지시: "컴포넌트 우클릭 메뉴에 이거 빼고, 순서 메뉴를 스프라이트 렌더러로 이동. 순서-> 이 메뉴 따로 만들지 말고")
  Updates: D-298(컴포넌트 메뉴 한 벌), D-296(그리는 차례의 메뉴 자리).
  (1) `DrawComponentMenuItems` 는 복사·붙여넣기·값 붙여넣기·그 타입에 더한 항목·제거다. `사용` 은 인스펙터 칸이고 자리는 머리를 끌어 바꾼다(D-294).
  (2) 그리는 차례 행동 넷(`object.bring_forward`·`bring_to_front`·`send_backward`·`send_to_back`)은 `EditorActionMenu::Component` 와 `SpriteRenderer2D` 의
  타입 id 로 오른다 - 인스펙터 머리 메뉴와 오브젝트 메뉴의 `SpriteRenderer2D` 하위 메뉴에 하위 메뉴 없이 넷이 바로 선다. 오브젝트 메뉴의 `순서` 하위 메뉴는 없앴다.
  단축키(Ctrl+] 등)는 그대로다. 컴포넌트 메뉴에서 부르면 대상은 그 컴포넌트의 주인이다(`Target` 이 `context.component.objectId` 를 푼다).
  시험: `TestTheComponentMenuHasNoEnableOrMoveItems`(옛 `TestMovingAComponentFromItsHeaderMenuCanBeUndone`), 그리는 차례 시험의 메뉴 절(오브젝트 메뉴에 `순서` 가 없고
  `SpriteRenderer2D` 하위 메뉴에 `맨 앞으로 가져오기` 가 바로 있다), 포인트 편집 시험의 공용 항목 절(복사는 있고 자리 옮기기는 없다).
  **구분선.** 처음 옮긴 뒤 그리는 차례 넷 사이마다 구분선이 섰다 - `ComponentMenuTable::DrawItems` 가 등록자(`owner`)가 바뀔 때마다 그었는데, 행동 표는
  행동마다 표지를 달리 올린다(같은 타입에 같은 그리기 함수로 여럿을 올려도 겹친 것으로 보지 않게). 지금까지 그 길의 항목이 콜라이더의 "포인트 편집" 하나라
  드러나지 않았다. 이제 **등록자가 바뀌어도 그리는 함수가 같으면 긋지 않는다** - 한 길(행동 표)에서 온 항목은 붙고, 다른 도구의 훅과는 여전히 갈리며,
  한 도구가 함수 둘을 올린 것도 붙은 채다(그 계약은 `TestASeparatorGoesWhereTheOwnerChanges` 가 본다). 처음에는 함수만 보게 바꿨다가 그 시험이 깨져 둘 다 보게 했다. 메뉴를 옮긴 뒤 열어 보지 않고
  보고해 사용자가 찾았다. 시험 스크린숏 `sprite_draw_order_menu` 로 구분선이 묶음 앞과 제거 앞 둘뿐인 것을 봤다.

- **D-306. 소스마다 이펙트 사슬을 건다 - 이펙트는 `.jfx` 에셋이고 `AudioSource.audioEffectIds` 의 차례가 사슬의 차례다. 버스 사슬은 그대로다.**
  (2026-10-07, [audio-plan.md](./audio-plan.md) §3-15, 사용자 확인: 기존 `.jfx`·이펙트 편집 창을 "소스마다 이펙트 사슬로") Updates: D-202(`.jfx` 기각과
  "보이스마다 사슬" 기각), D-203 (5)(보이스 단위는 필터 두 칸뿐). **섰다**(§3-15 결과). 처음에는 D-304, 이어 D-305 로 적었다(커밋 `7a3db48c` 의 메시지) -
  main 의 D-303·D-304 와 겹쳐 옮겼다.
  (1) 에셋 `AudioEffect`(`.jfx`)는 기존 형식 그대로 `Effect: { Kind, Parameters }` YAML 이다. 값은 `AudioEffectSettings`(종류 + `Float` 여섯 칸)이고 종류마다
  파라미터 이름·기본값·범위 표가 `JBroAssetTypes` 한 곳에 있다 - 기존의 `map<string,float>` 와 에디터 쪽 표가 따로 놀던 것(키는 있는데 소리에 안 닿음)을 막는다.
  (2) 믹서는 버스 이펙트 노드의 DSP 를 단계 하나(`EffectDsp`)로 떼고, 보이스 사슬 노드가 그 단계를 최대 넷 차례로 돈다. 사슬 노드는 초기화 때 정한 수만큼
  있고 버퍼는 단계를 처음 쓸 때 메인 스레드가 잡는다. D-202 가 든 비용(보이스 수만큼 DSP)은 사슬을 건 보이스만 낸다.
  (3) 해석 패스는 `xxxIds`(`Array<AssetId>`)·`xxxs`(`Array<AssetHandle>`) 짝도 푼다. 인스펙터는 그 목록의 원소를 `xxxId` 의 에셋 드롭다운으로 그린다.
  (4) 에디터는 `.jfx` 마다 `사운드 이펙트` 창(뿌리 도크, 비고유 패널)을 연다 - 종류·파라미터·적용·디스크에서 다시 읽기·시험 소리 미리 듣기. 고치는 것은 창의 초안이고
  적용할 때 파일에 써서 에셋을 제자리에서 다시 읽는다(프로젝트 설정과 같은 모양, 커맨드가 아니다). 기존의 일곱 종류에 버스 사슬의 EQ·코러스·피치 시프트를 더했다.

- **D-305. 오디오를 기존 엔진과 맞춘다 - 오디오 가져오기, 미리 듣기 스펙트럼과 초, 사라질 버스 알림, 리스너·프로젝트 Master 음량, 스크립트 조회.**
  (2026-10-07, [audio-plan.md](./audio-plan.md) §3-14, 사용자 지시: "오디오 기존엔진더 참고해서 완젼히 이식 … 일단 전부 이식. 리팩토링은 그 이후. 에디터까지 전부")
  처음에는 D-303 으로 적었다(커밋 `4f9a06ff` 의 메시지) - main 의 D-303(캔버스 뷰의 카메라 영역)과 겹쳐 D-304 로, 다시 main 의 D-304 와 겹쳐 D-305 로 옮겼다.
  **섰다**(§3-14 결과). 기존에서 실제로 소리·화면에 닿던 것만 옮긴다 - 스텁이던 임포트 기본값·`PlayAt`·마커·차폐는 옮기지 않는다. 기존 오디오 임포터 창은 두지 않고
  지금의 `가져오기...` 가 오디오를 받는다(사용자 선택, 2026-10-07). 스크립트의 즉석 버스(`CreateBus`)는 두지 않는다 - 버스의 원천은 프로젝트 목록이다(D-197 §2.6).
  믹서의 `SetMasterVolume` 은 엔진 전체 음량이 아니라 Master 버스의 이득이다 - 에디터 미리 듣기는 Master 와 따로 들린다(§2.9). 게임 전체 음량(`.jproject` 의
  `AudioMasterVolume`, 스크립트 `SetMasterVolume`)과 리스너 컴포넌트의 `volume` 이 곱해져 거기에 걸린다.

- **D-304. 인스펙터에는 고른 컴포넌트가 하나 있다 - 그 컴포넌트의 영역을 누르면 고르고, 캔버스 뷰의 컴포넌트 손잡이는 고른 컴포넌트만 따른다.** (2026-10-07, 사용자 지적: "멀티컴포넌트 하면 하나밖에 적용이 안되잔아", "기존 엔진은 컴포넌트 선택이 있었는데 이거 왜 사라졌냐?", "카메라도 원래 선택하면 카메라 영역 프리뷰가 나왔는데 그것도 사라지고", 고른 것: 카메라 프리뷰 "뷰포트 인디케이터". 고르는 방법은 사용자 정정: "다시 돌리고, 해당 컴포넌트 영역을 클릭하면으로 바꿔")
  Updates: D-220(포인트 편집의 "고른 콜라이더" 는 인스펙터의 고른 칸), D-290(위젯 서식 글자).
  **기존 엔진.** `InspectorTool` 은 오브젝트 머리 아래를 `##InspectorList`(왼쪽 목록)와 `##InspectorContent`(오른쪽, 고른 탭 하나)로 나누었고, 고른 탭의 타입
  (`GetActiveComponentTypeName`)을 캔버스 뷰가 읽어 Light2D 탭이면 라이트 기즈모, 콜라이더 탭이면 그 콜라이더의 포인트, Camera2D 탭이면 오른아래의 뷰포트 인디케이터를
  그렸다. 탭 번호는 오브젝트를 바꿔도 남고 범위를 넘으면 0 이었다. 우리 쪽은 "고른 컴포넌트" 가 없어 캔버스 뷰가 늘 그 타입의 첫째(`FindComponentRaw`)를 고쳤고,
  한 오브젝트의 둘째 Light2D 는 캔버스 뷰에서 고칠 수 없었다.
  **모양.** 처음에는 기존 엔진처럼 목록과 내용으로 나눴다가(같은 날 커밋 `26f39ffa`) 사용자가 되돌렸다 - 컴포넌트는 지금처럼 접기 머리로 쌓아 보이고,
  **그 컴포넌트의 영역(머리부터 마지막 필드까지)을 누르면 고른다**. 왼쪽·오른쪽 단추 어느 쪽이든 되고, 필드 값을 고치려고 눌러도 같이 골라진다.
  고른 것은 **머리만** 도킹의 고른 탭처럼 칠한다 - 고른 탭 색(`TabTop`)으로 한 단 밝히고 위 끝에 강조색 선(`TabSelectedOverline` 과 같은 자리)을 긋는다
  (`CollapsingSection` 의 `focused`). 처음에는 영역 전체에 테두리를 둘렀는데 사용자가 밉다고 했다("ImGui 도킹 탭 포커스 처리 보면 알잖아") - 화면에 이미 있는
  "이것이 지금 것" 표시를 그대로 쓴다. 시험 스크린숏 `inspector_chosen_light` 로 머리 색과 선을 봤다.
  **지금.** (1) 고른 칸은 에디터가 든다 - `SetInspectedSlot(kind, slot)`·`GetInspectedAttached()`·`InspectAttached(object, attached)`. 기존 엔진처럼 목록과 칸 번호라
  오브젝트를 바꿔도 같은 칸이고 없으면 첫 컴포넌트로 간다. (2) 캔버스 뷰: 라이트 손잡이(`FindLightTarget`)와 폴리곤 포인트(`FindPolygonTarget`)는 고른 컴포넌트가 그 타입일 때만
  서고 그 인스턴스를 고친다. 우클릭 "포인트 편집" 은 그 콜라이더를 고른다(`m_pointTarget` 은 없앴다). 도구 막대의 콜라이더 편집을 켤 때 고른 것이 폴리곤이 아니면 첫 폴리곤
  콜라이더를 고른다(`InspectFirstPolygon`). Camera2D 를 고르면 오른아래에 뷰포트 인디케이터(폭 160, 프로젝트 해상도 비율, 값은 기존 엔진 그대로)가 선다 - 캔버스 뷰포트가 없어
  초록 사각형은 늘 상자를 채운다.
  **같이 고친 것 - 가변 인자의 엔진 값 타입.** 스크린숏의 캔버스 뷰 글자 `-9255960…` 는 `Float` 를 `snprintf` 의 `%f` 에 넘긴 것이었다(D-290 의 변환이 놓친 자리).
  전수 조사로 `Float` 가 서식 함수로 바로 가는 곳 5(캔버스 뷰 카메라 글자 둘·통계 패널 둘·`Log` 의 `Bool` 변환이 `Int32` 객체를 내던 것), `Int32`/`UInt32` 가 가는 곳 18 을 찾았다.
  `Widget::TextF`·`HintTextF`·`SeverityTextF` 를 `Log::Write` 처럼 인자를 원시 값으로 내리는 템플릿으로 바꿔(속은 `*Formatted`) 위젯 쪽을 한 번에 막고, `std::snprintf` 자리
  일곱(캔버스 뷰 둘·에디터 셋·가이드 행동 하나·빌드 결과 하나)은 `.Get()` 으로 넘긴다. `Log` 의 `Bool` 은 `int` 로 내린다.
  **시험.** `SelectInspectorComponent`(머리 바로 아래 라벨 칸을 눌러 고르고 고른 칸을 확인). `TestTheCanvasViewDragsLightHandles` 에 트랜스폼을 고른 동안 라이트 손잡이가 없음과,
  라이트 둘 중 둘째를 고르면 둘째의 반지름이 끌리고 첫째는 그대로임을 더했다. `TestEditPointsFromTheMenuEditsThatCollider` 는 "잊으면 첫 폴리곤으로 돌아간다" 에서
  "고른 칸을 따른다(꺼지거나 폴리곤이 아니면 점이 없고 다른 것으로 넘어가지 않는다)" 로 바뀌었다. 실제 에디터 창에서 화면으로 재지는 않았다.

- **D-303. 캔버스 뷰는 켜진 `Camera2D` 마다 게임에서 담는 영역을 늘 그리고, 고른 오브젝트마다 원점(피벗)을 표시한다.** (2026-10-07, 사용자 지적: "카메라 영역은 왜 안나오는거냐? 아 왜이렇게 기존 엔진을 안따르지?")
  Updates: D-298(카메라 표시는 아이콘만 있었다).
  기존 엔진은 `CanvasDebugDraw::Submit`(`Engine/GameFramework/Debug/CanvasDebugDrawSystem.cpp`)이 캔버스 뷰마다 켜진 카메라(오브젝트 활성·컴포넌트 사용) 모두에
  노란 사각형(255, 220, 50, 220, 두께 1.5)과 가운데 십자(긴 변의 5%)를 그렸다. 크기는 프로젝트 해상도의 가로세로비 × `OrthographicSize` 에 오브젝트의 회전·크기를 얹었다.
  우리 쪽 D-298 은 카메라를 아이콘으로만 보였고, 그 카메라가 무엇을 담는지는 시뮬레이션 뷰를 켜야 알 수 있었다.
  **지금:** `CanvasViewPanel::DrawCameraAreas` 가 월드 보기에서 고르지 않아도 늘 그린다(색·두께·십자는 기존 엔진 값). 크기는 렌더러와 같은 함수 `ComputeCameraView2D` 에서 오고,
  새 함수 `ComputeCameraWorldArea2D`(`CameraView2D.h`)가 카메라 오브젝트의 월드 행렬을 얹어 네 귀퉁이를 낸다 - 그래서 `PixelPerfect`(기준 해상도 / PPU)도 맞는다.
  가로세로비는 프로젝트 해상도다(기존 엔진과 같다). 시뮬레이션 뷰 패널 크기를 따르면 패널을 늘일 때마다 사각형이 흔들린다. `PixelPerfect` 의 원본 1 픽셀 맞춤은 그리지 않는다(반 칸보다 작다).
  꺼진 카메라는 그리지 않는다(게임이 고르지 않는다 - 기존 엔진도 그랬다).
  **같이 맞댄 것.** 기존 `CanvasViewTool.cpp` 의 그리기 단계를 하나씩 대 봤다. 격자 눈금 글자·유닛/픽셀 전환·기즈모 모드 줄·콜라이더·상자 선택·글자 오버레이·라이트 기즈모는 있다.
  **고른 것의 원점 표시(Layer 2.7)가 없어 같이 넣었다** - `DrawPivotMarkers`, 고른 오브젝트마다 원점에 빨간 원 둘(5·3)과 흰 십자, 1 픽셀 그림자(값은 기존 엔진 그대로).
  카메라 뷰포트 인디케이터(인스펙터의 Camera2D 탭이 열렸을 때 오른아래에 뷰포트 자리를 보이는 작은 상자)는 옮기지 않았다 - 우리에게는 캔버스 뷰포트가 없다(카메라 하나가 화면 전체다).
  시험: `TestTheCameraAreaFollowsTheCameraObject`(돌리고 키운 카메라 오브젝트의 귀퉁이, `PixelPerfect` 의 크기, 그릴 수 없는 카메라는 영역이 없음).
  실제 에디터 창에서 그려진 것을 화면으로 재지는 않았다 - 그리기는 ImGui 그리기 목록이라 시험이 픽셀을 보지 않는다.

- **D-302. 스크립트가 보는 참조는 `JBro::Handle` 의 핸들이고, 이름은 엔진 타입과 같다. 빌트인 컴포넌트도 핸들이며, 스크립트는 컴포넌트가 아니다.** (2026-09-29, 사용자 지시: "빌트인 컴포넌트도 핸들화시키고, 컴포넌트와 스크립트를 분리한다", "Transform2D라는 이름이 핸들이어야해 … 핸들타입->타입id->확인->있으면 핸들 반환", "스크립트는 GameObjectHandle이 아니라 GameObject를 써야하는데?", "캔버스 마이그레이션 지원 안해도 됨", "네임스페이스도 Object로 해. 그리고 핸들도 JBro::Handle::인데 … using namespace JBro::Handle 이거도 추가해") **네 단계가 모두 섰다.**
  Updates: D-5, D-42, D-44, D-45, D-48, D-233, D-264, D-300, D-301, cpp-script-plan §3.6, ProjectRule §5·§6.
  (1) **핸들은 `JBro::Handle` 에 있고 엔진 타입과 이름이 같다.** `Handle::GameObject`(16B, 지금의 `GameObjectHandle`), `Handle::Transform2D`·`Handle::SpriteRenderer2D` 같은
  빌트인 컴포넌트마다 하나(24B, 저장부는 `InstanceRef`). 게임 스크립트 프렐류드는 `using namespace JBro;` 와 **`using namespace JBro::Handle;`** 을 연다 -
  스크립트에서 `GameObject`·`Transform2D` 라고 쓰면 핸들이다. D-5 의 `GameObjectHandle` 이라는 이름은 없어진다(문서와 코드가 D-5 부터 그 이름이었다).
  (2) **엔진 타입은 네임스페이스로 물러난다.** 오브젝트 클래스는 `JBro::Object::GameObject`, 컴포넌트 데이터 클래스는 지금 그대로 `JBro::Component::Transform2D` 다.
  프렐류드는 `Object`·`Component` 를 열지 않으므로 이름이 겹치지 않는다. 컴포넌트 데이터 헤더도 `GameObject.h` 처럼 스크립트 대상 빌드에서 `#error` 로 막는다 -
  정규화해 써도 스크립트는 데이터 클래스에 닿지 못한다(음성 컴파일 시험으로 확인한다).
  (3) **`GetComponent<T>` 의 `T` 는 핸들 타입이다.** 핸들의 `StaticTypeName()` 은 데이터 클래스와 같은 글자(`"Component::Transform2D"`)라 타입 id 가 같다 -
  핸들 타입 → 타입 id → 오브젝트의 컴포넌트 목록에서 확인 → 있으면 {오브젝트 번호, 컴포넌트 번호, 캐시} 를 채운 핸들, 없으면 빈 핸들. 캔버스 파일의 타입 이름·레지스트리·에디터는 바뀌지 않는다.
  (4) **빌트인 핸들의 멤버는 안전 멤버다.** 무효면 로그를 남기고 아무것도 하지 않으며, 값을 돌려주는 멤버는 로그를 남기고 기본값을 돌려준다(`GameObject::IsActive` 와 같다).
  `operator->` 와 생 포인터를 내주는 길은 없다. 1 차 멤버는 지금 공개 필드와 접근자를 getter/setter 로 옮긴 것이고, **월드 캐시는 getter 만 둔다** - 3.6 의 `ReadOnly` 항목이 이것으로 닫힌다.
  서비스 인자(`AudioService` 의 `Ref<Component::AudioSource>` 등)도 핸들로 바꾼다. 저장되는 필드(`JBRO_FIELD(Camera2D, target)`)는 `InstanceRef` 모양 그대로 저장·복원된다.
  (5) **`Ref<T>` 는 스크립트 전용이다.** 사용자 타입의 메서드를 불러야 하므로 지금처럼 `Get()`·`operator->` 로 포인터를 준다. 스크립트별 핸들을 코드 생성으로 만들지 않는다(D-6 그대로).
  (6) **컴포넌트와 스크립트를 가른다.** `GameScriptBase` 는 `ComponentBase` 를 상속하지 않고 자기 소유자·번호·켜짐을 든다. 오브젝트는 빌트인 목록(`m_components`)과 스크립트 목록(`m_scripts`)을 따로 든다.
  **스크립트 실행 순서는 스크립트 목록의 차례다**(D-45 를 바꾼다 - 빌트인 자리를 옮겨도 스크립트 순서가 바뀌지 않는다). 캔버스 파일은 오브젝트마다 `Components:` 와 `Scripts:` 를 따로 적고,
  모르는 컴포넌트 보관(D-264)과 핫 리로드의 글자 뜨기(D-300)는 스크립트 쪽에만 남는다. 에디터 인스펙터는 두 묶음을 나눠 보이고 추가 메뉴도 "컴포넌트 추가"·"스크립트 추가" 로 나눈다.
  `GameScriptBase` 의 가상 함수 표는 DLL ABI 라(D-48) 컨텍스트 판번호를 올리고 옛 DLL 은 받지 않는다.
  (7) **캔버스 마이그레이션은 하지 않는다.** 스크립트가 `Components:` 안에 섞인 옛 파일은 읽지 않는다. 저장소의 시험 데이터만 새 형식으로 바꾼다. 리플렉션 잎사귀 이름(`JBro.GameObjectHandle`, D-233)도 새 이름으로 바꾼다.
  (8) **D-301 을 이 모양으로 읽는다.** `GameObjectHandle` 은 `GameObject`(핸들)이고, `AddComponent<T>` 는 핸들 `T` 를, 스크립트는 `AddScript<T>` 가 `Ref<T>` 를 돌려준다. `LayerHandle` 은 `Handle::Layer` 가 된다.
  (9) **순서.** ① 이름: 엔진 `GameObject` → `Object::GameObject`, `GameObjectHandle` → `Handle::GameObject`, 프렐류드의 `using`. ② 컴포넌트와 스크립트 분리. ③ 빌트인 핸들(2D 7 종·3D 6 종)과 데이터 헤더 막기·서비스 인자.
  ④ 3.6 오브젝트 API(D-301). 단계마다 빌드·시험을 통과시키고 커밋한다.
  (10) 번호: `ide` 브랜치에서 D-267·D-268·D-270·D-271 이던 것이 main 의 같은 번호(가이드)와 겹쳐, 2026-10-07 병합 때 D-299·D-300·D-301·D-302 로 옮겼다.
  겹치지 않던 D-261~D-266 은 그 번호 그대로다. 그 브랜치의 커밋 메시지에는 옛 번호가 남아 있다.
  (11) **1 단계(이름)가 섰다**(2026-09-29). 엔진 소스 106 파일을 기계적으로 바꿨다 - 코드의 `GameObject` 는 `Object::GameObject`, `JBro::GameObject` 는 `JBro::Object::GameObject`,
  `GameObjectHandle` 은 `Handle::GameObject`(스크립트 대상 소스는 `GameObject`), 앞선언은 `namespace Object { class GameObject; }` 다. `Object::GameObject` 안의 `friend class Canvas;` 는
  `friend class JBro::Canvas;` 로 적어야 한다 - 수식 없는 friend 선언은 가장 안쪽 네임스페이스에 새 클래스를 선언한다. 리플렉션 잎사귀는 `JBro.Handle.GameObject`, 스크립트 프로젝트의
  필드 틀은 `JBRO_FIELD(GameObject, …)` 다. Debug·Debug_Game2D·Debug_Game3D 가 빌드되고 전체 시험이 지난다.
  (12) **2 단계(컴포넌트와 스크립트 분리)가 섰다**(2026-09-30). 스크립트는 스크립트 풀에만 산다 - 이름으로 붙인 DLL 타입(`m_scriptPools`)과 `AttachScript<T>` 의
  호스트 타입(`m_staticScriptPools`)은 풀 표가 따로라 `ReleaseModuleScripts` 가 DLL 쪽만 뗀다. 같은 이름의 풀이 두 표에 다 있을 수 있어 떼는 쪽은 `ScriptPool::Owns` 로 고른다.
  캔버스 파일의 판번호는 1 그대로다 - 스크립트가 없는 캔버스는 형식이 같아 그대로 열리고, `Components` 에 스크립트 이름이 있으면 "D-302 전의 파일" 이라고 말하며 실패한다.
  에디터는 런타임을 따라 둘로 가르지 않고 `AttachedRef`(컴포넌트 또는 스크립트)와 주소(`ComponentAddress`)의 `kind` 로 같은 커맨드를 쓴다 - 따로 두면 스크립트에서만
  되돌리기가 빠지는 날이 온다. 필드 도우미(`SetPropertyCommand::ReadValue` 등)는 객체 주소(`void*`)를 받는다. 빌트인 전용 자리(기즈모·캔버스 뷰·필드 확장 훅·컴포넌트 메뉴 표)는 컴포넌트만 본다.
  컴파일 오류가 나지 않고 스크립트를 빠뜨리던 자리 하나를 찾아 고쳤다 - 에셋 해석 패스(`ForEachReflectedComponent` → `ForEachReflectedInstance`)가 컴포넌트만 돌아 스크립트의 에셋 필드가 묶이지 않았을 것이다.
  시험: 스크립트가 `Scripts` 로 오가고 차례·값·켜짐이 그대로이며 `Components` 에 섞인 옛 파일은 이유를 말하며 멈춘다, 모르는 스크립트는 읽은 그대로 되쓴다, `Components` 의 모르는 이름은 멈춘다,
  리플렉션 걸음이 스크립트를 지난다, 스크립트 목록 안의 옮기기·가운데 떼기를 되돌리면 제자리다, 호스트 타입 스크립트는 DLL 을 내려도 남고 핫 리로드가 그 앞뒤 제자리로 되살린다.
  뮤테이션 14 개(오브젝트 파괴가 스크립트를 두기·풀 표 섞기·`Scripts` 를 `Components` 로 쓰기·모르는 컴포넌트 들고 있기·되살린 자리·켜짐·리플렉션 걸음·목록 이동의 더티·명령의 목록·되돌리기 자리·스냅숏·스케줄러)가
  모두 의도한 단언에서 죽었다. 실제 에디터 창으로는 재지 않았다(인스펙터의 스크립트 묶음과 `스크립트 추가` 는 코드와 시험 목록으로만 확인했다).
  (13) **main 에 합치며 맞춘 것**(2026-10-07). main 은 그사이 캔버스 파일의 오브젝트 읽고 쓰기를 레이어 에셋과 함께 쓰는 `WriteObjects`·`ReadObjects` 로 옮겼고(D-287),
  2 단계의 `Components`·`Scripts` 나눔을 그 두 함수 안에 다시 적었다 - 그래서 레이어 에셋도 같은 형식이고, **레이어 에셋의 모르는 컴포넌트도 이제 실패다**(예전 시험은 들고 있기를 봤다).
  인스펙터 머리 메뉴·오브젝트 메뉴의 하위 메뉴(D-298)는 `DrawComponentMenuItems(…, kind)` 한 벌을 스크립트에도 쓴다 - 자리 옮기기는 제 목록 안이고 타입에 더한 항목은 컴포넌트만 갖는다.
  머리 끌기(D-294)의 꾸러미도 `kind` 를 실어 다른 목록에는 놓이지 않는다. `AttachedRef` 의 `explicit operator bool` 은 엔진 값 타입(D-290)과 맞지 않아 `IsValid()` 로 바꿨다.
  (14) (2026-10-07) 2 단계가 `ComponentCategory::Script` 를 쓰는 자리를 지웠는데 번역 파일의 `component_category.Script` 는 남아, 로컬라이징 시험이 "헤더가 선언하지 않은 키" 로 main 에서 떨어졌다.
  스크립트는 갈래 없이 `스크립트 추가`(`inspector.add_script`)로 붙으므로 키를 되살리지 않고 `en-US.yaml`·`ko-KR.yaml` 에서 지웠다.
  (15) **3 단계(빌트인 핸들)가 섰다**(2026-10-13). 빌트인 컴포넌트 20 종(2D 12·3D 7·공용 `AudioSource`)마다 `JBro::Handle` 에 같은 이름의 24B 핸들이 있다 -
  (1) 의 "2D 7 종·3D 6 종" 은 이 결정을 적을 때의 셈이고 그사이 조명·조인트·버튼이 늘었다. 몸은 `Internal::ComponentHandle`(`InstanceRef` 하나, 가상 함수 없음)이고 공용 멤버는
  `IsValid`·`GetGameObject`·`IsEnabled`·`SetEnabled`·`==` 다. 필드는 `Get`·`Set` + 필드 이름이고, 시스템이 채우는 값(월드 캐시·`Button2D` 상태·`AudioSource::state`)과 저장되는 에셋 id 는
  getter 만 둔다 - 에셋은 이번 실행의 자리(`SetSprite(AssetHandle)`)로 바꾼다. id 를 바꾸는 setter 를 두지 않은 까닭: id → 핸들 풀기가 캔버스를 열 때만 돌아, 바꿔도 그리지 않는다.
  배열 필드(`Collider2D::points`·`AudioSource::audioEffectIds`)는 호출자의 배열에 복사한다. `Rigidbody2D` 의 힘·깨우기는 같은 이름으로 핸들에 있다.
  핸들의 몸은 프레임워크 라이브러리의 `.cpp`(`Source/Handle/*Handle.cpp` - 같은 이름의 `.cpp` 와 목적 파일이 겹쳐 뒤에 `Handle` 을 붙였다)에 있고 그쪽만 데이터 헤더를 본다.
  스크립트가 쓰는 열거형과 물리 값(`PhysicsLayerMask`·`Collision2D`·`RaycastHit2D`)은 데이터 헤더에서 `ComponentTypes2D.h`·`ComponentTypes3D.h`·`AudioSourceTypes.h` 로 옮겼다 - 반사 이름은 그대로라 파일이 바뀌지 않는다.
  데이터 헤더 15 개는 `JBRO_SCRIPT_TARGET` 에서 `#error` 다(음성 시험 `JBroTierProbe=ComponentData`, C1189 로 실패함을 확인). 프렐류드의 사슬에서 데이터 헤더를 끌던 곳(`GameScript.h`·
  `Physics2DService.h`·`IPhysics2DSystem.h`·텍스트 서비스)은 값 헤더나 핸들 헤더로 바꿨다. `AudioService` 는 `Handle::AudioSource` 를, `TextServiceBase` 는 핸들 타입을 받고 글자 칸은 차원별 `.cpp` 의
  `FindTextField` 가 찾는다. 서비스가 데이터에 닿는 길은 `ComponentHandleAccess::ResolveAs<TData>` 하나이고 두 타입의 이름이 다르면 컴파일이 실패한다.
  엔진 쪽 `Object::GameObject::GetComponent<T>` 는 그대로 `Ref<T>` 다(시스템·에디터·시험이 쓴다). 무효 핸들의 경고는 `Handle::GameObject` 와 같은 `stderr` 한 줄이다.
  남은 것: 스크립트 필드로 컴포넌트 핸들을 저장하는 리플렉션 잎사귀(`JBRO_FIELD(Transform2D, …)`)는 없다 - `Ref<T>` 필드도 없던 것이라 이번에 늘리지 않았다. → (17) 에서 섰다.
  시험: 프렐류드의 `Transform2D` 가 24B 핸들이고 데이터 클래스가 보이지 않으며 빈 핸들은 쓰기를 무시하고 기본값을 준다, `GetComponent<핸들>` 이 첫 컴포넌트를 가리킨다,
  살아 있는 핸들이 위치·회전(도 ↔ 라디안)·크기를 쓰고 월드 캐시를 읽으며 몸 핸들이 힘을 넘기고 켜짐을 바꾼다, 오브젝트를 지우면 모든 사본이 무효가 되어 쓰기를 무시한다(`GameScriptTests`),
  텍스트 서비스가 핸들로 글자 칸(키 칸이 아니라)에 쓰고 읽는다(2D·3D). Debug·Debug_Game2D·Debug_Game3D 가 빌드되고 전체 시험이 지난다.
  뮤테이션 4 개(핸들의 쓰기 빼기·`GetComponent` 가 번호를 싣지 않기·힘 넘기기 빼기·글자를 키 칸에 쓰기)가 모두 의도한 단언에서 죽었다 - 마지막 것은 처음에 살아남아
  (표에 없는 키는 키 글자 그대로 그려져 화면이 같다) 글자 칸을 직접 보는 단언을 더했다. 실제 에디터 창과 스크립트 프로젝트로는 재지 않았다.
  빌드는 `-m:2` 로 돌린다 - 무제한 병렬 빌드가 C 의 페이지 파일을 키워 사용자의 C 드라이브를 채웠다(추정, 빌드 전 크기는 재지 않았다).
  (16) **4 단계(오브젝트 API, D-301)가 섰다**(2026-10-14). 서비스 `GetServiceContext().Objects`(`ServiceContextAbiVersion` 3 → 4)의 `Create`·`Find`·`FindAll`·
  `FindWithTag`·`FindAllWithTag`·`GetLayer` 가 공통 `SystemContext::Objects`(`System::IObjectSystem`, `SystemContextAbiVersion` 5 → 6)를 거친다. 구현 `CanvasObjectSystem`(JBroCanvas)은
  차원을 모르고 기본 컴포넌트의 타입 이름만 받는다 - 2D·3D 프레임워크가 하나씩 들고 `BindScriptContexts` 에서 이 모듈 사본의 컨텍스트에 꽂는다. DLL 은 그 뒤에 실려 같은
  포인터를 받는다(D-301 (7) 은 "판번호 2 → 3" 이라 적었는데 그사이 2 단계가 3 으로 올렸다). 레이어는 `Handle::Layer`(4B, 영속 번호)이고 `[]` 는 그 레이어의 뿌리만 본다.
  오브젝트 핸들에 `GetName`·`SetName`·`GetLayer`·`GetParent`·`SetParent`·`GetChildCount`·`GetChild`·`[]`·`FindInChildren`·`AddComponent<T>`(핸들)·`AddScript<T>`(`Ref<T>`)를 더했다(16B 그대로).
  `SetParent` 는 레이어를 맞추지 않는다 - 에디터의 계층 옮기기와 같다. 만들 때는 준 레이어 → 부모의 레이어 → 기본 레이어 차례다. 이름과 태그 나누기(D-301 (1))는 D-297 이 먼저 했다.
  **파괴를 요청한 순간부터 모든 사본이 무효다**: 핸들의 해석이 `Object::GameObject::IsDestroyRequested` 를 보고, 찾기·`[]`·자식 수도 그것을 뺀다.
  **재었다**(D-301 (5) 의 남은 것): 스크립트 순회 중에 만든 오브젝트는 곧바로 찾을 수 있고, 그때 붙인 스크립트는 그 프레임에는 돌지 않고 다음 프레임에 `OnStart`·`OnUpdate` 를 받는다 -
  스크립트 시스템은 프레임 처음에 세운 목록을 돌고, 붙이기가 올린 판번호는 다음 `EnsureOrder` 가 본다. 오브젝트 풀은 번호로 돌고 청크 주소가 바뀌지 않아 순회 중 만들기가 안전하다.
  시험(`ObjectServiceTests`, 시험만의 스크립트 표를 묶어 전역 표를 더럽히지 않는다): 만들기와 기본 트랜스폼·부모와 레이어·`layer["HUD"]["HpBar"]`·`[]` 의 한 단계·깊은 찾기·이름과 태그 찾기·
  `AddComponent`·순회 중 파괴의 사본 무효와 찾기 제외·부모 바꾸기·순회 중 만든 스크립트의 첫 프레임. 뮤테이션 5 개(파괴 요청을 유효로 보기·부모 레이어 무시·뿌리 찾기의 레이어 무시·
  태그 찾기가 이름을 보기·기본 트랜스폼 빼기)가 모두 의도한 단언에서 죽었다. Debug·Debug_Game2D·Debug_Game3D 가 빌드되고 전체 시험 가운데 `EditorApplication` 을 뺀 묶음이 모두 지난다. `EditorApplication` 은 C 드라이브가 0.12~1.5GB 이고 페이지 파일이 24GB 까지 커졌던 동안 세 번 돌려 세 번 다 다른 키보드 시험(여러 줄 칸의 Enter·기즈모의 E·R)에서 떨어졌다. C 여유가 12GB 로 돌아온 뒤 같은 조건에서 이 단계 전(`8786b1eb`)과 뒤(`2a133d08`)를 세 번씩 돌려 여섯 번 모두 지났다 - 이 단계 때문이 아니다. 키 메시지 뒤 정해진 프레임 안의 반응을 보는 시험이라 메모리가 모자라 프레임이 늦어진 탓으로 본다(재지 않았다). 실제 에디터와 스크립트 DLL 로는 재지 않았다.
  빌드는 `-m:1 -p:CL_MPCount=4` 로 돌렸다(사용자 지정) - `-m:2` 로도 프로젝트마다 `/MP` 가 코어 수만큼 컴파일러를 띄워 페이지 파일이 15.8GB → 24.1GB 로 컸다.
  (17) **컴포넌트 핸들 필드가 섰다**(2026-10-14, 사용자 지시: "컴포넌트 핸들을 스크립트 필드로 저장하는 리플렉션 ㄱㄱ"). 스크립트가 `JBRO_FIELD(Transform2D, follow)` 로 빌트인 컴포넌트를 저장한다.
  빌트인 핸들 20 종의 헤더 끝에 `JBRO_DEFINE_COMPONENT_HANDLE_TYPE` 한 줄이 있고(`Runtime/ComponentHandleReflection.h`), 모든 핸들이 한 타입 이름 `JBro.ComponentHandle` 이며
  무엇을 가리키는지는 `TypeDescriptor::refTarget` 이 컴포넌트 타입 이름(`Component::Transform2D`)으로 말한다.
  글자는 오브젝트 참조(D-233)의 두 문맥을 따른다 - 캔버스 파일 안은 `오브젝트의 파일 안 번호:같은 타입 중 몇 번째`(`1:0`), 그 밖(되돌리기·클립보드·핫 리로드)은 `@오브젝트 번호:컴포넌트 번호`.
  컴포넌트 번호는 실행마다 달라 파일에 적지 않는다. 떼였거나 파일 밖 오브젝트의 컴포넌트는 빈 참조로 적고, 파일에서 그 자리에 그 타입이 없으면 빈 참조로 읽는다.
  `@` 글자가 다른 타입의 살아 있는 컴포넌트를 가리키면 읽지 않는다 - 핸들 멤버가 그 자리를 제 데이터 클래스로 보므로 그대로 받으면 메모리를 잘못 읽는다(핫 리로드에서 필드 타입을 바꾼 경우).
  바뀐 것 넷: (가) 캔버스 파일은 **모든 오브젝트에 컴포넌트·스크립트를 붙인 뒤에 필드를 읽는다** - 뒤에 오는 오브젝트의 컴포넌트를 "몇 번째" 로 찾으려면 그때 붙어 있어야 한다.
  (나) 되돌리기가 컴포넌트를 **옛 번호로 되살린다** - 오브젝트(D-233)는 그랬고 컴포넌트는 새 번호를 받아, 지운 것을 되돌리면 그것을 가리키던 핸들 필드가 끊겼다.
  `Canvas::AttachComponent<T>(owner, preferredId)`·`ComponentTypeInfo::Attach(…, preferredId)`·`AttachByName(…, preferredId)` 가 번호를 받고, 스냅숏(`ComponentSnapshot::instanceId`)이
  번호를 들어 떼기·오브젝트 지우기의 되돌리기와 붙이기·붙여넣기의 다시 하기가 같은 번호로 붙인다. 붙여넣기의 첫 실행은 새 번호이고 나무 안을 가리키던 핸들은 사본의 같은 자리로 옮긴다(`sourceInstanceId`).
  (다) 번호를 정해 붙일 때 비었는지를 `InstanceRegistry::IsRegistered` 로 본다. 전에는 `Resolve(주인, 번호)` 로 보았는데 이것은 주인이 다르면 없다고 해서, 다른 오브젝트가 쓰는 번호를 빈 것으로 알고
  등록이 실패했다 - 붙여넣기의 다시 하기에서 시험이 잡았고, 스크립트를 같은 번호로 되살리는 핫 리로드(D-300)도 같은 검사를 쓰고 있었다.
  (라) 프렐류드(`ScriptAPI.h` 2D·3D)가 `GameObjectHandleReflection.h` 를 연다. 스크립트 프로브에 `JBRO_FIELD(GameObject, …)` 를 넣자 C2338("no TypeDescriptor")로 빌드가 실패했다 -
  `새 스크립트` 의 GameObject 필드(D-266)도 실제 DLL 에서는 컴파일되지 않았다는 뜻이다(호스트 시험은 그 헤더를 따로 열어 몰랐다).
  인스펙터는 그 타입이 붙은 오브젝트만 드롭다운에 내놓고(같은 타입이 여럿이면 두 번째부터 `이름 (2)`), 하이어라키에서 끌어다 놓으면 그 오브젝트의 첫 번째를 고른다. 그 타입이 없는 오브젝트는 받지 않는다.
  시험: 캔버스 파일 왕복(뒤 오브젝트의 컴포넌트·둘 중 두 번째·뗀 것은 빈 참조·같은 바이트로 되쓰기·`@` 글자 왕복·다른 타입 글자 거절, `CanvasFileTests`), 떼기·지우기 되돌리기와 붙이기 다시 하기의 같은 번호·
  붙여넣기의 안은 사본·밖은 원본(`EditorObjectCommandTests`), 프렐류드만 연 스크립트가 `GameObject`·`Transform2D`·`Rigidbody2D` 필드를 선언한다(`TierProbe`). 뮤테이션 5 개(같은 타입 중 몇 번째를 무시·`@` 글자의 타입 검사 빼기·빈 번호를 `Resolve` 로 보기·되살리기가 새 번호로 붙이기·붙여넣기가 바뀐 번호로 원본을 찾기)가 모두 의도한 단언에서 죽었다 - 세 번째는 처음에 살아남아(붙여넣기를 고친 뒤 명령 경로로는 닿지 않는다) 다른 오브젝트가 쓰는 번호로 붙이는 단언을 더했다.
  main(`aca36c9c`)을 합친 뒤 Debug 가 빌드되고 전체 시험이 모두 지난다. Debug_Game2D·Debug_Game3D 는 첫 링크가 둘 다 LNK1163(`Framework2D.obj`·`Framework3D.obj` 의
  `IObjectSystem` vftable COMDAT, 게임 호스트 `Main.obj` 의 것과 크기·선택 방식이 같았다)으로 실패했고, 소스를 바꾸지 않고 다시 링크하자 둘 다 지났다(2D 는 `.ilk` 를 지우고) - 원인은 찾지 못했다.
  `새 스크립트` 팝업(에셋 브라우저의 `스크립트` 폴더 우클릭)의 필드 종류에 빌트인 핸들 20 종을 더했다(사용자 지시: "ㄱㄱ 넣어줘"). 프로젝트 차원에 맞는 것만 내놓는다 -
  2D 프로젝트에는 2D 핸들과 `AudioSource`, 3D 에는 3D 핸들과 `AudioSource`(`ScriptProject::IsFieldTypeOffered`). 다른 차원의 핸들은 그 프렐류드에 없어 만든 헤더가 컴파일되지 않는다.
  종류가 29 개라 드롭다운에 검색 칸을 켰다. 헤더에는 `JBRO_FIELD(Transform2D, follow) = {};` 로 적힌다. 펼친 팝업을 임시 코드로 띄워 스크린숏으로 보았다(트리거에 `Transform2D`, 목록 위 검색 칸).
  찍은 화면에서 종류 칸의 화살표에 X 가 겹쳐 보였다(사용자 지적) - 목록 줄 끝의 지우기 단추였다. 줄이 창의 남은 폭과 `SetNextItemWidth(-1)` 로 종류 칸을 끝까지 늘려
  `Widget::List` 가 준 내용 폭(그 끝에 지우기 단추가 선다)을 넘었다. D-266 에서 팝업을 만들 때부터 그랬다(화살표 버튼을 빼고 찍어도 X 가 남는 것으로 확인). 줄의 내용 폭(`CalcItemWidth`) 안에서
  이름 6 할·종류 4 할로 나누게 고쳤고, 닫힌 것과 연 것을 다시 찍어 X 가 따로 서는 것을 보았다.
  뮤테이션(모든 종류를 두 차원에 내놓기)이 차원 단언에서 죽었다. 3D 핸들의 설명자는 `CanvasFileTests` 가 `Transform3D`·`AudioSource` 를 불러 컴파일과 대상 이름을 본다.
  **실제 에디터로 재었다**(2026-10-14): `새 스크립트` 에서 `Transform2D` 필드를 골라 만든 헤더(`JBRO_FIELD(Transform2D, follow) = {};`)가 `스크립트 빌드` 에서 C2248 로 실패했다 -
  핸들은 생성자를 선언하지 않은 집합체라 `= {}` 가 집합체 초기화이고, 그것이 부모 `Internal::ComponentHandle` 의 protected 기본 생성자를 스크립트 쪽에서 불렀다.
  시험과 프로브는 필드를 `= {}` 없이 적어 몰랐다. 기본 생성자를 공개로 바꾸고 프로브에 `= {}` 필드를 더했다.
  고친 뒤 같은 길을 끝까지 걸었다: 빈 2D 프로젝트 → `새 스크립트`(종류 칸에서 `Trans` 를 치면 `Transform2D` 만 나온다) → 스크립트 본문에 "대상의 한 칸 오른쪽에 선다" →
  `스크립트 빌드`(오류 0) → 오브젝트 둘, 하나에 스크립트 → 하이어라키에서 다른 하나를 `follow` 칸에 끌어 놓기 → 캔버스 저장(`follow: 0:0`) → 파일에서 대상 위치를 (2, 1)로 고쳐 다시 열기
  (`follow` 가 다시 걸린다) → 실행하면 스크립트 오브젝트가 (3, 1)에 선다. 인스펙터 목록은 같은 이름의 오브젝트를 가려 보이지 못한다(오브젝트 칸과 같은 한계).
  같이 찾은 것: **다시 연 캔버스의 하이어라키 순서가 뒤집혔다.** 캔버스 파일 읽기가 뿌리 차례를 세우지 않아 풀 순회 순서가 차례가 됐고, 지운 캔버스에 다시 읽으면 풀이 빈 자리를
  나중에 빈 것부터 다시 써서 `A B C` 가 `C B A` 로 읽혔다 - 에디터는 캔버스를 다시 열 때와 시뮬레이션을 멈출 때 같은 캔버스를 비우고 다시 읽는다(D-128 의 저장 쪽만 맞았다).
  `Canvas::AppendRootsInOrder` 로 읽은 뿌리를 파일 차례로 붙인다(이미 있던 뿌리는 제자리 - 레이어 에셋 읽기). 시험이 다시 읽기 두 번의 차례를 보고, 뮤테이션(붙이기 빼기)이 그 단언에서 죽었다.
  이 뒤의 전체 시험에서 `EditorApplication` 의 키 입력 시험이 돌 때마다 다른 곳(여러 줄 칸의 Enter·기즈모 E·R·이름 칸 입력)에서 떨어졌다. 뿌리 순서 수정을 뺀 실행 파일로도
  세 번 다 같은 종류로 떨어져 이 수정 탓이 아니다. 같은 날 아침에는 여섯 번 다 지났고 그사이 다른 에이전트가 스크립트 편집기(`Code - OSS`) 창 여럿을 띄웠다 - 그 탓으로 보지만 재지 않았다.
  같은 날 저녁 D-319 의 전체 시험에서는 `EditorGuideFocus` 의 "with the veil down the probe shortcut runs" 가 떨어졌다. 따로 돌리면 이 브랜치 실행 파일이 3 번 중 3 번,
  D-319 전의 main 실행 파일이 3 번 중 1 번 지나 둘 다 흔들린다 - 그때 Minecraft·`Code - OSS`·브라우저 창이 떠 있었다. 키 입력 시험이 앞 창의 영향을 받는 것으로 보지만 재지 않았다.


- **D-301. 스크립트는 오브젝트를 `Objects` 서비스로 만들고 찾으며, `[]` 는 이름으로 한 단계만 찾는다. 레이어는 새 값 타입 `LayerHandle` 로 가리킨다.** (2026-09-29, 사용자 지시: "오브젝트 만들기, 삭제 형태 제안해봐 … Layer의 [string] 연산자나 GameObject의 [string] 연산자(자식에서 찾기)가 가능해야해", 고른 것: "1. 이름만. 태그는 함수로 2. 나중에. 3. 한단계만. 4. 동의", "일단 문서화만 해") **섰다 - D-302 (16) 이 D-302 의 이름으로 구현했다.**
  Updates: D-45, D-51, cpp-script-plan §3.6·§4, ProjectRule §6.1.
  (1) **이름과 태그를 나눈다.** 지금은 오브젝트에 이름 칸이 없고 `CreateObject(name)` 이 이름을 태그 자리(`NameId`)에 넣으며 캔버스 파일은 그 값을 `Name` 으로 쓴다.
  그 칸을 **이름**으로 삼고(`GetName`·`SetName`, 파일의 `Name` 은 그대로), 태그는 따로 `NameId` 칸을 둔다(파일에 `Tag`, 비어 있으면 적지 않는다). 둘 다 인턴된 정수다(D-51).
  **`[]` 와 `Find` 는 이름만 본다. 태그는 함수로만 찾는다**(`Objects.FindWithTag`·`FindAllWithTag`, 핸들의 `GetTag`·`SetTag`·`CompareTag`). 찾기 API 가 이름을 기준으로 굳기 전에 나눈다.
  (2) **핸들은 둘이다.** 오브젝트는 기존 16B `GameObjectHandle`, 레이어는 새 값 타입 `LayerHandle { LayerId }`(4B, standard-layout·trivially-copyable)다.
  `LayerId` 는 재사용하지 않는 영속 번호라(D-46) 번호 하나로 충분하다. 둘 다 무효인 채로 멤버를 부르면 로그를 남기고 빈 값을 돌려준다(§6.1 안전 멤버).
  `Layer` 는 `JBroCanvas` 에 있어 프렐류드에 넣지 않는다 - `LayerHandle` 은 `JBroRuntime` 에 두고 서비스를 거쳐 캔버스에 닿는다.
  (3) **`[]` 는 한 단계만 찾는다.** `LayerHandle::operator[](name)` 은 그 레이어의 뿌리 오브젝트(부모 없음)를, `GameObjectHandle::operator[](name)` 은 직계 자식을 본다 -
  `ui["HUD"]["HpBar"]` 가 계층의 경로처럼 읽힌다. 깊이를 가리지 않는 찾기는 `FindInChildren(name)`(깊이 우선) 이 한다.
  같은 이름이 여럿이면 계층 패널에 보이는 순서의 첫 번째다(뿌리는 `GetRootObjects`, 자식은 `m_children` 의 차례). 못 찾으면 로그 없이 빈 핸들이고,
  빈 핸들에서 `[]` 를 또 부르면 그때 무효 접근 로그가 남는다. 문자열을 한 번 해시하고 정수로 비교한다. `NameId` 를 받는 겹침도 둔다.
  **찾기는 매 프레임 부르지 않는다** - `OnStart` 에서 찾아 핸들을 필드에 든다(매 프레임 경로에 문자열 처리를 두지 않는다).
  (4) **전체 찾기와 레이어 찾기는 서비스다.** `GetServiceContext().Objects` 의 `Find(name)`·`FindAll(name, out)`·`FindWithTag`·`FindAllWithTag`·`GetLayer(name)`.
  핸들에는 `GetName`·`GetLayer`·`GetParent`·`SetParent`·`GetChildCount`·`GetChild(i)` 를 더한다. 크기는 16B 그대로다.
  (5) **만들기.** `Objects.Create(name, parent = {}, layer = {})` 가 핸들을 돌려주고, `handle.AddComponent<T>()` 가 `Ref<T>` 를 돌려준다(빌트인과 스크립트가 같은 모양).
  인터페이스는 차원과 무관하게 `JBroRuntime` 에 두고, **차원의 기본 트랜스폼은 프레임워크 구현이 붙인다**(2D 는 `Transform2D`, 3D 는 `Transform3D`) - 에디터의 빈 오브젝트와 같은 결과다.
  만든 오브젝트는 곧바로 있다(찾을 수 있고 붙일 수 있다). 새 스크립트의 훅이 언제부터 도는지는 순회 중 생성을 캔버스가 어떻게 받는지 구현하며 재고 적는다(아직 재지 않았다).
  (6) **삭제는 `handle.Destroy()` 하나다.** `Objects.Destroy` 를 따로 두지 않는다 - 같은 일의 길이 둘이 된다. 순회 중이면 안전 지점에서 자식과 함께 지운다(D-45, 그대로).
  **바꾸는 것: 삭제를 요청한 순간부터 모든 사본의 `IsValid()` 가 거짓이고 찾기에서도 빠진다.** 지금은 `Destroy` 를 부른 사본만 캐시를 비워, 다른 사본은 실제로 지워질 때까지 참이다 -
  같은 프레임에 죽기로 한 적을 다시 찾아 때린다.
  (7) **자리.** 서비스는 `ServiceContext` 의 `Service::ObjectService Objects`(판번호 2 → 3), 호스트 쪽은 Internal 인터페이스 `IObjectSystem` 하나다(`Screen2DService` → `IScreen2DSystem` 과 같은 모양).
  `GameObject[]` 는 서비스를 거치지 않고 Runtime 에서 자식을 직접 본다.
  (8) **프리팹은 나중이다.** 프리팹 에셋이 없고 `PrefabSpawner` 는 선언뿐이다. 3.6 은 `Create`·`AddComponent` 까지 한다.

- **D-300. 스크립트 DLL 을 다시 실을 때 캔버스의 스크립트를 글자로 떠서 모르는 컴포넌트로 옮겨 두고, 새 DLL 이 아는 것을 같은 자리·같은 컴포넌트 번호로 되살린다.** (2026-09-29, 사용자 지시: "3.5 진행해", 고른 것: 시점은 "에디터 빌드 + DLL 변경 감지", 재생 중은 "멈출 때까지 미룬다", 필드가 바뀌면 "맞는 것만 잇고 나머지는 경고")
  Updates: D-39, D-264, D-299, cpp-script-plan §3.1·§3.5·§4, ProjectRule §6.2·§8.
  (1) **두 걸음이고 그 사이 값은 캔버스의 모르는 컴포넌트(D-264)로 산다.** `KeepScriptsAsText` 가 이름으로 붙인 스크립트를 모두 글자로 떠서
  같은 자리(오브젝트 안의 차례)와 컴포넌트 번호를 달아 옮기고 뗀다 - 오브젝트 참조는 이번 실행의 번호(`@123`)로 뜬다. **하나라도 뜨지 못하면
  아무것도 떼지 않고, 에디터는 DLL 을 내리지 않는다.** DLL 을 갈아 끼운 뒤 `ResolveKeptComponents` 가 이름을 아는 것을 같은 자리에 같은 번호로 붙인다.
  새 DLL 이 모르는 스크립트(지웠거나 이름을 바꿨다)와 싣기가 실패한 동안의 스크립트는 값을 든 채 남고, 저장하면 그대로 적히며, 다음에 그 타입을 알면 돌아온다.
  기존 엔진(`CLiveCompileManager`)은 타입이 없어진 스크립트를 값째로 버렸다.
  (2) **필드는 이름이 맞고 읽히는 것만 잇는다.** 코드에서 지운 필드의 값은 버리고, 타입이 바뀌어 못 읽는 값은 기본값으로 두며, 둘 다 로그와 알림으로 알린다.
  기존 엔진은 바이트 크기가 같으면 `memcpy` 로 되살려 `float`→`int` 같은 바뀜을 알아채지 못했다. 캔버스 파일 읽기(`ReadCanvasText`)는 여전히 코드에 없는 필드에서 멈춘다(§4 `[열림]`).
  (3) **`Ref<T>` 가 이어진다.** 같은 컴포넌트 번호로 붙이고, 옛 슬롯은 레지스트리에서 풀려 세대가 바뀌므로 캐시가 빗나가고 번호로 새 인스턴스를 찾는다(시험).
  스크립트가 들고 있던 `SafePtr` 는 비고, `JBRO_FIELD` 가 아닌 멤버(실행 중 상태)는 기본값으로 돌아간다.
  (4) **언제.** 에디터 빌드가 성공하면 곧바로, 그리고 스크립트 DLL 파일이 바뀌면(Visual Studio 빌드) 싣는다. 파일은 0.5 초마다 수정 시각(`IPlatform::ReadFileWriteTime`)을
  보고, 바뀐 시각이 다음 확인에도 같으면(링커가 다 썼으면) 싣는다. 에디터 빌드가 도는 동안은 보지 않는다. 소스를 저장한 것만으로 빌드하지는 않는다.
  (5) **재생 중에는 갈아 끼우지 않고 멈출 때까지 미룬다**(알림 "재생을 멈추면 새 스크립트를 불러옵니다"). 멈춘 뒤 되살린 편집 캔버스 위에서 싣는다. 기존 엔진은 재생 중 빌드 자체를 막았다.
  (6) **되돌리기 기록.** 필드 편집 커맨드는 필드를 표의 순번으로 가리킨다. 다시 싣기 전후로 스크립트 타입의 필드(이름·타입) 목록이 다르면 기록을 비우고 로그로 알린다 -
  필드가 그대로인 흔한 경우에는 기록이 남는다.
  (7) **DLL 을 내리기 전에는 언제나 캔버스의 DLL 스크립트를 뗀다**(`IFramework::ReleaseModuleScripts` → `Canvas::ReleaseModuleScripts`). 프로젝트를 닫을 때 호스트가 DLL 을 먼저 내리고 캔버스를
  나중에 지워, **스크립트를 붙인 채 닫으면 스크립트 풀이 내려간 DLL 의 파괴 함수를 불렀다**(3.1 부터 있던 결함). 그 호출을 빼는 변이에서 시험 프로세스가 실제로 죽었다(rc 139).
  (8) 3.1 에서 남긴 것 - DLL 을 새로 실은 뒤 이미 열린 캔버스의 보관 컴포넌트를 되살리는 일 - 도 같은 걸음으로 풀린다. 파일에서 온 보관 컴포넌트는 오브젝트 참조를
  파일 안 번호로 들고 있어, 캔버스가 그 파일을 읽을 때의 오브젝트 차례(`Canvas::SetFileObjectOrder`)로 푼다.
  (9) 실측: 시험이 에디터가 만든 프로젝트에서 스크립트를 붙이고 값을 준 뒤, 헤더에 필드를 더해 실제 MSBuild 로 다시 빌드하면 에디터를 끄지 않고 DLL 이 바뀌고 스크립트가 같은
  번호로 옛 값과 새 필드의 기본값을 함께 든다(Visual Studio 2026, 한글 경로). 시험 DLL 두 판(`JBroScriptModuleProbe`·`V2`)을 같은 자리에 번갈아 써서 에디터 리로드·재생 중 미루기·
  파일 변경 감지·싣기 실패 뒤 되살림·닫기를 쟀다.

- **D-299. 에디터는 스크립트 프로젝트를 MSBuild 자식 프로세스로 빌드하고, 오류는 `빌드 결과` 패널에 줄마다 두며 그 줄은 에디터 설정에서 고른 편집기로 연다.** (2026-09-29, 사용자 지시: "3.4 진행해", 고른 것: 진단을 보일 곳은 "새 '빌드 결과' 패널", 여는 편집기는 "편집기를 설정에서 고르게")
  Updates: D-263, D-266, cpp-script-plan §3.4·§4.
  (1) **빌드는 자식 프로세스이고 에디터는 기다리지 않는다.** `IPlatform` 에 `StartProcess`·`PollProcess`·`CloseProcess` 를 더했고, 에디터의 `Tick` 이 프레임마다 끝을 본다.
  기존 엔진(`CCompilePipeline`)은 `std::async` 스레드에서 `WaitForSingleObject` 로 끝까지 기다렸다. 띄운 것은 Job 하나로 묶는다 - 도는 빌드를 닫으면(프로젝트 닫기)
  MSBuild 가 띄운 컴파일러까지 끝나고, 스스로 끝난 빌드를 닫을 때는 묶음의 "닫으면 끝냄" 을 풀고 닫아 다른 빌드가 함께 쓰는 PDB 서버를 남긴다.
  편집기는 `LaunchProcess` 로 띄우고 묶지 않는다 - 에디터보다 오래 산다.
  (2) **MSBuild 는 개발자 명령 프롬프트의 `VSINSTALLDIR`, 그다음 `vswhere`**(`-latest -prerelease -requires Microsoft.Component.MSBuild`)로 찾는다. 찾은 값은 에디터가 든다.
  `vswhere` 는 짧게 띄워 끝을 기다린다(첫 빌드에 한 번, 상한 10 초). 못 찾으면 "C++ 워크로드로 Visual Studio 를 설치하세요" 알림이다.
  (3) **진단은 파일 로거의 UTF-8 로그에서 읽는다**(`<프로젝트>/x64/ScriptBuild.log`). 콘솔 출력은 시스템 코드 페이지라 한글 경로가 깨진다.
  `근원: error|fatal error|warning 코드: 글` 모양을 읽고, 근원이 `경로(줄[,칸])` 이면 파일이다(`LINK`·`*.obj` 는 파일이 없는 진단). 같은 진단은 한 번만 담는다.
  빌드 전에 지난 로그를 지운다 - 남기면 로그를 못 쓰고 끝난 빌드가 지난 진단을 보인다. 진단 없이 실패하면 로그 파일을 가리키는 줄 하나를 남긴다. 같은 줄이 에디터 로그에도 간다.
  구성은 `Debug` 하나다(게임 빌드의 구성은 §4 의 `[열림]`).
  (4) **화면.** 파일 메뉴 `스크립트 빌드`, 아래쪽에 서는 새 패널 `빌드 결과`(빌드·지우기 단추, 오류·경고 수, 줄을 누르면 그 줄을 연다), 실패 알림을 누르면 그 패널이 열린다.
  성공해도 새 DLL 은 **프로젝트를 다시 열 때** 실린다 - 갈아 끼우기는 3.5(핫 리로드)다.
  (5) **여는 편집기는 에디터 설정의 `스크립트` 에서 고른다.** Visual Studio(기본, `devenv.exe /Edit "파일" /Command "Edit.GoTo 줄"` - 떠 있는 창에서 연다),
  Visual Studio Code(`Code.exe -g "파일:줄"`), 기본 앱(줄로 가지 못한다). 사람의 에디터 설정이라 사용자별 설정 파일(D-228)의 `ScriptEditor` 에 남는다.
  에셋 브라우저에서 스크립트를 두 번 눌러 열 때도 같은 편집기다. 편집기를 못 찾으면 셸로 파일만 연다.
  (6) 실측: 시험(`ScriptBuildTests`)이 한글 경로의 프로젝트에 선언되지 않은 이름을 쓰는 줄을 넣어 실제 MSBuild 로 빌드하면 `C2065` 가 그 파일·그 줄로 오고,
  고치면 성공해 `x64/Debug/GameScript.dll` 이 선다(Visual Studio 2026). 도는 `cmd` 를 닫으면 그 자식 `ping` 도 끝나고, 스스로 끝난 뒤 닫으면 `start /b` 로 남긴 것은 계속 돈다.
  **Visual Studio 와 VS Code 가 그 줄로 가는지는 재지 않았다** - 두 명령은 각 제품의 문서에 적힌 인자다.
  (7) (2026-10-07) 진단 줄이 `ImGui::Selectable` 을 직접 불러 위젯 층 시험(`TestPanelsGoThroughTheWidgetLayer`)이 main 에서 떨어졌다 - `Widget::SelectableRow` 로 바꿨다.
  그 위젯의 몸통이 같은 호출이라 동작(줄을 누르면 `OpenScriptDiagnostic`)은 그대로다.

- **D-298. 캔버스 뷰·메뉴 손질 묶음 - 스페이스바 맞춤, 몸통 끌기, 레이어 복사·붙여넣기, 컴포넌트 메뉴 한 벌, 라이트·카메라 표시, 라이트 손잡이 양쪽, `Clamp` 속성.**
  (2026-10-07, 사용자 지시 아홉: "캔버스 뷰 - spacebar = 맞춤", "콜라이더 폴리곤 형태 아니면 포인트 편집 안뜨게", "기즈모 중립(x든y든 가능한 버튼)을 스프라이트 렌더나 그런 바디가 있는 객체는
  바디를 잡았을 때도 적용되도록", "레이어 복사 붙여넣기 왜 없음?", "우클릭 컴포넌트 메뉴 좀 다채롭게 추가", "Light포인트가 왜 한쪽에만 있음?", "Light 캔버스뷰에 전구표시 좀 크게 (카메라 포함)",
  "Light 슬라이더일 필요가 없는 터무니없는 값이 슬라이더로 되어있음. 드래그로 변경", "캔버스뷰에 이 버튼(맞춤)이 있을 필요는 없어보임". Updates: D-220(컴포넌트 하위 메뉴가 모든 컴포넌트에 선다),
  D-228(캔버스 뷰 패널 단축키에 스페이스바), D-278(맞춤 단추를 뺐다), D-291(라이트 손잡이 맞은편·세기와 반지름이 끌기 칸).)
  **맞춤.** 행동 `canvas_view.frame_selection` 이 캔버스 뷰 패널 범위의 스페이스바다(W·E·R 과 같은 표). 도구 막대의 `##canvas_frame` 단추와 툴팁 키 `canvas_view.frame_tooltip` 을 뺐다.
  **몸통 끌기.** 손잡이·라이트 손잡이 밖에서 누르면 무장하고(`ArmBodyDrag`), 끌기 문턱을 넘을 때 누른 자리의 오브젝트(`PickAt`, 그림이 있거나 표시가 있는 것)가 골라져 있으면
  `Widget::BeginNeutralDrag` 가 **지금 기즈모 모드의 중립 손잡이** 끌기를 **누른 자리부터** 시작한다 - 옮기기는 가운데 손잡이(`GizmoAxis::Free`, 자유 이동),
  크기는 가운데 원(`Free`, 균등 크기), 돌리기는 가운데 손잡이가 없어 화면을 도는 고리(`Z`)다. 고르지 않은 것이면 먼저 고르고 다음 프레임에 잡는다.
  빈 곳은 그대로 상자 선택이다. 2D 만이다. 기존 엔진에는 없던 손짓이다.
  (처음에는 모드와 상관없이 옮기기로만 만들었다 - 요청은 "중립 손잡이를 몸통에도" 였는데 옮기기의 중립만 옮겼다. 2026-10-07 사용자 지적으로 고쳤다.)
  **레이어 복사·붙여넣기.** `EditorApplication::CopyLayer`·`PasteLayer` - 복사는 레이어 에셋 글자(`WriteLayerText`, 레이어 값과 그 위의 오브젝트)를 떠 두고, 붙이기는
  `AddLayerFromAssetCommand`(원본 에셋 없음)로 새 레이어 하나를 커맨드 하나로 더하고 고른다. 계층 레이어 우클릭 메뉴에 `복사`·`붙여넣기`가 서고, 편집의 Ctrl+C 는 레이어를 골라 두면
  레이어를, Ctrl+V 는 **마지막에 복사한 쪽**(레이어·오브젝트)을 붙인다. 오브젝트 메뉴에서 부른 것은 늘 오브젝트다.
  **컴포넌트 메뉴 한 벌.** `EditorActions::DrawComponentMenuItems` 가 인스펙터 머리 메뉴와 오브젝트 메뉴의 컴포넌트 하위 메뉴를 함께 그린다 - `사용`(켜기 표시), `맨 위로 이동`·`위로 이동`·
  `아래로 이동`·`맨 아래로 이동`, 복사·붙여넣기·값 붙여넣기, 그 타입에 더한 항목(D-220), 제거. 오브젝트 메뉴의 하위 메뉴는 더한 항목이 없는 타입에도 선다(예전에는 `Collider2D` 만).
  기본값으로 되돌리는 `초기화` 는 넣지 않았다 - 기본값을 뜨려면 캔버스에 임시 컴포넌트를 붙여야 한다(`[열림]`).
  **포인트 편집.** `collider.edit_points` 에 `IsShown` 을 달아 폴리곤이 아니면 항목이 서지 않는다. 컴포넌트 메뉴 표(`ComponentMenuTable::SetShown`)가 서지 않는 항목은 그 앞 구분선도 긋지 않는다.
  **라이트·카메라 표시.** 캔버스 뷰가 `Light2D` 오브젝트에 전구(F0335, 빛의 색), `Camera2D` 오브젝트에 비디오(F0567) 글리프를 지름 34 픽셀 어두운 원 위에 그린다(고르면 노란 테두리, 끄면 흐림).
  표시를 누르면 그 오브젝트가 집힌다 - 넓이가 없는 표시라 어느 몸통보다 작은 것으로 본다. 기존 엔진은 인스펙터의 그 탭이 열렸을 때만 선을 그렸고 표시는 없었다.
  **라이트 손잡이.** `LightGizmoModel::Handle` 에 `InnerAngleMirror`·`OuterAngleMirror` 를 더했다 - 원뿔의 양쪽 가장자리에 각 손잡이가 서고 같은 필드를 고친다(`IsAngle`).
  **`Clamp`.** 리플렉션 `Attribute::Clamp(min, max)` 는 범위를 지키되 슬라이더가 아니라 범위로 자르는 끌기 칸이다(`FieldAttributes::slider`·`PropertyEditInfo::slider`).
  `Light2D` 의 `intensity`·`innerRadius`·`outerRadius`·`innerAngle`·`outerAngle`·`shadowSoftness` 가 그것이다 - 끝이 안전장치일 뿐인 값을 슬라이더로 두면 한 픽셀에 몇 유닛씩 건너뛴다.
  **시험.** `TestDraggingABodyUsesTheNeutralHandle`(고르지 않은 몸통 끌기가 고르고 두 축으로 옮김·되돌리기 한 번·돌리기 모드는 돌리고 자리는 그대로·크기 모드는 두 축을 같은 비율로·빈 곳은 아무것도 바꾸지 않음·스페이스바 맞춤·맞춤 단추 없음),
  `TestCopyingAndPastingALayer`(레이어 메뉴 복사·붙여넣기가 값과 오브젝트까지·되돌리기 한 번·Ctrl+C·V 의 레이어/오브젝트 갈림), `TestLightAndCameraMarkersCanBePicked`(`Clamp` 필드·표시 집기),
  `TestEditPointsFromTheMenuEditsThatCollider`(상자 콜라이더에 항목 없음·`맨 아래로 이동`), 컴포넌트 훅 시험(훅 없는 타입도 줄이 섬), `LightGizmoModelTests`(맞은편 자리·필드·Id).
  에디터 앱 묶음 전체가 지난다. `EditorGuideFocus` 의 키보드 단언(F9·"shortcuts run again")이 다섯 번 중 셋 흔들렸다 - 임시 출력으로 F9 는 눌렸는데 단축키 판정이 보조키에서
  빠진 것을 봤고, 스페이스바 바인딩을 빼고 돈 것과 넣고 돈 것이 모두 지나기도 했다. 이 변경이 닿지 않는 흔들림으로 보지만 원인은 재지 않았다(`[열림]`).

- **D-297. 오브젝트의 이름과 태그를 가른다 - `GetTag` 였던 이름은 `GetName` 이 되고, 태그는 프로젝트의 태그 목록에서 고르는 하나다.**
  (2026-10-06, 사용자 지시: "오브젝트에 태그가 분명히 있다고 들었는데 왜 없지? 근데 이건 태그를 유저가 어떻게 추가할까에 대해 고민이 필요". 방식은 사용자가 골랐다 -
  "프로젝트 태그 목록 + 드롭다운". Updates: D-51(이름·태그가 둘 다 인턴된 정수인 것은 그대로, 지금까지 `GetTag` 가 이름이었다), D-142(인스펙터 머리에 태그 줄이 선다).)
  **이름.** `GameObject::GetTag`·`SetTag`·`GetTagId`·`SetTagId`·`m_tag` 는 실제로 오브젝트 이름이었다(캔버스 파일의 `Name`, 계층 줄, 인스펙터 이름 칸).
  그래서 진짜 태그가 들어갈 자리가 없었다. 넷을 `GetName`·`SetName`·`GetNameId`·`SetNameId`·`m_name` 으로 바꿨다 - 파일 형식(`Name:`)은 그대로다.
  **태그.** `GameObject` 에 `NameId m_tag` 와 `GetTag`·`SetTag`·`GetTagId`·`SetTagId`·`CompareTag` 가 있다. 오브젝트마다 하나이고 빈 글자는 "태그 없음"(`InvalidNameId`)이다 -
  인턴하지 않는다. `CompareTag` 는 글자를 정수로 바꿔 견준다. 스크립트는 `GameObjectHandle::GetTag`·`SetTag`·`CompareTag` 로 쓴다(무효 핸들은 로그를 남기고 빈 글자·거짓).
  목록에 없는 태그도 받는다 - 목록은 에디터가 고르는 칸이고, 목록에서 지운 태그를 단 오브젝트가 깨지면 안 된다.
  **저장.** 캔버스·레이어 에셋 파일은 태그가 있을 때만 `Tag: Enemy` 를 적는다(없으면 없음으로 읽는다, 형식 판 그대로). 복사·붙여넣기·지우고 되돌리기의 스냅숏(`ObjectSnapshotEntry::tag`)도 든다.
  **목록.** `.jproject` 의 `Tags` 가 프로젝트의 태그 목록이다(`ProjectFile::tags`, 로케일 목록과 같은 모양 - 비어 있으면 적지 않는다). 프로젝트 설정 창에 `태그` 절이 있다.
  **사용자가 태그를 더하는 길**(사용자가 짚은 고민). 인스펙터 머리의 `태그` 칸(이름 아래)이 `태그 없음` · 목록의 태그들 · `태그 추가...` 를 보인다. `태그 추가...` 를 고르면
  그 자리에 이름 칸이 뜨고 Enter(또는 `추가`)로 목록에 더하면서(`EditorApplication::AddProjectTag` - 파일로 연 프로젝트면 파일에 쓴다) 고른 오브젝트에 바로 단다.
  프로젝트 설정까지 가지 않아도 된다. 다는 것은 `SetObjectTagCommand`(고른 것이 모두 같은 태그, 되돌리면 각자 제 태그)라 되돌릴 수 있고, 목록에 더한 것은 프로젝트 설정이라
  되돌리기와 따로 남는다(입력 레이어·로케일 목록과 같다). 목록에서 지운 태그를 단 오브젝트는 칸에 그 태그를 그대로 보인다.
  **시험.** `TestTheTagList`(프로젝트 파일 읽기·다시 쓰기·없던 파일에 붙이기), `TestATagIsSavedOnlyWhenSet`(캔버스 파일·`CompareTag`·빈 글자),
  `TestTaggingAnObjectFromTheInspector`(실제 창에서 `태그 추가...` → 이름 → Enter 로 목록과 오브젝트에, 되돌리기 한 번, 목록에서 고르기·`태그 없음`, 붙여넣기가 태그를 지킴, 파일).
  변이 둘(붙여넣기 때 태그를 되살리지 않기·캔버스 읽기에서 태그 빼기)을 잡았다.
  `[열림]` 태그로 오브젝트를 찾는 스크립트 길(`FindWithTag` 같은 것)은 아직 없다 - 캔버스가 태그별 목록을 들지 정해야 한다.

- **D-296. 같은 레이어·같은 `renderOrder` 끼리의 그리는 차례는 숨은 필드 `drawSequence` 이고, 오브젝트 메뉴의 `순서` 가 앞으로·맨 앞으로·뒤로·맨 뒤로 옮긴다.**
  (2026-10-06, 사용자 지시: "같은 Z오더끼리의 스프라이트 간 앞으로 보내기, 맨 앞으로 보내기 등이 있어야함". 저장 자리는 사용자가 골랐다 - 계층 창 차례를 따르는 안 대신
  "숨은 순번 필드를 새로 둠". Updates: D-46·D-54(정렬 키가 같을 때 견주는 차례에 `drawSequence` 가 `sourceId` 앞에 선다), ProjectRule §1·§9 의 정렬 조항.)
  **필드.** `SpriteRenderer2D`·`Text2D` 에 `JBRO_FIELD(Int32, drawSequence, Hidden()) = 0` 이 있다. 저장되고(캔버스 파일에 `drawSequence: -1`) 스크립트에서 읽고 쓸 수 있으며
  인스펙터에는 줄이 없다. 큰 것이 위다. 정렬 키의 예약 16 비트에 넣지 않고 키가 같을 때 견준다 - 스크립트가 주는 값은 16 비트를 넘는다.
  **리플렉션.** `Attribute::Hidden()` 을 새로 두었다 - `FieldAttributes::visible`·`PropertyEditInfo::visible` 이 거짓이면 인스펙터가 그 줄을 건너뛴다. 저장(`serialize`)과는 따로다.
  **차례를 옮기는 규칙**(`EditorActions::MoveDrawOrder`, `Source/DrawOrder.cpp`). 오브젝트의 묶음은 첫 `SpriteRenderer2D`(없으면 첫 `Text2D`)의 레이어와 `renderOrder` 다.
  같은 레이어에서 그 `renderOrder` 로 그리는 스프라이트·텍스트를 렌더러가 견주는 차례(`drawSequence`, 그다음 컴포넌트 번호)로 세우고, 그 오브젝트의 것들을 한 덩어리로 옮긴다 -
  앞으로는 바로 위의 남의 것 하나를 넘고, 맨 앞은 묶음의 맨 위다. 옮긴 뒤 **묶음 전체를 맨 위 0, 아래로 -1 씩** 다시 매기고, 바뀐 것만 `SetPropertyCommand` 로 써서
  `CompoundCommand` 하나로 낸다(되돌리기 한 번). 맨 위가 0 이라 새로 만든 것(0)은 맨 위와 겨뤄 번호가 커서 그 위에 선다 - "나중에 만든 것이 위" 가 순서를 바꾼 뒤에도 그대로다.
  이미 끝이면 회색이고 까닭(`이미 맨 앞에 있습니다`)을, 그리는 컴포넌트가 없으면 `순서를 바꿀 SpriteRenderer2D·Text2D 가 없습니다` 를 말한다. 여럿을 골랐어도 우클릭한 것(단축키면 주된 선택) 하나만 옮긴다.
  **행동과 메뉴.** 행동 넷 `object.bring_forward`·`object.bring_to_front`·`object.send_backward`·`object.send_to_back` 이 오브젝트 메뉴의 `순서` 하위 메뉴(복사·붙여넣기 묶음 뒤)에 선다.
  기본 조합은 포토샵·파워포인트와 같은 Ctrl+] · Ctrl+Shift+] · Ctrl+[ · Ctrl+Shift+[ 다. 버튼 판정(`Button2DSystem`)도 `renderOrder` 다음에 `drawSequence` 를 본다 - 그린 것과 눌리는 것이 같다.
  캔버스 뷰의 집기는 원래 넓이가 작은 것이 이기는 규칙이라 차례를 보지 않는다(그대로).
  **시험.** `TestRenderWorldCollection` 에 같은 키에서 `drawSequence` 가 `sourceId` 보다 먼저인 경우를, `TestBringingAnObjectForwardReordersItsDrawing` 에 끝에서 막힘·그리는 것 없음·
  앞으로 한 칸(바로 위 하나만 넘음, 다른 `renderOrder` 는 그대로)·되돌리기 한 번·맨 뒤로·계층 줄 우클릭 `순서` → `맨 앞으로 가져오기`·인스펙터에 줄 없음·캔버스 파일에 적힘을 넣었다.
  변이 셋(정렬이 차례를 무시·앞으로 한 칸을 두 칸으로·인스펙터 숨김 빼기)을 잡았다. 필드 수를 고정한 `BuiltinComponentPropertyTests` 를 14·23 으로 고쳤다(전체 시험이 잡았다).

- **D-295. 게임 뷰는 시뮬레이션 뷰다 - 화면 글자·로컬라이징 키·패널 종류 이름·클래스·함수·멤버를 모두 바꾼다.**
  (2026-10-06, 사용자 지시: "게임뷰가 아니라 시뮬레이션 뷰임. 이름 다 바꿔. 클래스명도". Updates: D-63·D-130·D-131·D-178·D-214·D-243 의 이름 - 내용은 그대로다.)
  **바뀐 이름.** 패널 `GameViewPanel` → `SimulationViewPanel`(파일도), 패널 종류 이름 `Game` → `Simulation`(`FindPanel`·창 이름), `GameView` 가 든 모든 식별자
  (`EngineInstance::SetGameViewTarget`·`Renderer` 의 게임 뷰 타깃·`DebugDrawSystem::SetGameViewVisible`·`EditorApplication::GetGameViewTexture`·`ReportGameView`·`SetGameViewDebugDraw`·
  멤버 `m_gameView*`·시험 이름)이 `SimulationView` 로, 로컬라이징 키 `panel.game` → `panel.simulation`, `game_view.*` → `simulation_view.*`,
  `menu.simulation_game_debug_draw` → `menu.simulation_view_debug_draw`. 보이는 글자는 `시뮬레이션 뷰` / `Simulation`(탭), `Simulation View`(문장 안)다.
  `SetGameDebugDrawVisible` 처럼 **게임 자체**를 뜻하는 `Game` 은 그대로 둔다. 기존 엔진의 이름(`CGameViewTool`·`Main/GameView/`·`GameView->Focus()`)은 그쪽 이름이라 그대로다.
  문서는 `ProjectRule.md`·`CLAUDE.md`·도면·계획서·이 파일의 남은 일 절을 바꿨고, **Decisions 의 옛 항목은 적힌 그대로 둔다**(그때의 이름이다).
  **옛 창 배치.** `.layout.ini` 는 창을 `[Window][Game]` 으로, 도크 칸이 고른 탭을 그 이름의 해시(`Selected=0x…`)로 적는다. 그대로 읽으면 시뮬레이션 뷰가 적힌 자리를 못 찾아
  떠 있는 창으로 나오므로, `RestoreEditorLayout` 이 파일을 읽어 두 곳을 새 이름으로 바꾼 뒤 `LoadIniSettingsFromMemory` 로 넘긴다.
  **시험.** `TestTheEditorSessionSurvivesReopening` 이 저장된 배치의 `[Window][Simulation]` 을 `[Window][Game]` 으로 되돌려 둔 뒤 다시 열어도 시뮬레이션 뷰가 도크에 붙는지 본다.
  바꾸기를 빼는 변이를 잡았다. 패널 이름을 쓰는 시험 여덟(패널 표·포커스·입력·재생·숨김 오브젝트·카메라 없음)이 새 이름으로 통과한다.
  ~~`[열림]` GitHub 위키의 "게임 뷰" 글자는 로컬 사본이 없어 아직 못 바꿨다.~~ → D-431 로 위키가 없어졌다.

- **D-294. 인스펙터의 컴포넌트 머리를 끌어 놓아 순서를 바꾼다 - 메뉴의 위로·아래로와 같은 `MoveComponentCommand` 하나다.**
  (2026-10-06, 사용자 지시: "컴포넌트도 드래그해서 순서 바꿀 수 있게 해야함". Updates: 없음 - 순서가 스크립트 실행 순서라는 D-45 는 그대로다.)
  **손짓.** 머리를 끌면 타입 이름표가 따라온다. 같은 오브젝트의 다른 머리 위에서는 마우스가 머리의 위 절반이면 그 머리 앞, 아래 절반이면 뒤에 끼울 선이 서고,
  놓으면 옮긴다. 제자리(바로 앞뒤)에는 선을 긋지 않고 커맨드도 내지 않는다. 다른 오브젝트에서 온 꾸러미는 받지 않는다.
  **꾸러미.** 새 종류 `Widget::DragKind::InspectorComponent`(`JBRO_INSPECTOR_COMPONENT`)에 에디터 오브젝트 번호와 슬롯 번호를 싣는다 - 주소가 아니다(D-72).
  끌기·받기는 머리(`CollapsingSection`) 바로 뒤에 붙인다. 끌기 이름표의 툴팁 창이 닫히면 직전 항목이 머리로 돌아오므로 그 뒤의 우클릭 메뉴는 그대로 머리에 붙는다.
  **자리 셈.** `ComponentDropSlot(from, target, before)`(`ComponentCommands.h`)가 끌어 온 것이 빠진 뒤의 번호로 `to` 를 낸다 - 뒤쪽 머리 앞에 놓으면 한 칸 당겨진다.
  접힌 머리 위에 0.7 초 머물면 ImGui 의 끌기 머묾 규칙으로 펼쳐진다(트리 마디 기본 동작, 따로 막지 않았다).
  **시험.** `TestDraggingAComponentHeaderReordersIt`: 자리 셈 다섯 경우, 실제 창에서 `Transform2D` 머리를 `SpriteRenderer2D` 머리의 아래 절반에 끌어 놓으면 순서가 바뀌고
  되돌리기 한 칸이며 되돌리면 돌아온다. 놓기 처리를 막는 변이를 잡았다.

- **D-293. 컴포넌트 머리의 메뉴 단추는 바탕을 칠하지 않고, 레이어 이름은 오브젝트처럼 인스펙터에서만 고친다.**
  (2026-10-06, 사용자 지시: "컴포넌트의 우측 점세개 버튼의 경계가 보이는게 싫음. 배경을 투명하게", "왜 레이어는 우클릭하면 이름 바꾸는거 있고 오브젝트는 아님? -> 일관성있게 아예 없게 ㄱㄱ
  인스펙터에서 바꿀 수 있음". Updates: D-278(머리 메뉴 단추의 모양), D-183(레이어 이름 칸의 자리와 그 회귀 테스트).)
  **단추.** `Widget::IconButton::Flat()` 을 더했다 - 쉬는 동안 `ImGuiCol_Button` 을 투명으로 두고, 마우스를 올리거나 누르면 평소 색으로 칠한다. 컴포넌트 머리의 `##component_menu` 가 쓴다.
  머리 색 위에 단추 색 네모가 얹혀 경계가 보이던 것이 없어진다. `Selected` 가 켜져 있으면 그쪽이 이긴다(켜진 상태를 칠해야 하므로).
  **레이어 메뉴.** 계층의 레이어 우클릭 메뉴에서 이름 칸(`##layerName`)과 그 상태(`m_renaming`·`m_renameText`)를 뺐다. 이름은 레이어를 골랐을 때의 인스펙터 칸(D-279)이 고친다 -
  오브젝트 줄의 메뉴에는 처음부터 이름 칸이 없었다(D-142). 편집이 끝날 때 커맨드 하나(D-183)는 인스펙터 칸이 이미 지킨다.
  **시험.** `TestRenamingALayerIsOneCommandNotOnePerLetter` 가 바뀌었다: 레이어 줄 우클릭 메뉴에 `##layerName` 이 **없고**, 줄을 눌러 고른 뒤 인스펙터 `##layer` 표의
  `##layerName` 에 석 자를 치는 동안 되돌리기 더미가 그대로이며, Enter 에 한 칸, 한 번 되돌리면 원래 이름이다. 단추 바탕은 모양이라 시험이 없다.

- **D-292. 시험 묶음은 이름으로 골라 돌리고(`JBRO_TESTS`), 묶음마다 걸린 시간을 찍는다 - GPU 기반 검증은 기본으로 켜 둔 채 `JBRO_GPU_VALIDATION=0` 으로만 끈다.**
  (2026-10-06, 사용자: 전체 시험이 20 분이라 "내 컴이 너무 힘들어해", "시험 자체를 좀 어캐 해버ㅏ야할거같아", 제안(골라 돌리는 장치를 정식으로·GPU 기반 검증과
  VSync 를 재 보고 정함·느린 묶음을 고침)에 "해봐". Updates: D-244(골라 돌리는 환경 변수는 이제 임시 훅이 아니라 정식 장치다), D-64(GPU 기반 검증을 끄는 길이 생겼지만
  기본은 그대로다).)
  **장치.** `Tests/TestMain.cpp` 의 `if (RunXTests() != 0)` 사슬 85 개를 `RunSuite("X", &RunXTests)` 로 바꿨다. `JBRO_TESTS` 가 비면 모두 돌고, 쉼표로 나눈 조각 중 하나라도
  묶음 이름(`Run` 과 `Tests` 를 뺀 것)에 들어 있으면 그 묶음이 돈다(`JBRO_TESTS=Light2D,EditorGuide`). 고른 것만 돌았으면 끝 줄이 `selected tests passed (N suites).` 이고
  `all tests passed.` 는 전체가 지났을 때만 나온다. 맞는 묶음이 없으면 실패다. 묶음마다 `[suite] 이름 초` 를 찍는다 - `std::cout` 의 정밀도를 바꾸지 않도록 글자로 만든다
  (처음에 `std::setprecision` 이 남아 뒤 시험들이 찍는 숫자가 `8e+02` 로 뭉개졌다). `EnableD3D12ValidationForProcess(gpuBased)` 가 GPU 기반 검증을 고르고 `TestMain` 은
  `JBRO_GPU_VALIDATION=0` 일 때만 끈다.
  **잰 것(Idle 우선순위, Debug).** 전체 501 초 가운데 `EditorApplication` 이 426.7 초(85%)이고 다음이 `AudioIntegration` 11.0·`TextRender` 10.8·`AudioMixer` 8.8 초다 - 나머지
  62 묶음이 합쳐 44 초다. 짐작했던 두 원인은 작았다: `EditorGuide` 묶음(에디터 35 번)이 37.8 초에서 GPU 기반 검증을 끄면 32.1 초, 에디터 엔진을 `Immediate` 로 그리면
  35.0 초다. 그래서 D-64 의 기본값과 에디터의 VSync 는 그대로 두고, 다음 일은 `EditorApplication` 안의 시험을 하나씩 재 무거운 것을 고치는 것이다(시험마다 에디터를 띄우는
  비용과 마우스로 2~3 픽셀씩 훑으며 프레임마다 그리는 도우미가 의심이고, 재지 않았다).
  **함께 나온 결함.** 가이드가 가리키는 칸이 조금이라도 보이면 굴리지 않아(`IsItemVisible`), 목록 끝에 반쯤 걸친 칸의 구멍이 목록 밖에 걸렸다. 컴포넌트 둘(D-291)이 늘어
  `EditorApplication` 뒤의 가이드 시험(`the item is in the open list`)이 실패하면서 드러났다 - 따로 돌리면 목록의 스크롤 최대값이 156 이고 그 뒤에 돌리면 303 이라 앞 시험들이
  전역 컴포넌트 표에 무언가를 남긴다(`[열림]` 무엇인지는 보지 않았다). 이제 칸이 창 안에 다 들어오지 않으면 굴린다(`GuideFocus.cpp` 의 `IsWhollyInWindow`, 창보다 큰 칸은
  보이기만 하면 된다). 위젯 시험 `TestTheGuideScrollsAHalfHiddenTargetIntoView` 가 높이 100 목록의 아래 경계에 걸친 단추로 재며, 고치기 전에는 실패했다.
  `EditorApplication` 뒤의 가이드 묶음도 통과한다.
  **에디터 시험의 항목 찾기(사용자 확인: ImGui 의 시험 훅을 켠다).** `EditorApplication` 의 118 시험을 하나씩 재니 `TestEditorSettingsRemapsAShortcutByPressingAKey` 하나가
  155 초(묶음의 28%)였고 10 초가 넘는 12 개가 합쳐 367 초였다. 원인은 찾기 도우미(`FindItemAnywhereInWindow`)가 창 폭의 5% 마다 위에서 아래로 2 픽셀씩 마우스를 옮기며
  **한 칸마다 에디터 한 프레임을 그린 것**이다. `imconfig.h` 에 `IMGUI_ENABLE_TEST_ENGINE` 을 켜고 에디터에 `Widget::ItemLocator` 를 두었다 - 시험이 지켜볼 Id 를 정하면
  다음 프레임에 ImGui 가 그 항목을 더할 때(`ImGuiTestEngineHook_ItemAdd`) 창의 클립 영역과 겹친 사각형을 적는다. 지켜보지 않는 동안 ImGui 는 항목마다 참거짓 검사 하나만 한다.
  기즈모 손잡이처럼 `ItemAdd` 없이 직접 판정하는 것은 `ItemLocator::Report` 로 제 사각형을 알린다(처음에는 기즈모 시험이 "x 손잡이가 화면에 없다" 로 실패했다).
  찾기 도우미는 받은 자리의 가운데에 마우스를 한 번 올려 정말 가리켜지는지 보고, 자리를 받지 못했거나 가리켜지지 않으면 예전처럼 훑는다 - 시험이 보는 것은 그대로다.
  결과(Idle 우선순위): `EditorApplication` 560.8 초 → 206.9 초(전체 시험 안에서는 195.4 초), 그 시험 하나는 155 초 → 상위 15 밖, 전체 시험 526 초 → 310 초이고 모두 통과한다.
  `[열림]` 아직 10 초가 넘는 것은 구조체 원소(16 초)·컴포넌트 훅(15 초) - 이 둘은 인스펙터를 훑는 다른 도우미(`ScanInspector` 등)를 쓴다.

- **D-291. 2D 라이팅은 뷰마다 RGBA16F 라이트맵 한 장이고, 빛을 받는 레이어의 스프라이트가 제 픽셀 자리에서 그것을 곱한다 - 그림자는 `ShadowCaster2D` 모양의 변을 밀어낸다.**
  (2026-10-06, 사용자 지시 "라이트 작업", 타입은 "엔진 제공 타입만"(D-290). 설계 질문에 사용자가 고른 것: 컴포넌트는 `Light2D` + `ShadowCaster2D`, 그림자는 도형 기반,
  렌더 패스 그래프보다 라이팅을 먼저. 빛을 받는 레이어는 처음에 "라이트가 속한 레이어만" 을 물었고, 횃불(캐릭터 레이어)이 바닥 레이어를 비추지 못하는 것과
  레이어마다 라이트맵이 드는 것을 듣고 "lit ㄱㄱ" - 레이어마다 `lit` 이고 라이트는 빛을 받는 모든 레이어를 비춘다. 사용자가 짚은 것: 라이트마다 대상 레이어를
  고르는 것도 레이어를 차례로 그리므로 앞 레이어의 라이트맵을 이어 쓰면 크게 비싸지 않다(필요해지면 그 길로 더한다).)
  계획은 [lighting2d-plan.md](./lighting2d-plan.md). 기존 엔진(`RenderWeave`)의 구조와 틀렸던 것 L1~L8(첫 카메라로만 그린 가림막 맵·8 비트 거리·각도 이음매·노출 없는
  톤맵·쓰이지 않는 `ShadowLength`·Vulkan 에서 꺼짐·레이어별로 끌 길 없음·가림막 안의 라이트)이 §1 이다.
  **1 단계(렌더러).** `Renderer::SubmitLight2D(Light2DSubmit)` 가 뷰 안에서 라이트를 받는다 - `Global` 은 색을 뷰의 환경광에 더하고, `Point`·`Spot` 은 담는다(`RendererConfig::maxLights2D`,
  기본 1024, 넘치면 버리고 센다). `SetSpriteLighting(Bool)` 사이에 낸 스프라이트가 빛을 받는 구간이다(레이어 묶음처럼 번호 구간으로 적고 구간 경계에서 드로우 묶음이 끊긴다,
  `EndView` 가 닫는다). 빛을 받는 구간이 있고 라이트를 받은 뷰는 메인 패스 **전에** 타깃과 같은 크기의 RGBA16F 라이트맵을 환경광으로 지우고 라이트를 인스턴스 드로우 한 번으로
  `One·One` 더한다(`BuiltinLight2D.hlsl`, 라이트 사각형은 바깥 반지름을 덮는 단위 쿼드). 빛을 받는 구간은 픽셀 셰이더 `PSLitMain`(스프라이트·SDF 텍스트)이 라이트맵을 제 픽셀
  자리에서 `Load` 해 색에 곱한다 - **따로 합성하지 않는다**: 레이어 묶음(D-279)·아래 그림 블렌드(D-283) 안에서도 순서가 그대로 맞고, 톤맵이 없어 빛 1 아래의 흰색은 흰색이다(L4).
  감쇠는 안쪽 반지름까지 다 닿고 바깥 반지름에서 0 인 smoothstep, 스포트는 축에서 잰 **각도**가 안쪽 반각까지 다 닿고 바깥 반각에서 0 인 smoothstep 이다(처음에는 각의 cos 를
  따라 시험이 잡았다). 라이트맵은 레이어 타깃과 같은 자리(`LayerTargetRole::LightMap`)라 처음 보는 크기는 그 프레임에 빛 없이 그리고 다음 프레임 전에 선다(`viewsWithoutLightMapCount`).
  라이트가 하나도 없는 뷰는 빛을 받는 구간도 그대로 그린다(라이팅 꺼짐). 깊이가 달린 뷰(3D)는 라이팅을 보지 않는다. 새 통계 `light2DCount`·`droppedLight2DCount`·`litViewCount`.
  **RGBA16F 는 처음 실측했다** - 세 백엔드 모두 렌더 타깃·블렌드·`Load` 가 된다. **Vulkan 백엔드는 진입점 이름을 `VSMain`·`PSMain` 으로 고정해 묻는다**(`VulkanPipeline.cpp`) -
  한 파일의 둘째 진입점(`PSLitMain`)은 SPIR-V 를 구울 때 `-fspv-entrypoint-name` 으로 이름을 바꾼다(`Compile.ps1`, 기존 모듈은 바이트가 같다). 처음에는 Vulkan 에서만 파이프라인 생성이
  실패했다. 렌더러의 파이프라인은 13 → 16 이다(`RendererContractTests`).
  검증: `Light2DPixelTests.cpp` 세 시험을 세 백엔드에서 - 점 라이트와 환경광(첫 프레임 빛 없음·안쪽 반지름·반지름 사이 감쇠 두 곳·바깥은 환경광·빛을 끈 스프라이트·라이트 없는 뷰),
  스포트(축·안쪽 각·각 사이·옆·뒤), 겹친 라이트 1.4 가 회색 0.5 를 0.7 로(8 비트면 0.5)·불투명도 50% 레이어 안의 빛을 받는 스프라이트·빛을 받는 SDF 텍스트. 기대값은 시험이 계획서의
  뜻으로 따로 세운 식이고, 검증 레이어를 켜고 오류 0 을 본다. 셋째 시험은 라이트맵이 선 뒤의 한 프레임을 제출부터 `EndFrame` 까지 CRT 할당 훅으로 재
  0 을 본다(라이트 패스에 할당을 넣는 변이를 잡는다). 뮤테이션 10/10(8 비트 라이트맵 - 파이프라인 포맷 불일치의 검증 오류로 먼저 잡혔다, 빛을 받는 파이프라인 안 씀·라이트
  안 그림·환경광 없음·구간 무시·구간에서 묶음 안 끊음·스포트를 점으로·안쪽 반지름 무시·라이트 없는 뷰에도 라이트맵·셰이더의 cos 감쇠).
  **2 단계(프레임워크).** 컴포넌트 `Light2D`(렌더링 갈래, 필드 `type`(`Global`·`Point`·`Spot`)·`color`·`intensity`·`innerRadius`·`outerRadius`·`innerAngle`·`outerAngle`,
  각도는 `Degree`, 수는 `Float`)를 `Light2DSystem`(스프라이트 추출과 같은 차례 400)이 렌더 월드의 라이트 칸(`Light2DRenderItem`, 렌더러의 `GetLight2DLimit` 만큼 프레임 밖에서
  잡는다)에 담는다. 방향은 오브젝트의 +x(월드 행렬의 첫 행)이고, 감춘 레이어·화면 레이어의 라이트와 자리가 없는 `Point`·`Spot` 은 담지 않는다. 브리지(`PushLights`)는 색에
  세기를 곱해 월드 뷰와 캔버스 뷰(월드 보기)에 내고, 게임 화면에서는 라이트를 놓인 레이어의 패럴랙스만큼 옮긴다. 스프라이트·글자 아이템은 레이어의 `lit` 을 싣고(`layerLit`),
  브리지가 그 경계에서 `SetSpriteLighting` 을 바꾼다 - 선택 외곽선의 마스크·레이어 썸네일·화면 레이어는 빛을 보지 않고, 뷰 끝에서 닫아 포커스 막·디버그 선은 빛을 받지 않는다.
  레이어는 `Layer::IsLit`·`SetLit`(기본 참)을 들고 캔버스 파일·레이어 에셋에 끈 것만 `Lit: false` 로 적는다. 에디터는 레이어 인스펙터의 월드 레이어에 "라이팅 사용"
  (`inspector.layer_lit`, 칸 아래 툴팁)을 두고 `SetLayerLitCommand` 로 바꾼다. 레이어를 지웠다 되살리기와 레이어 에셋 넣기의 다시 하기도 `lit` 을 뜬다.
  ProjectRule 의 "조명은 레이어를 모른다"(D-286)를 고쳤다 - 2D 라이트는 놓인 레이어의 패럴랙스를 받는다.
  검증: `Light2DFrameworkTests.cpp`(세 백엔드, 프레임워크를 통째로) - 점 라이트가 색 × 세기를 환경광에 더함·멀리는 환경광·빛을 받지 않는 레이어는 흰색 그대로·돌린 스포트가
  위를 비춤·옆은 어두움·감춘 레이어의 라이트는 꺼짐·캔버스 뷰도 같은 빛·패럴랙스 레이어의 라이트가 그 레이어와 함께 옮겨짐. 캔버스 파일(`Lit: false` 적고 되읽음·기본은
  안 적음·레이어 에셋도), 레이어 커맨드(끄기·되돌리기·다시 하기·같은 값은 편집 아님·지웠다 되살려도 꺼진 채). 뮤테이션 12/12(시뮬레이션 뷰 빛 안 받음·레이어 `lit` 무시·감춘 레이어
  라이트 - 감춘 라이트의 기본 반지름 5 가 점 라이트 자리까지 밝혀 그 검사에서 먼저 잡혔다, 스포트 방향 무시·세기 무시·라이트 패럴랙스 무시·캔버스 뷰 빛 안 받음·파일 안 적음·
  안 읽음·되살리기에서 잃음·되돌리기 무시·스프라이트 아이템의 `lit` 무시). `[열림]` `Text2DSystem` 이 싣는 `layerLit` 은 시험에 글자가 없어 재지 않았다.
  전체 시험에서 기존 기대값 둘을 고쳤다: 기본 시스템 수 7 → 8(`RendererContractTests`), 그리고 "엔진에 없는 컴포넌트" 의 예로 `Component::Light2D` 를 쓰던 캔버스 파일
  시험은 생기지 않을 이름(`Component::NoSuchProbeComponent`)으로 바꿨다.
  **3 단계(그림자).** 렌더러는 뷰 안에서 그림자 변(`SubmitShadowEdges2D(ShadowEdge2D)`, 월드, 닫힌 모양은 시계 반대 방향 감김이라 바깥 법선이 오른쪽)을 받는다
  (`maxShadowEdges2D` 기본 16384). `Light2DSubmit::castShadows` 인 라이트는 업로드가 뷰 안에서 그림자 없는 라이트 뒤로 옮겨 하나씩 그린다: 그림자 마스크(RGBA8,
  `LayerTargetRole::ShadowMask`)를 지우고 그 뷰의 변을 인스턴스로 라이트에서 밀어내 칠한 뒤(`BuiltinShadow2D.hlsl`, 먼 사본은 바깥 반지름의 두 배), 마스크를 `Load` 해
  깎으며 그 라이트 하나를 라이트맵에 더한다(`PSShadowedMain`). 라이트를 향한 변은 밀어내지 않아 가림막 안쪽이 밝다 - `selfShadow` 인 변만 민다(기존 L8). 변을 미는
  것이라 화면 밖 가림막도 그림자를 드리우고(기존 L1), 해상도·이음매가 없다(L2·L3). 마스크도 프레임 밖에서만 만들어 처음 보는 크기는 그 프레임에 그림자 없이 더한다
  (`shadowedLight2DCount`·`unshadowedLight2DCount`). 그림자 변이 없는 뷰의 라이트는 그림자 없는 라이트와 같다. 파이프라인 16 → 18.
  프레임워크는 컴포넌트 `ShadowCaster2D`(`shape`: `Collider`·`Sprite`, `selfShadow`)와 `Light2D::castShadows` 를 더했다. `ShadowCaster2DSystem`(차례 410, 스프라이트 크기가
  풀린 뒤)이 모양을 월드 변으로 편다 - 콜라이더는 물리와 같은 셈(크기를 곱한 로컬을 돌리고 옮김, 원은 큰 쪽 크기, 캡슐은 `MakeCapsuleInBox`, 꼭짓점이 모자란 폴리곤은 `size`
  상자, 체인과 점 없는 체인은 열린 선이라 늘 제 그늘), 스프라이트는 그려지는 사각형(크기·피벗을 스프라이트 추출과 같이 푼다). 감긴 방향은 넓이의 부호로 재 뒤집힌 크기(거울)까지
  바로잡는다. 꼭짓점을 차례로 셈해 내므로 임시 배열이 없다. 감춘 레이어·화면 레이어의 가림막은 담지 않는다. 브리지(`PushShadowEdges`)는 라이트처럼 게임 화면에서 가림막이
  놓인 레이어의 패럴랙스만큼 옮긴다.
  검증: 렌더러 시험(세 백엔드) - 셋째 프레임부터 그림자(첫째는 라이트맵, 둘째는 마스크가 없어 그림자 없이)·상자 뒤 어두움·옆과 앞 밝음·안쪽 밝음·같은 뷰의 그림자 없는 라이트는
  마스크와 무관·`selfShadow` 면 안쪽 어두움·`castShadows` 끄면 무관·화면 밖 라이트와 상자, 한 프레임 두 뷰가 각자의 변으로 그림자. 프레임워크 시험(세 백엔드) - 상자·원 콜라이더,
  스프라이트 사각형(스프라이트 자체는 밝음), 거울로 뒤집힌 폴리곤의 뒤와 안쪽, 감춘 레이어의 가림막, 패럴랙스 레이어의 가림막, `castShadows` 끄기. 뮤테이션 12/12. 처음 넷이
  살아남아 시험을 보강했다: 감김 검사는 시계 방향으로 적고 거울로 뒤집어 둘이 상쇄되는 바람에 비어 있었고, 감춘 레이어·가림막 패럴랙스·뷰마다의 변 오프셋은 시험이 없었다.
  가림막 패럴랙스 변이는 처음에 변의 한쪽 끝(`from.x`)만 바꿔 살아남았다 - 두 끝을 다 바꾸는 변이는 잡는다.
  **전체 시험은 3 단계에서 처음에 끝까지 돌지 못했다.** 첫 실행은 가이드 시험의 `the item is in the open list`(컴포넌트 목록의 SpriteRenderer2D 항목 자리)에서 멈췄고,
  둘째 실행은 사용자 컴퓨터의 부하 때문에 중간에 멈췄다. 앞의 것은 가이드의 결함이었고 D-292 에서 고쳤다 - 그 뒤 전체 시험이 모두 통과한다(310 초).
  **4 단계(부드러운 그림자).** `Light2D::shadowSoftness`(`Float`, 기본 0)와 `Light2DSubmit::shadowSoftness` 는 빛을 그 반지름(월드 단위)의 원판으로 본다 - 비율이 아니라 크기라
  가림막에서 멀수록 가장자리가 넓어지는 것이 저절로 나온다. 셰이더(`BuiltinShadow2D.hlsl`)는 변의 두 끝을 각각 원판에 닿는 선(다른 끝에서 먼 쪽)을 따라 밀어 사각형을
  반그림자까지 넓히고, 픽셀 셰이더가 그 픽셀에서 본 변의 각도 구간이 빛의 각도 구간(가운데 방향의 양쪽으로 `atan(반지름 / 거리)`)과 겹치는 몫을 마스크에 더한다.
  볼록한 모양에서 픽셀을 향한 변들은 서로 겹치지 않는 구간을 가려 몫을 더하면 모양이 가린 것과 같다(오목하면 한 구간을 두 번 세어 더 어두울 수 있다). 변 선의 라이트 쪽
  픽셀은 그 변이 가리지 않는다 - 라이트가 변의 선에 가까우면 넓힌 사각형이 그 선을 넘어오기 때문이다. 반지름 0 은 3 단계와 같은 사각형에 1 을 쓴다.
  **마스크를 RGBA8 → RGBA16F 로 바꿨다** - 이웃한 두 변이 원판을 나눠 가리면 두 몫을 더해 1 이 되어야 하는데, 8 비트면 이음매로 빛이 1/255 까지 샌다(밝은 라이트에서 보인다).
  푸시 상수는 정점 단계에만 닿으므로 변과 라이트는 정점 셰이더가 보간 없이 넘긴다. 상수 블록의 크기는 그대로다(빈 칸이던 `light.w` 에 반지름).
  검증: 렌더러 시험(세 백엔드) - 상자 바로 뒤와 먼 곳의 위쪽 가장자리에서 일부만 밝은 픽셀이 반지름 0 이면 0 과 0, 반지름 0.03 이면 4 와 11(시험 앞에 원판의 접선으로 셈한
  값과 같다)·그림자 가운데는 어두움·두 변이 원판을 나눠 가리는 자리도 다 가려짐·반그림자 너머는 다 밝음·라이트가 윗변의 선보다 조금 아래일 때 윗변 선의 라이트 쪽은
  오른쪽 변만 가려 0.2. 프레임워크 시험 - 컴포넌트의 `shadowSoftness` 가 가장자리를 번지게 하고 가운데는 어둡다. 뮤테이션 5/5(픽셀 셰이더가 반지름 무시·사각형 안 넓힘·변 선의
  쪽 검사 없음·반지름을 상수로 안 넘김·브리지가 반지름을 버림).
  **5 단계(에디터).** 캔버스 뷰가 고른 오브젝트의 `Point`·`Spot` 라이트에 바깥 반지름 원(진하게)·안쪽 원(옅게)을, 스포트는 원뿔 안의 호와 바깥·안쪽 각의 경계선을 그린다.
  손잡이는 넷이고 하나가 필드 하나를 고친다: 반지름 둘은 반지름 방향(스포트는 축, 점 라이트는 축에서 시계로 45 도 - 옮기기 기즈모의 x·y 손잡이 사이), 바깥 각은 바깥 원 위
  축의 왼쪽 반각, 안쪽 각은 오른쪽 반각이다. 반지름은 잡은 자리에서 반지름 방향으로 간 만큼 더하고(0~1000), 각은 축과 마우스가 이루는 각의 두 배다(0~360). 가운데에서
  16 픽셀 안의 반지름 손잡이는 16 픽셀에 그린다 - 안쪽 반지름 0 이 옮기기 기즈모의 가운데를 가리지 않는다. 끄는 동안은 필드에 바로 쓰고(미리 보기), 놓으면 끌기 전 값으로
  되돌린 뒤 `SetPropertyCommand` 하나로 쓴다(폴리곤 포인트 편집과 같다). 라이트 손잡이를 가리키거나 끄는 동안은 옮기기 기즈모가 마우스를 받지 않고, 손잡이를 눌렀다 놓은 것은
  고르기가 아니다. 콜라이더를 고치는 동안과 UI 보기에는 없다. 계산은 화면을 모르는 `LightGizmoModel`(에디터의 `Gizmo/`) 에 있고 축은 `Light2DSystem` 과 같은 셈(월드 행렬의 첫 행,
  크기는 빼고 거울은 뒤집힘)이다. 기존 엔진은 인스펙터에서 그 탭을 볼 때만 그렸고 끌 수 없었다.
  캔버스 뷰 도구 막대에 **라이팅 단추**(`##canvas_lighting`, 아이콘 MDI `lightbulb-outline`, "라이팅" / 툴팁 "2D 라이트로 비춰 보거나, 빛 없이 원래 색으로 봅니다")를 콜라이더 단추
  뒤에 두었다. 끄면 `EditorViewDesc::lighting` 이 거짓이 되어 브리지가 캔버스 뷰에 라이트와 그림자 변을 내지 않는다 - 빛을 받는 레이어도 원래 색이다. 시뮬레이션 뷰와는 따로다.
  검증: 모델 시험(축은 돌림을 따르고 크기는 빼고 거울은 뒤집음·`Global` 은 손잡이 없음·각 손잡이는 스포트만·손잡이 자리 다섯·반지름 끌기의 방향과 경계·각 끌기의 두 쪽과
  뒤쪽 360·가운데에서는 그대로·필드 이름). 에디터 시험 `TestTheCanvasViewDragsLightHandles`(실제 `EditorApplication`) - 점 라이트의 두 반지름 손잡이가 그 자리에 있음·옮기기
  기즈모의 x 손잡이는 그대로 잡힘·바깥 반지름 끌기가 1 유닛 늘리고 되돌리기 하나·고른 것 그대로·되돌리기·손잡이를 끌지 않고 눌렀다 놓으면 아무것도 안 바뀌고 고른 것도
  그대로·스포트의 두 각 손잡이와 끌기(90 도·60 도)·라이팅 단추가 캔버스 뷰 요청을 끄고 켬. 프레임워크 시험 - 라이팅을 끈 캔버스 뷰는 빛을 받는 레이어도 흰색.
  뮤테이션 5/5(브리지가 단추 무시·패널이 늘 켬·놓을 때 커맨드 안 씀·점 라이트 손잡이를 축에·손잡이 누르기가 고르기가 됨). 그 전에 돌린 여섯째(고르기를 막는 가드 빼기)는 살아남았다 - 고르기를 막는 "누른
  상태" 가 손잡이 위 검사·끌기 검사와 겹쳐 하는 일이 없었고 지웠다. 이어서 손잡이 위 검사를 빼는 변이도 살아남았는데, 시험이 앞의 끌기를 시작한 자리를 0.3 초 안에 다시
  눌러 ImGui 가 두 번 누르기로 읽었기 때문이다(두 번 누르기는 빈 곳에서 고른 것을 비우지 않는다). 그 시간을 기다리게 고친 뒤 잡는다.
  **실제 에디터에서 확인했다**: 솔루션 전체를 빌드하고 `JBroEditorHost` 로 라이트·환경광·그림자 상자가 있는 캔버스를 열어(창에 메시지만 부쳐 조작) 부드러운 그림자가 보이는 것,
  라이트를 고르면 원과 손잡이가 나오는 것, 안쪽 반지름 손잡이를 끌어 `innerRadius` 가 1 → 2.01 이 되는 것, 라이팅 단추를 끄면 흰 바닥이 그대로 보이는 것을 화면으로 봤다.
  **함께 본 것(이 브랜치와 무관)**: 캔버스 뷰 상태 줄의 카메라 값이 `-9255959…` 로 찍힌다 - `Float` 객체를 `snprintf` 의 가변 인자로 넘긴다(D-290 뒤로 main 에 있다). ~~따로 고친다.~~ D-304 에서 고쳤다.

- **D-290. 엔진 코드의 수와 참거짓은 엔진 값 타입(`Float`·`Int32`·`Int64`·`UInt32`·`UInt64`·`Bool`)으로 적는다 - 원시 타입은 경계에만 남기고, 숫자 칸은 `DragField<T>`·`SliderField<T>` 하나씩이다.**
  (2026-10-06, 사용자 지시: "DragValue<Int>랑 DragValue<Float>로 바꿔. 내부에서 constexpr로 분기 … 받는 타입은 오롯이 엔진 구현 타입", 이어서 리플렉션과 컴포넌트가 전부
  원시 타입이고 `Float`·`Int` 를 쓰는 곳이 Types 밖에 두 곳뿐인 것을 보고 "왜 이렇게 타입을 안지키는거야 … 이럴거면 타입 왜만드냐", 범위는 "왠만하면 바꿀 때 다 바꾸면 좋겠다",
  폭은 그대로(32 비트 필드는 `Int32`). 이름은 `DragValue` 대신 `DragField` - `Widget::SetDragValue`·`AcceptDropValue` 가 끌어 놓기의 값을 뜻해 헷갈리고, 위젯 계층은 `…Field` 로 끝난다.
  `InputBox<T>` 는 하지 않기로 했다(글자 칸은 `TextField` 하나이고 숫자 타자 칸은 `DragField` 가 이미 한다).
  Updates: D-289(▲▼ 는 그대로, 위젯 이름과 타입이 바뀐다), D-249(`Size`·`SizeU`·`SizeI` 의 성분이 `Float`·`UInt32`·`Int32`), D-247(각도 ↔ `Float` 변환 방향), D-241(수학 값 타입의 성분).)
  **규칙.** `ProjectRule.md` §10.5(수 타입과 경계)와 §11.1(숫자 칸). 원시 타입은 라이브러리·언어가 타입을 요구하는 **그 한 지점**에서만 쓴다(ImGui·stb·Vulkan·D3D·Winsock·
  miniaudio·CRT·표준 라이브러리의 인자와 콜백 시그니처, SPIR-V 낱말, 진입점, 비교 연산자의 `bool` 반환, 열거형 밑 타입). 식 안의 수 변환도 `static_cast<Float>` 같은 엔진 타입이다.
  (사용자 확인, 2026-10-06: "해당 라이브러리가 원하는 타입으로 줘야지", "라이브러리가 원하는 타입으로의 캐스팅은 허용", 식 안의 변환은 "Float로 바꿔야지".)
  **처음 판단의 잘못.** 처음에는 시험 DLL 의 `extern "C"` 내보내기·오디오 샘플 버퍼 전체·식 안의 변환 955 곳을 혼자 "경계" 로 정해 원시 타입으로 두었다. `extern "C"` 는 확인해 보니
  엔진 타입으로도 컴파일·실행된다(C4190 경고만 - 부르는 쪽이 C 일 때의 경고다). 변환이 깨진 파일을 고치는 대신 되돌리고 붙인 이름이었다. 셋 다 엔진 타입으로 바꿨다.
  **위젯.** `Widget::DragField<T>`·`SliderField<T>`(`Scalar.h`). `T` 는 `FieldNumber` concept(`Float`·`Int32`·`Int64`·`UInt32`·`UInt64`)이고 값은 생성자로 받아 CTAD 로 타입이 정해진다
  (`DragField("##count", count).Range(0, 10)()`). 범위는 `std::type_identity_t<T>` 로 받아 `0.0f` 리터럴이 추론을 흔들지 않는다. 타입마다 다른 ImGui 자료형(`S32`·`S64`·`U32`·`U64`·`Float`)·
  기본 형식(`%d`·`%lld`·`%u`·`%llu`·`%.2f`)·기본 끌기 속도는 `if constexpr` 로 가르고, `Format` 은 `Float` 에만 있다(`requires`). 다섯 타입을 `Scalar.cpp` 에서 명시적으로 인스턴스화한다.
  ▲▼ 의 한 칸은 위젯이 엔진 값에 직접 더하고, 부호 없는 값은 0 아래로 감기지 않는다. 옛 `DragInt`·`DragFloat`·`SliderInt`·`SliderFloat` 은 지웠고, 원시 `int` 로 옮겨 담아
  넘기던 호출(해상도·고정 스텝·물리 워커·프레임 번호)은 엔진 타입 필드를 바로 잡는다.
  **리플렉션.** `TypeDescriptorOf` 는 엔진 값 타입을 원시 타입의 이름(`float`·`int32`…)과 코덱으로 등록하고(값 타입은 원시 값 하나의 standard-layout 이라 객체와 첫 멤버가 포인터 상호 변환된다),
  같은 폭의 원시 타입은 **일부러 등록하지 않는다** - 저장 파일 형식은 그대로이고 `JBRO_FIELD(float, …)` 는 컴파일이 멈춘다.
  **값 타입 보강(실측으로 드러난 것).** 바꾸는 중에 기존 값 타입이 조용히 틀리던 자리가 나왔다.
  (1) `Int32 * 0.5f` 가 실수를 정수로 잘라 0 이었고 `count < 0.5f` 가 `count < 0` 이었다 → 정수 강타입과 실수를 섞으면 실수로 계산한다.
  (2) `uint64 * UInt32` 가 32 비트로 잘렸다(PCG32 의 곱) → 더 넓은 원시 정수와 섞으면 넓은 쪽으로 받는다. 같은 폭·좁은 리터럴은 강타입 폭 그대로다.
  (3) 부호가 다른 정수 비교 → `std::cmp_less` 따위로 값을 비교한다. 범위 없는 열거형(`ImGuiKey`, 플래그)과 문자 타입도 정수처럼 섞인다.
  (4) 비트 연산(`&`·`|`·`^`·`~`·시프트)과 `constexpr` 대입이 없었다. (5) `UInt32` → `UInt64` 같은 값을 잃지 않는 넓히기와 `Int32` → `Float` 가 암시로 되지 않았다.
  (6) 원시 값을 받는 대입 연산자(`Float::operator=(float)`, `IntegerType::operator=(T)`)가 암시 생성자와 겹쳐 `angle = radian`·`UInt64 = UInt32` 를 모호하게 했다 → 지웠다(생성자가 그 일을 한다).
  (7) 각도 ↔ `Float` 양방향 암시는 비교를 모호하게 한다 → 각도 → `Float` 만 암시, `Float` → 각도는 명시(`Radian(x)`).
  (8) `Log::Write` 가 C 가변 인자라 `Float` 를 넘기면 `%f` 가 쓰레기를 읽었다 → 템플릿으로 감싸 원시 값으로 내려 준다. `snprintf` 류 49 곳은 `.Get()` 으로 넘긴다
  (다시 빌드한 C4477 경고로 찾았다 - 그대로 두었으면 `.jproject` 에 버전과 해상도가 쓰레기로 적혔다). ImGui 의 형식 함수는 컴파일러가 검사하지 않아 손으로 찾았다(2 곳).
  (9) `Range(3, 7)` 이 `Int32`·`Float` 판 사이에서 모호했다 - 정수 리터럴이 둘 다로 암시 변환됐다. 처음에는 `int`·`float` 짝을 두었으나(사용자: "우리 엔진함수냐? 그럼 당연히 인자 타입도
  우리 엔진 타입으로") 지우고, 암시 변환을 **같은 종류끼리만** 허용했다: `Float` 는 실수에서, 정수 강타입은 같거나 좁은 정수·범위 없는 열거형에서. 좁히기·실수→정수·정수→`Float` 는 명시
  (명시적 생성자가 받는다). 그 결과 `Float x = 0;`·`Vector2{0, 0}`·`UInt32 n = sizeof(x)` 같은 자리가 컴파일 오류로 드러나 `0.0f`·`static_cast<UInt32>` 로 고쳤다(시험 코드에 수백 곳).
  `RandomService::UInt32()` 는 이름이 타입과 같아 클래스 안의 타입은 `JBro::UInt32` 로 적는다.
  `JBro::Min`·`Max`·`Clamp`(`Types/ValueMath.h`)를 새로 두었다 - 엔진 타입과 리터럴이 섞여도 엔진 타입으로 돌려준다.
  **DLL 반환 규약.** `Float`·`Bool`·정수 강타입은 생성자가 있는 클래스라 MSVC x64 가 **반환값을 메모리로** 넘긴다(원시 `float` 은 XMM0, `bool` 은 AL).
  시험이 시험 DLL 의 `extern "C" float JBroScriptProbe_GetDeltaTime()` 을 `JBro::Float (*)()` 로 불러 크래시가 났다(전체 시험이 `ScriptDLLLoaderTests` 에서 종료 코드 139).
  원인은 원시냐 엔진 타입이냐가 아니라 **양쪽 선언이 달랐던 것**이다. 시험 DLL 의 내보내기와 시험의 포인터 타입을 둘 다 엔진 타입으로 맞추고, C4190 은 그 파일에서만 까닭을 적어 껐다.
  권고(사용자에게 드림): DLL 경계는 `extern "C"` 진입점 하나와 공용 헤더의 함수 표로만 오가게 한다 - 시험 DLL 의 `JBroScriptProbe_*` 내보내기 스무 개도 시험용 함수 표 하나로 묶을 수 있다(아직 안 함).
  옛 헤더로 빌드한 게임 DLL 은 반환 규약이 달라 실리면 깨지므로 `ScriptModuleAbiVersion` 을 1 → 2 로 올려 싣지 않는다.
  **범위.** 엔진 모듈 전부와 시험, 별도 프로젝트 `JBroNetwork`(엔진 Core 헤더를 그대로 쓰므로 같이 옮겼다). 코드(주석·문자열 제외)에 남은 원시 수 타입 토큰은 약 9,500 개에서 1,623 개다 -
  그 뒤 식 안의 변환을 엔진 타입으로 바꿔 575 개로 줄었다(표준 템플릿 인자 115, `sizeof` 48, 값 타입·컨테이너 구현과 열거형 밑 타입 쪽 변환 46, 나머지는 위의 라이브러리 지점).
  오디오는 버퍼·위치 배열·스펙트럼·파형까지 `Float` 이고, miniaudio 가 정한 출력 버퍼(`void*` → `Float*`)와 노드 콜백의 `float**` 시그니처, `ma_sound_get_cursor_in_seconds` 의 출력만 원시다.
  **검증.** 솔루션 전체 다시 빌드, 위젯 시험 `TestEveryNumberTypeSpinsTheSameWay`(실수 `Step`·부호 없는 바닥·64 비트) 와 `static_assert` 로 원시 `float`·`int`·`double`·`std::uint32_t` 가
  숫자 칸에 닿지 않는 것. 음성 컴파일(스크래치 `cl /Zs`): `JBRO_FIELD(Float, …)` 는 통과, `float`·`int`·`bool` 은 `TypeDescriptorOf.h` 의 static_assert 로 실패.
  변이: 부호 없는 바닥을 빼면 시험이 잡는다. `Int64` 를 ImGui `S32` 로 그리는 변이는 **살아남는다** - 리틀 엔디언이라 위쪽 32 비트가 그대로 남아 값은 맞고, 보이는 숫자만 틀린다(화면 글자를 읽는 시험이 없다).
  전체 시험은 `TestNewProjectCreatesAndOpensIt`(main 에서도 실패하는 팝업 가운데 정렬, 따로 맡김)를 뺀 나머지로 돌렸다.
  첫 전체 시험은 `the size the view actually had` 에서 실패했다 - 시험이 `snprintf("%g", movedSize)`(`Float`)로 기대값을 만들고 있었다. C4477 을 고친 뒤 통과한다.
  네트워크 프로젝트 시험(`JBroNetwork.Tests`)은 `all network tests passed`.

- **D-289. 숫자 칸의 한 칸씩 올리고 내리기는 칸 안 오른쪽 끝에 위아래로 쌓은 ▲▼ 다 - 칸 옆의 −/+ 단추 둘을 없앤다.**
  (2026-10-06, 사용자 지시: "오른쪽에 - + 있는데, 그냥 인풋박스 내부 오른쪽 끝에 △▽ … 가로로 나열하지 말고 세로로 나열". Updates: D-278(숫자 칸 −/+ 아이콘 자리가 없어진다).)
  **모양.** `Widget::DragInt`·`DragFloat`(D-290 에서 `DragField<T>` 하나가 되었다)가 칸을 준 폭 그대로(폭이 없으면 남은 폭 전부) 그리고, 칸 오른쪽 끝 폭 0.7 줄 높이의 세로 띠를 위아래 반으로 갈라
  위는 ▲, 아래는 ▼ 를 그린다. 삼각형은 그리기 목록으로 직접 그린다(아이콘 글꼴을 타지 않는다). 평소에는 흐린 글자색, 마우스가 올라가면 그 반쪽이 단추 색으로 칠해지고
  삼각형이 글자색이 된다. 누르고 있으면 반복한다(`ImGuiItemFlags_ButtonRepeat`, ImGui `InputInt` 의 −/+ 와 같은 반복). 키보드 이동과 Tab 은 화살표를 건너뛰고 칸이 받는다.
  **겹침.** 칸을 `SetNextItemAllowOverlap` 으로 그린 뒤 화살표를 `ItemAdd`·`ButtonBehavior` 로 칸 위에 얹는다 - 배치를 밀지 않으므로 뒤에 `SameLine` 을 이어도 그대로다.
  겹침을 열지 않으면 칸이 마우스를 먼저 가져가 화살표가 눌리지 않는다(변이로 확인). 화살표를 그린 뒤 마지막 항목(`LastItemData`)을 칸으로 되돌린다 -
  부르는 쪽의 `IsItemDeactivatedAfterEdit`·툴팁·가이드 사각형이 칸을 본다. 전에는 마지막 항목이 `+` 단추였다.
  **Id.** 단추가 있을 때 `id` 아래에 `##drag`·`##up`·`##down` 이 쌓인다(전에는 `##minus`·`##plus`). 단추가 없으면(`StepButtons(false)`, 인스펙터의 값) 그대로 칸 하나다.
  **시험.** `TestTheNumberFieldSpinsWithStackedArrowsInsideIt`(EditorWidgetTests): 칸이 준 폭 160 을 그대로 쓰는가, 위 반쪽을 누르면 +1, 범위 끝에서 멈추는가,
  아래 반쪽은 −1, 칸 한가운데 누르기는 화살표가 아닌가, 그린 뒤 마지막 항목이 칸인가. 변이 둘(위아래 뒤바꾸기·겹침 열기 빼기)을 잡았다.
  실제 에디터 렌더(`TestTheInputSettingsDrawAndSave` 의 `JBRO_EDITOR_SHOT` 그림)에서 게임패드 번호 칸 안 오른쪽 끝에 ▲▼ 가 세로로 선 것을 봤다.
  **전체 시험.** `TestNewProjectCreatesAndOpensIt` 가 "the popup stands in the middle of the screen" 으로 죽는다 - 이 변경을 뺀 7bfd3cd0 에서도 같게 죽어 원래 있던 실패다
  (원인은 따로 본다). 그 시험 하나만 임시로 빼고 돌린 전체 시험은 `all tests passed.` 다.

- **D-288. 계층의 레이어 줄 앞에 레이어 썸네일이 있다 - 그 레이어만 게임 카메라로 그린 축소판이고, 계층 창이 그리는 프레임에 한 프레임 두 장씩 돌아가며 그린다.**
  (2026-10-06, D-286 와 같은 지시, [layer-plan.md](./layer-plan.md) §4. Updates: D-135(레이어 줄의 높이와 그림), D-279(레이어 줄), D-106(깊이 텍스처는 크기마다 하나).)
  **기존 엔진(조사).** `RenderLayerThumbnail` 이 게임 카메라로 그 레이어만 켜고(보임·불투명도·블렌드를 잠깐 바꿔) 불투명한 어두운 바탕(0.08·0.09·0.11)에 그렸고,
  `ImLayerHeader` 가 줄 높이 두 줄의 그림을 레이어 이름 앞에 얹었다. 요청을 프레임마다 비우는 줄이 빠져 레이어 창이 있는 동안 모든 레이어를 매 프레임 다시 그렸다.
  **설계.** 호스트: `IFramework::RenderLayerThumbnail(LayerThumbnailDesc)`(대상 텍스처·크기·레이어·바탕 색, 기본은 그릴 것 없음)과
  `EngineInstance::RequestLayerThumbnail`(한 프레임 `MaxLayerThumbnails` = 4 장, 프레임 밖에서만). 엔진은 편집 화면 뒤에 그리고, 썸네일이 실패해도 프레임은 실패하지 않는다.
  2D 는 게임 화면과 같은 셈(화면 기준·레터박스·패럴랙스, 화면 레이어는 화면 카메라)에 크기만 썸네일 것이고, 걸러 내기는 새 `SpriteFilterRule::layerOrder` 로 그 레이어만,
  합성은 하지 않는다. 카메라가 없으면 바탕만 지운다. 3D 는 `SubmitLayerViews` 에 한 레이어만(블렌드 표준·불투명도 1) 그리는 인자를 더했다. 레이어의 보임은 바꾸지 않는다 -
  렌더 추출이 숨긴 레이어를 건너뛰므로(§7) 숨긴 레이어는 새로 그리지 않고 지난 그림이 남는다.
  **렌더러 - 깊이 텍스처는 크기마다 하나다.** 3D 썸네일을 그리자 프레임이 실패했다(시험이 잡았다): 깊이 텍스처가 백버퍼용·텍스처용 두 칸뿐이라 게임 뷰(텍스처)와
  크기가 다른 텍스처 뷰가 한 프레임에 오면 칸을 지우고 프레임 안에서 새로 만들려 했고, 디바이스는 프레임 안에서 자원을 만들지 않는다(framework3d-plan §2). 에디터의 3D
  캔버스 뷰도 게임 뷰와 크기가 다르면 같은 길이다(같은 코드 경로로 본 것이고 실제 에디터로 재지는 않았다). 레이어 텍스처처럼 크기별 네 칸으로 바꿨다: 프레임 타깃의 깊이는
  `BeginFrame` 이 만들고, 처음 보는 크기의 뷰는 그 프레임에 메시·월드 텍스트를 빼고 그린 뒤(`viewsWithoutDepthCount`) 다음 `BeginFrame` 이 그 크기를 만든다. 300 프레임
  안 쓴 칸은 놓는다. 프레임은 버리지 않는다.
  **에디터.** 계층 창이 그리는 프레임마다 `RequestLayerThumbnails(줄 높이)` 를 부르고, 틱이 UI 를 닫은 뒤 엔진 프레임 전에 칸을 레이어와 맞춘다(지운 레이어의 칸은 놓고
  새 레이어는 텍스처를 만든다). 한 프레임 두 장, 아직 그리지 않은 레이어부터 그다음은 돌아가며. 창이 120 프레임 그리지 않으면 모두 놓는다(탭을 잠깐 바꾼 것으로는
  놓지 않는다). 크기(줄 높이 두 줄·프로젝트 해상도의 가로세로비)가 바뀌거나 캔버스를 다시 읽으면(레이어 번호가 처음부터) 모두 놓고 다시 그린다. 레이어 줄은 그림 높이로
  커지고, 그림은 그리기 목록에 얹어 끌기·우클릭이 줄에 남는다. 아직 그리지 않은 칸은 테두리만 있다. **놓는 텍스처는 다음 플러시에서 지운다** - 그 프레임의 계층 창이
  이미 그 텍스처를 그리기 목록에 얹었으므로 곧바로 지우면 UI 가 죽은 텍스처를 그려 프레임이 실패한다(전체 시험의 실행 멈추기가 잡았다: 멈추면 캔버스가 되돌아와 칸을 모두 놓는다).
  **검증.** 프레임워크 시험: 그 레이어만(다른 레이어·화면 레이어 없음), 블렌드 Additive·불투명도 0.25 인 레이어가 온전한 색으로, 패럴랙스 자리(x 16)에, 바탕은 썸네일 색,
  화면 레이어는 앵커 자리, 32 x 32 는 같은 그림이 줄어, 카메라가 없으면 바탕만. 둘째 프레임까지 그린다 - 썸네일이 합성한다면 합성 대상이 선 둘째 프레임에 드러난다(한 프레임만
  보던 처음 시험은 합성 뮤테이션을 놓쳤다). 3D(세 백엔드): 반 크기 썸네일의 첫 프레임은 깊이 없는 뷰 하나이고 프레임이 이어지며, 둘째 프레임부터 그 레이어 혼자의 색
  (Multiply·불투명도 0.5 무시)이 불투명 바탕 위에 있다. 디버그 레이어 오류 0. 에디터 시험: 틱 뒤에 레이어마다 다른 텍스처가 줄 높이·프로젝트 화면비(64 x 32)로 서고 레이어의
  초록이 가운데·모서리가 불투명 바탕, 지운 레이어의 칸은 없어지고 되돌리면 다시 그려지며, 실행을 멈춘 뒤에도 틱이 이어지고 되돌아온 캔버스에 다시 그려지며, 창을 닫으면 곧바로가 아니라 한참 뒤에 놓인다.
  뮤테이션 11/11(곧바로 지우기·레이어 거르기·합성·패럴랙스·바탕 색·지운 칸·놓기·3D 썸네일의 불투명도·깊이 바람 적기·깊이 미리 만들기·깊이 없는 뷰의 메시 빼기)이 각자의 단언에서
  잡혔다. 깊이 없는 뷰의 메시 빼기는 처음에 살아남았다 - 이 시험의 디버그 레이어가 꺼져 있어 첫 프레임 그림을 읽는 단언을 더했다. 실제 에디터(블렌드 시험 캔버스)에서
  레이어 줄마다 그 레이어만의 그림이 온전한 색으로 서고(불투명도 50 레이어도), 아이콘·이름·눈이 줄 가운데에 맞았다. 카메라가 없는 빈 캔버스는 바탕만이다.
  게임 뷰 opt-in 시험(`TestTheGameViewIsRenderedOnlyWhileItsPanelShows`)은 뷰 수를 세므로 편집 화면처럼 계층 창도 닫는다 - 썸네일이 레이어마다 뷰를 낸다.

- **D-287. 레이어 에셋 `.jlayer` 가 있다 - 레이어 줄을 에셋 브라우저에 놓으면 저장되고, `.jlayer` 를 계층에 놓으면 맨 위에 새 레이어로 들어온다.**
  (2026-10-06, D-286 와 같은 지시, [layer-plan.md](./layer-plan.md) §3. Updates: D-135(레이어 메뉴에 `에셋으로 저장`), D-111(에셋 타입 `Layer` 와 확장자 `.jlayer`).)
  **기존 엔진(조사).** `LayerSerializer` 가 캔버스 파일과 같은 레이어 노드로 `.jlayer` 를 썼고(`Version`·`ReferencedAssets`·`Layer`·`Objects`), 레이어 줄을 에셋 브라우저에
  끌어 저장했으며(커맨드 없음), `.jlayer` 를 계층에 끌면 맨 위에 새 레이어로 넣었다(`CAddLayerFromAssetCommand`). 원본 표시(`SourceAssetGuid`)는 정체일 뿐 내용의 연결이
  아니었다. 오브젝트 GUID 를 그대로 되살려 같은 에셋을 한 캔버스에 두 번 넣지 못했고, 레이어 삭제를 되돌리면 원본 표시를 잃었다.
  **설계.** 캔버스 파일 코드를 레이어 노드(`WriteLayerNode`·`ReadLayerNode`)와 오브젝트 목록(`WriteObjects`·`ReadObjects`) 함수로 나눠 캔버스 파일과 레이어 에셋이 함께 쓴다.
  레이어 에셋은 `Version`·`Layer`(캔버스 안 번호·원본 에셋 없음)·`Objects`(레이어 번호 없음) 다. 우리 캔버스 파일은 오브젝트를 파일 안 번호로 적으므로(D-233) 넣을 때마다
  새 오브젝트이고 레이어 안 참조는 새 것끼리 이어진다 - 두 번 넣으면 두 벌이다. 레이어 밖을 가리키던 참조는 비어 온다. 읽다 실패하면 만든 것을 거둔다.
  `ReferencedAssets` 는 두지 않는다 - 게임 빌드는 원문의 32 자리 아이디를 따라간다(D-232). 원본 에셋은 캔버스 파일의 레이어 항목 `SourceAsset` 이다.
  **에디터.** 저장: 레이어 줄을 에셋 브라우저의 폴더·내용 칸 빈 곳에 놓거나 레이어 메뉴의 `에셋으로 저장`(에셋 폴더 맨 위). 레이어 이름으로 겹치지 않게 쓰고
  `SetLayerSourceAssetCommand` 로 표시한다(되돌리면 표시만 빠지고 파일은 남는다). 넣기: `.jlayer` 를 계층 빈자리에 놓으면 `AddLayerFromAssetCommand` 하나로 맨 위에
  들어오고 그 레이어를 고른다. 글자는 만들 때 떠 두고, 처음 실행 뒤 뿌리 나무를 떠 두어 되돌리기는 나무째 지우고 다시 하기는 **같은 에디터 번호로** 되살린다.
  레이어 삭제의 되돌리기는 원본 표시도 되살린다. 인스펙터는 원본 에셋을 읽기 전용으로 보이고(경로와 `에셋 브라우저에서 보기` 단추) 에셋 브라우저는 레이어 아이콘을 쓴다.
  **검증.** 캔버스 파일 시험: 레이어 에셋이 그 레이어의 노드·오브젝트만 담고(레이어 번호·원본 없음), 다른 캔버스의 맨 위에 값·부모째 들어오며, 레이어 안 참조는
  새 오브젝트로·밖 참조는 비어 오고, 두 번 넣으면 두 벌, 깨진 파일은 캔버스를 그대로 두며, 캔버스 파일이 원본 에셋을 왕복한다. 에디터 시험: 저장이 `Layers/Props.jlayer` 를
  Layer 로 등록하고 표시하며(되돌리기·다시 하기), 넣기가 맨 위·고름·표시·값으로 들어오고, 되돌리기·다시 하기가 같은 에디터 번호로 돌아오며, 삭제의 되돌리기가 표시를
  지킨다. 뮤테이션 3/3(읽기 실패의 거두기·삭제 되돌리기의 표시·다시 하기의 같은 번호)이 각자의 단언에서 잡혔다. 실제 에디터에서 레이어 줄을 에셋 브라우저의 내용 칸에 놓으니 `2_Additive.jlayer` 가 Layer 로 서고, 그것을 계층 빈자리에 놓으니 맨 위에 새 레이어로 들어와 골라지고 인스펙터에 `레이어 에셋` 줄이 섰다.
  `[열림]` `KeepOnCanvasChange`(캔버스 전환 때 이어받기)와 런타임 레이어 불러오기는 런타임 캔버스 전환이 없어 막혔다(layer-plan §1).

- **D-286. 레이어에 패럴랙스 계수가 있다 - 그 레이어를 그리는 카메라의 위치만 계수배이고, 게임 화면에만 걸린다.**
  (2026-10-06, 사용자 지시: "정리하고, 기존엔진 기능 전부 이식해. 안전영역은...모바일때문에 나온 것 같은데, 이건 빼고 일단 나머지 3개 구현" - 패럴랙스·
  레이어 에셋·썸네일, [layer-plan.md](./layer-plan.md) §2. Updates: D-41(`Layer2D` 의 죽은 패럴랙스를 지우고 캔버스 `Layer` 가 든다 - D-237·D-279 와 같은 자리),
  D-237(레이어 공간 바꾸기가 패럴랙스 레이어의 그려진 자리를 지킨다).)
  **기존 엔진(조사).** `ApplyLayerSpace`(`Render2DPipeline.cpp:21-62`)가 월드 레이어의 뷰에서 카메라 위치만 계수배 했고 회전·줌·뷰포트는 그대로였다(계수 0 도
  화면 고정이 아니다 - 그래서 화면 레이어가 따로 있다). 캔버스 뷰는 일부러 걸지 않았다(`ImEditor.cpp:851-855`). 버튼 판정만 역투영을 맞췄고(`ScreenToLayer`),
  레이어 공간 바꾸기는 계수 1 의 카메라로 옮겨 오브젝트가 튀었다.
  **설계.** 값은 `Layer::GetParallax`(0 이상·유한, 기본 1), 파일 키 `Parallax`(기본이면 적지 않는다). 2D 는 같은 그림을 "그 레이어의 아이템을 월드에서
  `카메라 위치 x (1 - 계수)` 만큼 옮긴 것" 으로 그린다 - 뷰를 레이어마다 열지 않고 브리지가 자리만 옮기므로 블렌드 묶음과 부딪치지 않는다. 그 양은
  `ComputeParallaxOffset2D`(카메라 위치 = 뷰가 원점으로 보내는 점) 하나가 재고, 그리기·`Button2DSystem` 의 역투영·`MakeLayerSpaceCommand` 가 함께 쓴다.
  3D 는 레이어마다 뷰라(D-280) 그 레이어 뷰의 카메라 위치를 계수배 한다. 캔버스 뷰는 걸지 않는다(기존과 같다 - 고르기·기즈모가 그 그림과 맞는다).
  인스펙터는 월드 레이어에만 `패럴랙스 계수` 칸(0..10, 끌기 하나가 되돌리기 하나 - `SetLayerParallaxCommand`)을 보인다. 레이어 삭제의 되돌리기는 계수도 되살린다.
  **검증.** 픽셀 시험: 카메라 x 1 에서 계수 0.5 레이어의 월드 0 이 화면 x 16 에(계수 1 이었으면 0), 계수 0 이면 가운데에 그려지고, 버튼 역투영이 그려진 자리에서
  오브젝트의 월드로 돌아온다(거꾸로도). 에디터 시험: 카메라 x 2 에서 계수 0.5 레이어를 화면 레이어로 바꾸면 그려진 자리(x 0)에 남고, 월드로 되돌리면 1 이다.
  캔버스 파일 왕복. 뮤테이션 3/3(오프셋 부호·버튼에서 빼기·공간 바꾸기에서 빼기)이 각자의 단언에서 잡혔다.

- **D-285. 명령 팔레트는 행동 표를 찾아 실행한다 - Ctrl+Shift+P 로 열고, 할 수 없는 것은 회색으로 남기고, Enter 는 할 수 있는 첫 항목을 한다.**
  (2026-10-06, todo "에디터 공용 기반" 9 번, 사용자 지시 "ㄱㄱ". Updates: D-284(행동 표에 팔레트를 여는 행동이 더해진다).)
  **모양.** 모달 팝업 `CommandPalettePopup`(`Include/JBro/Editor/CommandPalette.h`, Id `editor.command_palette`). 위에 찾기 칸(열자마자 글자를 받는다),
  아래에 `무리: 이름` 줄과 조합키 글자. 목록은 행동 표 그대로이고 손으로 적은 명령이 없다 - 컴포넌트 하나를 두고만 뜻이 있는 행동(`collider.edit_points`)과
  팔레트 자신은 서지 않는다. 찾기는 키매핑 설정과 같은 `EditorShortcutManager::MatchesSearch`(번역된 이름·무리·저장 이름·조합 글자). 할 수 없는 행동은
  빼지 않고 회색으로 두고 까닭을 툴팁으로 말한다(D-180·D-181). 패널 종류의 행동이 그 패널이 없어 못 하면 행동마다 까닭을 적지 않고 공통으로
  `이 기능을 쓰는 창이 열려 있지 않습니다`(`blocked.panel_not_open`)다. 누르거나 Enter 로 하면 먼저 닫고 한다. **Enter 는 할 수 있는 첫 항목**이다
  (`FilterCombo` 와 같은 규칙). Esc 로 닫는다(칸 안의 편집 키라 단축키가 아니다). 여는 행동은 `editor.command_palette`(Ctrl+Shift+P, VSCode 와 같다)이고
  `도움말` 메뉴 맨 위에 선다.
  검증: `TestTheCommandPaletteFindsAndRunsActions`(조합·빈 검색은 표 전체에 패널 행동까지·컴포넌트 행동과 자신은 없음·키 글자/번역 이름/저장 이름 찾기·
  패널 없음의 까닭·눌러서 실행 취소와 닫힘·`edit.` 을 쳐서 Enter 로 막힌 실행 취소를 건너 다시 실행·Esc 로 아무것도 하지 않고 닫힘).
  뮤테이션 6/6(컴포넌트 행동이 섬·Enter 가 보이는 첫 항목·닫지 않음·Esc 무시·패널 없음 까닭 없음은 각자 맞는 단언에서 잡혔고, 찾기 칸에 포커스를 주지 않으면
  시험이 멈췄다 - 글자가 칸에 들어가지 않아 빈 검색의 Enter 가 할 수 있는 첫 항목인 캔버스 저장을 부른 것으로 보인다). 처음에는 Enter 검사가 `redo` 만
  걸러 "보이는 첫 항목" 변이가 살아남았다 - `edit.` 으로 막힌 실행 취소와 함께 걸러 고쳤다.
  **실측에서 나온 것**: 빌드 폴더의 `Localization` 에 `en-US.yaml` 하나만 옛것으로 있어(다른 세션이 둔 것으로 보인다) 시험이 새 키를 찾지 못하고 대체
  글자를 받았다. 시험은 같은 대체 글자로 견준다. 번역 파일은 `JBroEditorHost` 를 빌드할 때 옮겨지므로 시험만 빌드하면 옛것이 남는다 - 솔루션 전체를
  빌드해 최신으로 맞췄다.
  **실제 에디터(2026-10-06).** `도움말 → 명령 팔레트`(Ctrl+Shift+P 표시)로 열면 행동 표 전체가 `무리: 이름` 과 조합키로 서고, 열자마자 친 `copy`·`delete`
  가 목록을 좁히며, `delete` 에서 Enter 를 누르면 고른 오브젝트가 지워지고 팔레트가 닫힌 것을 봤다.

- **D-284. 에디터 리플렉션을 세운다 - 패널 종류 표와 행동 표가 시작할 때 모든 것을 들고, 패널은 고유와 비고유로 나뉘며 반드시 도크에 속한다.**
  (2026-10-06, 사용자 지시: "Window가 애초에 모든 콜백 받고, 심지어 내가 단축키같은거도 Window단위로 등록하고 그러라했는데 어쩌다 그런거임?",
  "고유 패널, 비고유 패널", "고유 패널도 UUid로 찾을 수는 있긴 해야하고, 비고유 패널도 종류로 찾을 수 있어야해", "리플렉션마냥 시작 할 때 모든 에디터를
  매니저나 팩토리같은 전역객체가 다 들고있고, 레지스터도 담당하는거야 … 단축키 안내자가 그걸 누락할 수도 있잔아", "뿌리도크에 붙으면 안되는데?
  무조건 소속이 있어야하는데?", "에디터 리플렉션 자체를 구조화해서 가이드가 쓰기 좋도록 만들자", 비고유 패널은 다음 실행에 "다시 안열지".
  Updates: D-70(패널 들이기와 훅), D-228(단축키 등록의 주인), D-155(스프라이트 뷰어의 자리), D-220(우클릭 확장의 등록).) 계획은 [editor-reflection-plan.md](./editor-reflection-plan.md).
  **왜(코드로 확인).** D-228 은 단축키 등록의 주인을 에디터 전체의 관리자로 잡고 창은 `scope` 글자로만 남겼다 - 패널이 `OnCreate` 에서 등록하고
  `OnDestroy` 에서 직접 풀었고, 열린 적 없는 패널의 단축키는 목록에 없었다. 같은 행동이 우클릭 메뉴·편집 메뉴와 단축키(`editor.copy`)·가이드 표(`object.copy`,
  메뉴 위치를 손으로 적음)·컴포넌트 메뉴 표 네 곳에 따로 있었다. 스프라이트 뷰어는 패널 틀이 뿌리 도크를 말할 수 없어 `EditorApplication` 이 직접 들었다.
  기존 엔진에도 이런 장치는 없었다(창은 `CreateImWindow` 키 표, 창 목록은 `MainDockWindow.cpp` 에 손으로, 단축키는 고정 열거).
  **엔진 리플렉션과 나눈다.** `JBroCore` 의 필드 리플렉션과 `ComponentRegistry` 는 그대로다. 에디터 리플렉션은 `JBroEditor` 안에 두고 그쪽을 참조만 한다 -
  합치면 게임 빌드에도 들어가는 Core 가 패널·메뉴를 알게 된다.
  **1 단계(패널 종류 표).** 전역 `EditorPanelRegistry::Get()` 에 `RegisterEditorPanelType<T>(UI 와 함께 서는가, 도크)` 로 올리고, 에디터가 켜질 때
  `RegisterBuiltinEditorPanelTypes` 가 기본 열하나를 지금 차례로 올린다. UI 를 켜면 표를 돌며 `CreatePanel` 한다. `EditorPanel` 은 직접 상속하지 않고
  `UniquePanel`·`InstancePanel` 을 상속한다. 고유: UUID 는 `Uuid::FromName(종류)`, 다시 만들거나 들이면 있던 것을 앞으로 가져와 그것을 돌려준다(전에는
  "같은 제목은 거절"이었다), 닫으면 숨는다. 비고유: UUID 는 `Uuid::Generate`, ImGui 창 이름은 `보이는이름###종류/UUID`, 자리를 남기지 않는다
  (`NoSavedSettings`), 닫으면 파기된다 - 그리는 중에 닫히면(X 든 `ClosePanel` 이든) 패널 루프가 끝난 뒤에. 찾기는 `FindPanel(종류)`(맨 앞)·
  `FindPanel(Uuid)`·`FindPanels(종류, out)`. 소속 도크는 패널이 말하지 않고 종류 표가 정해 들일 때 적는다(표에 없는 시험용 패널은 메인). 표는 모르는
  도크·겹친 이름·만드는 함수 없음을 거절하고, 들일 때 표의 종류와 고유인지가 다르면 거절한다. `창 → 에디터` 메뉴는 고유 패널만 늘어놓는다.
  `AddPanel` 은 표를 거치지 않는 시험용 입구로 남고 돌려주는 값이 `bool` 에서 패널 포인터가 됐다.
  검증: `TestUniqueAndInstancePanels`(표·고유 다시 만들기·UUID 찾기·숨기기·종류 어긋남 거절·비고유 둘의 UUID 와 창·목록 찾기·그리는 중 닫기와
  그 프레임 동안 남아 있음·바로 닫기), 기존 `TestThePanelRegistryRefusesWhatItCannotHold` 를 새 뜻으로 고쳤다. 뮤테이션 6/6 이 각자 맞는 단언에서 잡혔다
  (고유 중복 거절·비고유 UUID 공유·창 이름에 UUID 없음·그리는 중 바로 파기·종류 어긋남 받음·고유 닫기가 파기). 처음에는 "그리는 중 바로 파기"가 살아남아
  닫은 직후에도 목록에 있는지를 보게 고쳤다.
  **2 단계(행동 표).** 전역 `EditorActionRegistry` 에 행동 하나가 이름·보이는 이름·무리·기본 조합·범위(`panelType`)·나오는 메뉴(`EditorActionMenu`:
  파일·편집·시뮬레이션·오브젝트·빈자리·컴포넌트)·보이는가·할 수 있는가·까닭·하기·`mayRemoveObject` 를 든다. 에디터가 켜질 때 `RegisterBuiltinEditorActions`
  가 열여섯을 올리고(`CanvasViewPanel::RegisterActions` 의 기즈모 셋과 `collider.edit_points` 포함), `EditorActionUi::RegisterShortcuts` 가 **모든 행동을**
  단축키 관리자에, `RegisterComponentMenus` 가 컴포넌트 행동을 `ComponentMenuTable` 에 건다. 할 일은 패널을 들지 않고 부를 때 `EditorActionContext::panel`
  (그 종류에서 포커스를 가진 것, 없으면 맨 앞)을 받는다 - 패널 종류의 행동은 그 패널이 없으면 할 수 없다. 편집·파일·시뮬레이션 메뉴와 오브젝트·빈자리 메뉴의
  항목은 `EditorActionUi::DrawItem(이름)` 으로 그리고(가이드 표식도 행동 이름으로 저절로 달린다), 에디터가 자리를 정하지 않은 행동은 `DrawExtensions` 가
  공용 항목 뒤에 세운다(todo 8 번의 남은 것). 우클릭한 줄이 대상인 일은 같은 행동이 `context.object` 를 본다 - 그래서 `EditorActions` 의 `Draw*Item`
  일곱이 없어졌다. **이름을 하나로 맞췄다**: `editor.save_canvas`→`canvas.save`, `editor.undo`/`redo`→`edit.undo`/`redo`, `editor.copy`/`paste`/
  `paste_as_child`→`object.*`, `editor.delete_selection`→`object.delete`, `editor.toggle_play`/`toggle_pause`/`step_frame`→`simulation.play`/`pause`/`step`.
  사용자 파일의 옛 이름은 `EditorShortcutManager::RenamedId` 로 옮겨 읽고, 둘 다 적혀 있으면 새 이름이 이긴다. `EditorShortcuts` 는 열거를 행동 이름으로
  바꾸는 얇은 길로 남았다. 새 로컬라이징 키 `blocked.no_parent`(단축키로 부른 부모 해제의 까닭). 행동 표에 `Unregister` 를 두었다(시험과 나중의 떼는 도구).
  **달라진 것**: 캔버스 뷰의 W/E/R 은 UI 를 껐다 켜도 같은 등록이 남는다(전에는 패널이 풀고 다시 걸었다). 기본 행동 아홉 말고도 `object.create`·
  `object.unparent`·`collider.edit_points` 가 단축키 목록에 (조합 없이) 선다.
  검증: `TestEditorActionsAreRegisteredFromTheStart`(표의 열여섯·거절 넷·UI 없는 에디터의 단축키 관리자에 패널 범위 행동까지·그 범위·패널 없으면 못 함·
  옛 이름 옮기기·새 이름 이김), `TestRegisteredActionsAppearInContextMenus`(외부 행동이 오브젝트 메뉴의 공용 항목 뒤·빈자리 메뉴·컴포넌트 하위 메뉴에 서고
  누르면 그 메뉴와 오브젝트·컴포넌트를 받음, 뿌리 오브젝트에 부모 해제 없음), 기존 기즈모 키 시험을 새 뜻으로 고쳤다. 시험용 메뉴 패널이 이미 닫힌 메뉴의
  닫기 요청을 남겨 다음 메뉴를 바로 닫던 것을 고쳤다. 뮤테이션 7/7(확장 칸 없음·패널 행동 단축키 빠짐·패널 없이 허용·컴포넌트 메뉴 표시·부모 해제 늘 보임·
  옛 이름 안 옮김·옛 이름이 이김). 처음에 "부모 해제 늘 보임"이 살아남아 단언을 더했다.
  2 단계의 전체 시험에서 `TestEditPointsFromTheMenuEditsThatCollider` 의 끝("캔버스 뷰가 사라지면 제 항목을 뗀다")이 옛 뜻이라 실패했다 - "줄은 남고
  캔버스 뷰가 없으면 할 수 없다"로 고쳤다.
  **3 단계(가이드).** 가이드 행동 표의 `MenuAction` 이 메뉴 위치를 손으로 적지 않고 `MenusOf(이름)` 으로 행동 표에서 받는다(오브젝트·빈자리·편집·파일).
  손으로 적는 것은 행동 표에 없는 컴포넌트 추가(하위 메뉴와 인스펙터 칸) 하나다. 파일 메뉴의 "게임 빌드"도 행동(`game.build`)이 되어 메뉴가 `DrawItem` 으로
  그린다. 가이드 표를 처음 지을 때 `RegisterBuiltinEditorActions` 를 불러 에디터 없이 가이드를 읽는 자리에서도 표가 서 있게 했다. 뮤테이션 4/5(편집·빈자리·
  오브젝트·파일 메뉴를 옮기지 않음은 가이드 시험이 잡았다). "가이드 앞에 표 채우기 빼기"는 살아남았다 - 표가 프로세스 전역이라 앞선 시험이 이미 채운다.
  2·3 단계는 작업 트리에서 섞여 한 커밋이다.
  **4 단계(스프라이트 뷰어 도크).** 패널 종류 표에 도크 `SpriteViewer`(이름 `스프라이트 뷰어`)와 비고유 패널 `SpriteViewerPanel`(그림 하나)이 오른다.
  `Tool/SpriteViewerWindow` 와 `EditorApplication::m_spriteViewer` 는 없어졌다. `OpenSpriteViewer` 는 그 그림을 보는 뷰어 패널이 있으면 앞으로 가져오고 없으면
  `CreatePanel` 한다(같은 그림을 막는 것은 뷰어의 판단이다). 패널 루프가 `DrawMainDock` 에서 `DrawPanels` 로 나왔고, 그 앞의 `DrawDockAreas` 가 메인이 아닌
  도크를 열린 패널이 있을 때만 뿌리 칸에 탭으로 세우고(`###SpriteViewer`, 비었다 다시 서면 뿌리에 다시 붙인다) 안에 도크 공간을 낸다 - 가려진 프레임에도
  `KeepAliveOnly` 로 살린다. 그 도크의 패널은 처음 그릴 때 그 도크 공간에 붙는다. 패널은 프로젝트를 닫을 때 닫혀 잡은 스프라이트를 놓는다. 고른 그림은
  뷰어가 앞으로 오는 프레임에 고른다(지난 프레임에 보이지 않았으면). **실측에서 나온 것**: 처음에는 뷰어가 열려도 메인 도크 탭 뒤에 남았다. 처음 붙는
  프레임에는 뿌리에 탭 줄이 없어 그때 꺼내도 다음 프레임에 탭 줄이 서며 메인 도크가 도로 앞에 섰다(프레임마다 찍어 확인). 도크가 탭 줄에서 골라질 때까지
  꺼내기를 이어 가고(`comingForward`), 다른 도크의 패널은 그 도크가 그려질 때까지 앞으로 오기 요청을 남겨 둔다.
  검증: 기존 `TestTheSpriteViewerDocksBesideTheMainDock` 이 그대로 통과하고, 같은 시험에 둘째 그림을 더했다(그림마다 비고유 패널·뷰어 도크 공간에 붙음·
  고른 에셋·닫으면 파기와 스프라이트 해제·다시 열면 남은 패널·프로젝트를 닫으면 빈 도크가 서지 않음). 뮤테이션 7/7(도크 공간에 붙이지 않음·꺼내기 한 번만·
  가려진 프레임의 도크 공간·같은 그림에 새 패널·프로젝트를 닫아도 남음·빈 도크 그림·스프라이트 안 놓음).
  `[열림]` ~~위키의 단축키 이름(`editor.*`)과 스프라이트 뷰어 설명은 로컬에 위키 사본이 없어 고치지 못했다.~~(D-431 로 위키가 없어졌다) 도면(`docs/JBroEngine.drawio.xml`)의 에디터 장도
  아직 옛 모양이다.
  **실제 에디터(2026-10-06).** `JBroEditorHost` 에서 `창 → 에디터` 가 고유 패널 열하나를 표의 차례로 늘어놓고(뷰어는 없다), 오브젝트·빈자리 메뉴에
  행동 표의 조합키(Ctrl+C·Ctrl+V·Ctrl+Shift+V·Delete)가 서는 것을 봤다. 에셋 브라우저의 "스프라이트 뷰어에서 열기" 로 그림 둘을 번갈아 열며
  **시험이 못 본 결함 셋**이 나와 고쳤다. 셋 다 에셋 브라우저가 **패널을 그리는 도중에** 뷰어를 연다는 데서 왔다(시험은 프레임 밖에서 열었다).
  (1) 뷰어가 하나도 없을 때 연 첫 그림의 시트 칸이 120 픽셀로 좁았다 - 그 프레임에는 뷰어 도크가 아직 서지 않아 새 패널이 떠 있는 작은 창으로 한 번
  그려졌고, 시트 칸 폭이 그 창 폭으로 굳었다. 이제 메인이 아닌 도크의 패널은 그 도크가 이 프레임에 서지 않았으면 그리지 않는다(패널은 늘 도크에 속한다).
  (2) 메인 도크가 앞에 있을 때 둘째 그림을 열면 뷰어 도크만 앞으로 오고 탭은 먼저 연 그림에 남았다 - 도크가 뿌리 탭 줄에서 골라질 때까지 매 프레임
  포커스를 가져가는데, 패널이 그 사이에 요청을 써 버렸다(프레임마다 `NavWindow` 를 찍어 확인). 이제 패널은 도크가 다 나온 뒤(`comingForward` 가 끝난 뒤)
  요청을 쓴다. (3) 연 그림이 고른 에셋이 되지 않았다 - 도크가 나오는 동안 앞에 있던 탭이 "이제 보인다"고 제 그림을 골라 덮어썼다(새 패널은 가려진 도크에서도
  첫 프레임에 한 번 그려져 앞으로 올 때 다시 고르지 않는다). 이제 도크가 나오는 중(`EditorApplication::IsDockAreaComingForward`)에는 탭이 보여도 고르지 않는다.
  검증: 같은 시험에 그리는 도중에 뷰어를 여는 시험용 패널(`ViewerOpenProbePanel`)과 셋째 그림을 더해, 떠 있는 창으로 서지 않음·시트 칸 폭·메인이 앞일 때
  연 그림의 탭이 앞·고른 에셋이 연 그림을 본다. 뮤테이션 3/3 이 각자 맞는 단언에서 잡혔다. 처음 넣은 검사는 프레임 밖에서 열어 결함을 재현하지 못했고,
  hero 그림에는 프레임 고르기가 걸려 있어 그 탭이 제 그림을 고르지 않는 것도 고른 에셋 검사를 비게 했다 - 열기 순서와 그림을 바꿔 고쳤다.
  고친 뒤 실제 에디터에서 hero → slime → hero 를 열어 매번 연 그림의 탭이 앞에 오고 옵션 칸이 그 그림의 것인 것을 다시 봤다.

- **D-283. 레이어 블렌드를 열셋으로 늘린다 - 빼기·밝게 하기·어둡게 하기·오버레이·소프트 라이트·하드 라이트·색상 닷지·색상 번·차이는 아래 그림을 복사해 셰이더가 섞는다.**
  (2026-10-06, 사용자 지시: "블렌드 모드 추가할건 없니", 제안(1: 블렌드 연산만 바꾸는 빼기·밝게·어둡게, 2: 아래 그림을 읽는 오버레이 등)에 "2까지". Updates: D-279(블렌드가 넷에서
  열셋이 되고 합성의 길이 둘이 된다), D-280(3D 레이어 뷰도 같은 합성을 탄다).)
  **고친 판단.** 제안할 때 빼기·밝게·어둡게는 블렌드 연산(역뺄셈·max·min)만 바꾸면 된다고 했으나, 식을 다시 세워 보니 반투명한 가장자리에서 셋 다 포토샵과
  갈린다 - 빼기의 포토샵 식은 `(1 - a)·아래 + a·max(아래 - 위, 0)` 이라 위가 더 밝은 채널에서 계수식(`아래 - a·위`)과 다르고, min/max 는 계수를 무시한다.
  그래서 아홉 모두 사본 길로 보냈다. 앞의 넷은 계수식이 명세의 식과 같다(곱하기 `s·d + (1 - a)·d`, 스크린 `s + d - s·d`).
  **RHI.** `IRHICommandContext::CopyTexture(source, destination)` - 같은 크기·포맷의 렌더 타깃끼리 통째로, 패스 밖에서. 원본은 백버퍼여도 된다(백버퍼는
  셰이더가 읽지 못하므로 사본이 필요했다). D3D12 는 추적하는 상태로 `COPY_SOURCE`·`COPY_DEST` 배리어를 넣고 `CopyResource`, D3D11 은 `CopyResource`,
  Vulkan 은 `TRANSFER_SRC`/`DST` 로 전이해 `vkCmdCopyImage` 하고, `Sampled` 대상은 `SHADER_READ_ONLY` 로 돌려 둔다 - Vulkan 은 렌더 패스 안에서
  레이아웃을 못 바꿔 `SetTexture` 가 거절했다(처음 판에서 그렇게 실패했다).
  **렌더러.** 레이어 텍스처 자리에 쓰임(`Layer`/`Backdrop`)을 두어 같은 크기라도 따로 든다(자리 여덟). 사본 블렌드의 합성은 대상을 사본에 뜨고
  `m_layerBackdropPipeline`(덮어쓰기, t0 레이어·t1 사본, 상수에 불투명도와 식 번호)으로 그린다. 레이어가 빈 곳은 사본을 그대로 다시 쓴다.
  사본 자리는 레이어 텍스처를 바랄 때 함께 바란다 - 그러지 않으면 셋째 프레임에야 제 식이 된다(처음 판에서 그랬다).
  **에디터.** 혼합 모드 목록이 열셋이고 검색 칸이 있다. 문구: `빼기`·`밝게 하기`·`어둡게 하기`·`오버레이`·`소프트 라이트`·`하드 라이트`·`색상 닷지`·`색상 번`·`차이`.
  파일 이름은 `Subtract`·`Lighten`·`Darken`·`Overlay`·`SoftLight`·`HardLight`·`ColorDodge`·`ColorBurn`·`Difference`.
  **검증.** 픽셀 시험이 세 백엔드에서 아홉 모드를 하나씩, 바탕 (0.6, 0.3, 0.8) 위에 왼쪽 절반만 덮는 알파 0.75 레이어를 불투명도 0.8 로 얹어 잰다 - 덮인 곳은
  시험 안에 따로 적은 명세의 식과, 빈 곳은 바탕과 같아야 한다. 캔버스 파일이 `ColorDodge` 를 이름으로 적고 되읽는다. 뮤테이션 2/2(식 번호를 한 칸 밀기·
  사본을 뜨지 않기)가 식 단언에서 잡혔고, Vulkan 레이아웃과 사본 자리 요청은 처음 판의 실제 실패를 같은 시험이 잡았다. 실제 에디터에서 목록과 오버레이를 봤다. 전체 시험 통과
  (`all tests passed.`).
  `[열림]` 색조·채도·색상·광도(분리되지 않는 블렌드)는 넣지 않았다. 아래 그림을 읽는 레이어가 많으면 그 수만큼 대상 크기 복사가 든다 - 재지 않았다.

- **D-282. 캔버스 뷰에 격자 스냅을 둔다 - 켜면 옮기기 기즈모가 지금 보이는 격자 칸에 붙고 돌리기는 15 도씩 끊기며, 끌면서 Ctrl 을 누르면 그동안만 반대다.**
  (2026-10-06, 사용자 지시: "그리드스냅도 만들자". 회전 스냅을 기존처럼 Shift 로 따로 둘지 물었더니 "자석단추 따르게 해". 처음에 D-279, 다음에 D-280 으로 적었다가 main 의 레이어 결정과 두 번 겹쳐 옮겼다 - 커밋 메시지에는 D-280 으로 남았다.)
  기존 엔진(`Guizmo2D.cpp`)에는 위치 스냅이 없고, 회전을 Shift 로 15 도씩 끊는 것(`SnapAngleRadians`)만 있다. 지금 엔진에는 그것도 없다.
  - **간격은 보이는 격자의 칸이다**(`CanvasViewPanel::GridStep`, 격자를 그리는 `ChooseGridStep` 과 같은 값). 줌하면 칸이 바뀌고 붙는 자리도 따라 바뀐다.
    따로 간격 칸을 두지 않았다 - 보이는 선과 붙는 자리가 다르면 무엇에 붙었는지 눈으로 읽을 수 없다. 격자를 감춰도 같은 칸에 붙는다.
    UI 보기에서는 격자가 기준 픽셀로 서므로 픽셀 칸에 붙는다.
  - **붙이는 규칙**(`GizmoModel::SnapTranslation`, 순수 계산): 가운데 손잡이는 위치의 x·y 를 칸의 배수로 붙인다. 축 손잡이는 축이 월드 축과
    나란하면(성분 0.9999 이상) 그 성분만 격자선에 붙이고 다른 성분은 두며, 돌아간 로컬 축이면 격자선이 축 위에 없으므로 **움직인 거리**를 칸 단위로 끊는다.
    값은 번호 x 간격으로 낸다(D-162 와 같은 셈 - 0 은 정확히 0 이다).
  - **켜고 끄는 것**: 도구 막대의 자석 단추(`##canvas_grid_snap`, `mdi-magnet` F0347, 격자 단추 오른쪽)다(처음에 F0354 를 적었는데 그것은 `language-markdown` 이었다 - 시험 화면에서 보고 글꼴의 글리프 이름표로 다시 찾았다. 글리프가 글꼴에 있는지만 보는 시험은 이것을 못 잡는다). 끌면서 Ctrl 을 누르고 있으면 그동안만 반대다 -
    켜져 있으면 풀리고 꺼져 있으면 붙는다. 상태는 세션에 적지 않는다(격자 보이기 단추와 같다). 3D 캔버스 뷰에는 단추가 없다 - 3D 의 격자는 바닥 평면 하나이고
    간격이 거리에 따라 바뀌어 무엇에 붙일지가 다르다(todo-3d `[열림]`).
  - 위젯 `Widget::Gizmo` 가 `snapStep` 을 받아 끄는 동안의 결과를 붙인다. 손잡이도 붙은 자리에 그려지고, 놓을 때 커맨드는 여전히 하나다.
  - **회전도 같은 단추를 따른다**(사용자 결정). 끌기를 시작한 뒤 **돈 만큼**을 15 도(`GizmoModel::RotationSnapRadians`, 기존 `ROTATE_SNAP_RADIANS`)
    단위로 끊는다(`GizmoModel::SnapRotation`) - 7 도 돌아 있던 것은 22·37 도로 간다. 기존 엔진도 돈 양을 끊었다. 기존의 Shift 는 두지 않았다 - 켜는 길이 둘이면
    단추가 꺼져 있는데 붙는 까닭을 화면에서 읽을 수 없다. 돈 양은 결과 회전에서 시작 회전을 빼 축 둘레의 각으로 되찾는다(끌기는 반 바퀴까지라 `atan2` 가 그대로 준다).
  - 크기 스냅과 폴리곤 포인트 끌기의 스냅은 두지 않았다(todo-2d `[열림]`).
  시험: `GizmoModelTests` 의 `TestTranslationSnapsToTheGrid`(가운데·월드 축과 나란한 축·30 도 돈 축·간격 0·회전), `EditorApplicationTests` 의
  `TestTheGizmoSnapsToTheGrid`(실제 에디터에서 단추를 눌러 켜고 끄며 가운데·x 손잡이를 끈다 - 꺼져 있으면 아무 데나, 켜면 격자점, Ctrl 이면 풀림, 끄고 Ctrl 이면
  x 만 붙고 y 는 그대로, 끌기 하나가 되돌리기 하나). 끌기마다 정말 움직였는지 본다 - 처음 판에서 한쪽으로만 밀어 오브젝트가 화면 끝으로 나가 손잡이를 놓쳤는데,
  위치가 그대로라 "격자 위다" 가 거짓으로 맞을 뻔했다. 시험이 읽도록 `EditorApplication::GetCanvasViewGridStep` 을 두었다.
  회전: `TestRotationSnapsInSteps`(40 → 45, -37 → -30, 7 도에서 20 도 → 22, 간격 0·옮기기는 그대로), 에디터 시험의 끝에서 고리를 40 도쯤 끌어 정확히 45, Ctrl 이면
  15 의 배수가 아님. 회전 뮤테이션: 6/6 잡힘 - 위젯이 끊지 않음, 캔버스 뷰가 0 을 넘김, 캔버스 뷰가 Ctrl 을 무시, 돈 양 대신 전체 각을 끊음, 옮기기도 돌림, 반올림 대신 내림.
  옮기기 뮤테이션: 9/9 잡힘 - 위젯이 붙이지 않음, 캔버스 뷰가 Ctrl 을 무시, 칸의 절반에 붙임, 단추가 켜진 채로 남음, 나란한 축의 분기 없음, 나란한 축이 두 성분을 다 붙임,
  가운데 손잡이가 y 를 안 붙임, 회전도 붙임, 돈 축이 x 를 붙임. 칸의 절반 변이는 처음에 살아남았다 - 둘째 끌기가 첫 끌기를 되돌려 시작점(0.37, 0.21)에 놓였고
  거기서는 0.2 칸과 0.1 칸의 가장 가까운 점이 같았다. 시작점을 0.33·0.27 로 바꾸고 "놓은 자리에서 가장 가까운 격자점" 과 "절반 칸이면 다른 점이 나오는 자리인가" 를 함께 보게 했다.
- **D-281. 에디터 툴팁은 마우스가 멈추고 0.5 초 뒤에 뜬다. 툴팁을 띄우는 길은 `Widget::HoveredTooltip` 하나다.**
  (2026-10-06, 사용자 지시: "에디터 호버툴팁 딜레이가 왜 없지? 분명 넣어달라한거 같은데" - 남은 일 3 번으로 적어 두고 손대지 않았었다.)
  **왜 없었나(코드로 확인).** 테마가 `HoverDelayNormal` 같은 값은 정해 두었지만 그 값을 쓰는 플래그를 아무도 넘기지 않았다.
  `HoveredTooltip` 은 `IsItemHovered(flags)` 뒤 곧바로 `SetTooltip` 이었고, 회색 항목의 까닭(`Widget::DisabledReason`·`FilterCombo` 의
  잠긴 항목)은 공용 함수를 거치지 않고 `SetTooltip` 을 직접 불렀다.
  **정한 것.** `HoveredTooltip` 이 늘 `ImGuiHoveredFlags_ForTooltip` 을 더하고, 테마가 `HoverFlagsForTooltipMouse` 를
  `Stationary | DelayNormal | AllowWhenDisabled` 로 둔다 - 마우스가 0.2 초 멈추고 올려 둔 지 0.5 초가 지나야 뜬다. 값은 테마 한 곳에 있다.
  회색 항목의 까닭 두 자리도 `HoveredTooltip` 을 거친다. 이제 `ImGui::SetTooltip` 을 부르는 자리는 `HoveredTooltip` 하나다.
  툴팁이 막 떴던 자리에서 곧장 옆 항목으로 가면 ImGui 가 기다림을 이어 써 바로 뜬다(도구 막대를 훑는 경우) - 그대로 둔다.
  **검증.** 위젯 시험이 보통 단추와 회색 단추에 마우스를 올려 0.3 초까지는 툴팁이 없고 그 뒤 뜨는지 본다. `ForTooltip` 을 빼는 변이와
  `DisabledReason` 을 직접 `SetTooltip` 으로 되돌리는 변이가 각자 맞는 단언에서 잡혔다.
  **실제 에디터(2026-10-06).** `JBroEditorHost` 의 캔버스 뷰 도구 막대 단추에 마우스를 올려 0.15 초에는 툴팁이 없고 2.5 초 뒤에 `회전` 이 뜬 것을 봤다.

- **D-280. 3D 레이어도 포토샵의 레이어다 - 레이어마다 따로 그린 한 장이 차례대로 쌓이고, 블렌드가 걸린 레이어만 렌더 타깃을 쓴다.**
  (2026-10-06, 사용자 지시: "3d는 왜 안됨. 결국 렌더타겟 블렌드하는건데", "레이어를 보이는 용도로만 쓴다고? 말그대로 레이어인데? 그냥 렌더타겟하나의
  의미랑 같은건데", "포토샵 레이어의 개념이 맞다면 그렇게 해. 그리고 블렌드가 없다면 렌더타겟을 하나만 써서 최적화했던거로 아는데 확인해봐".
  Updates: D-279(3D 뷰는 묶음을 보지 않는다던 `[열림]` 을 닫는다), D-222(월드 텍스트는 그 레이어의 뷰 안에서 메시 뒤다).)
  **왜 없었나(코드로 확인).** 3D 는 레이어를 보임에만 썼다 - `MeshRender3DSystem`·`Text3DSystem` 이 `IsVisible` 만 읽고 모든 메시를 뷰 하나·깊이 버퍼
  하나에 그려, 레이어 차례가 그림에 아무 영향이 없었다. D-279 는 3D 뷰가 깊이 패스라 묶음을 끊을 수 없다며 비워 두었다.
  **최적화는 기존 엔진과 같다(확인).** 기존 엔진은 `NeedsOwnTexture = forceOwnTextureAll || ForceOwnTexture || Opacity < 1 || BlendMode != Normal`
  (`GameCamera.cpp:212`)이고 그 밖의 레이어는 대상에 바로 그렸다(`Render2DPipeline.cpp:279`, 주석 "Normal + Opacity 1 인 레이어(대다수)는 레이어 도입 전과
  동일 비용"). 에디터만 썸네일 때문에 전부 텍스처였다(`ImEditor.cpp:442·797·1001`). 우리 2D 는 D-279 부터 같은 규칙이고(`Layer::NeedsComposite`)
  썸네일이 없어 에디터도 같다.
  **설계.** 브리지(`SubmitLayerViews`)가 그릴 것이 있는 레이어 차례를 모아 오름차순으로 뷰 하나씩 연다. 렌더러는 뷰마다 깊이를 지우므로 위 레이어가 늘
  위다. 표준·1 인 레이어의 뷰는 타깃에 바로 그리고(대상은 첫 뷰가 지운다), 블렌드·불투명도가 걸린 레이어의 뷰는 `CameraParams::composite`·
  `compositeOpacity` 로 레이어 텍스처(투명하게 지움)에 그린 뒤 D-279 의 `Layer*` 블렌드로 얹는다. 첫 뷰가 얹는 뷰면 대상을 먼저 지운다. 월드 텍스트는
  카메라마다 한 번 뒤→앞으로 정렬하고 레이어마다 그 레이어 것만 낸다. 그릴 것이 없으면 뷰 하나로 지우기만 하고, 디버그 선은 맨 위 레이어의 뷰에 얹는다(그 뷰가
  얹는 뷰면 하나 더 연다). 레이어마다 뷰라 `RendererConfig::maxViews` 기본값을 8 → 64 로 올렸다. 기각: 블렌드 레이어가 앞 레이어의 깊이를 이어받아 벽에
  가려지는 안(처음 짜다 버렸다 - 레이어가 렌더 타깃 한 장이라는 뜻과 맞지 않는다).
  **검증.** 픽셀 시험이 세 백엔드에서 위 레이어의 먼 초록 상자가 아래 레이어의 가까운 붉은 상자를 덮는 것(한 깊이 버퍼였으면 붉은 것이 이긴다), 레이어를
  하나씩 켜고 잰 두 색에서 낸 기대값으로 50%·더하기·곱하기, 뷰 수와 합성 수, 검증 오류 0 을 본다. 뮤테이션 3/3(브리지가 레이어를 거르지 않음·뷰를 얹지 않음·
  블렌드를 뷰에 싣지 않음)이 각자 맞는 단언에서 잡혔다. 실제 에디터의 3D 캔버스 뷰는 보지 않았다 - 게임 뷰와 같은 `SubmitLayerViews` 를 부른다.
  전체 시험 통과(`all tests passed.`). 첫 전체 실행은 에디터 시험 도중 출력 없이 끝났는데(종료 코드 127), 에디터 시험만 따로 돌리면 통과했고 다시 돌린 전체도
  통과했다 - 원인은 재지 못했다.

- **D-279. 레이어를 고를 수 있고, 레이어에 블렌드와 불투명도가 있다. 블렌드가 걸린 레이어는 제 텍스처에 그려 한 장으로 얹는다.**
  (2026-10-06, 사용자 지시: "기존엔진 비교해보면 레이어 선택이 되야하는데 왜 지금 엔진은 레이어 선택이 안되냐", "당연히 보여야지. 그래야 블렌딩도 설정하고.
  이거 없으면 뭐 레이어를 넣은 가장 큰 이유 중 하나가 사라지는건데". Updates: D-41·D-46(블렌드·불투명도는 `Layer2D` 가 아니라 캔버스의 `Layer` 가 든다 -
  D-237 이 공간·맞춤 방식을 옮긴 것과 같은 자리이고, 패럴랙스·별도 텍스처는 그대로 `Layer2D` 다), D-183(레이어 인스펙터는 해당 없음이라던 판단을 뒤집는다),
  D-168(새 오브젝트의 레이어 규칙에 고른 레이어가 낀다), D-186(선택의 배타가 넷이 된다).)
  **왜 없었나(코드로 확인).** 에디터의 선택은 오브젝트·에셋·캔버스뿐이었고 계층의 레이어 줄은 클릭을 받지 않았다. D-183 이 "우리 `Layer` 는 이름·보임뿐이라
  레이어 인스펙터는 계층과 겹친다" 고 넘겼는데, 그 뒤 D-237 이 공간·맞춤 방식을 더했고, 기존 엔진에서 레이어 선택이 하던 다른 일 - 새 오브젝트·붙여넣기가
  그 레이어로 가기(`ResolveTargetLayer`), Delete 로 레이어 지우기(`DeleteSelectedLayer`), 화면 레이어를 고르면 UI 보기(`IsEditingScreenSpace`) - 은 따지지
  않았다. 블렌드는 `Layer2D` 에 값만 있고 렌더도 파일도 에디터도 읽지 않았다(A6).
  **데이터.** `Layer` 에 `LayerBlend { Normal, Additive, Multiply, Screen }` 과 불투명도(0..1 로 자름, 유한하지 않으면 받지 않음)와 `NeedsComposite()`.
  캔버스 파일의 `Blend`·`Opacity`(기존 엔진의 키, 기본값이면 적지 않는다 - 옛 캔버스는 저장해도 바이트가 같다, 모르는 블렌드 이름은 거절). `Layer2D` 의
  블렌드·불투명도는 지웠다 - 같은 값의 둘째 자리였다.
  **그리기(기존 엔진 `Render2DPipeline`·`CompositeLayer` 와 같은 방식).** 렌더러에 레이어 묶음 `BeginLayer(CompositeBlend, opacity)`·`EndLayer` 가 섰다.
  묶음의 스프라이트는 투명하게 지운 텍스처(뷰 타깃 크기·백버퍼 포맷)에 보통 알파로 그려져 미리 곱한 색이 남고, 그 텍스처를 화면 사각형 하나로 얹는다.
  얹는 블렌드는 RHI 의 `BlendMode::LayerNormal`·`LayerAdditive`·`LayerMultiply`·`LayerScreen` 이다(색 One·InvSrcAlpha / One·One / DestColor·InvSrcAlpha /
  InvDestColor·One, 알파는 모두 One·InvSrcAlpha - 세 백엔드가 같다). 불투명도는 얹을 때 색과 알파에 한 번 곱한다(`BuiltinLayerComposite.hlsl`, 정점 셰이더는
  외곽선 것을 쓴다) - 레이어 안에서 겹친 스프라이트가 서로 비치지 않는다. 묶음 경계에서 드로우 구간이 끊긴다. 묶음 텍스처는 크기마다 하나(넷까지)이고
  디바이스가 프레임 안에서 자원을 만들지 않으므로 **처음 만난 크기는 그 프레임에 그대로 그리고 다음 `BeginFrame` 이 만든다**(300 프레임 안 쓰면 놓는다).
  깊이가 달린 3D 뷰는 묶음을 보지 않는다. 프레임워크는 아이템에 레이어의 블렌드·불투명도를 싣고, 브리지는 얹어야 하는 레이어가 바뀌는 자리에서 묶음을
  닫고 연다(레이어마다 하나 - 같은 블렌드의 두 레이어도 따로 얹힌다). 선택 외곽선의 마스크는 묶지 않는다.
  **에디터.** `SetSelectedLayer`·`GetSelectedLayer`(번호로 들고, 지워진 번호는 무효값). 계층의 레이어 줄을 **뗄 때** 누르면 고르고 줄이 칠해진다(끌기·화살표는
  고르지 않는다). 인스펙터의 `레이어` 절: 이름(편집이 끝날 때 한 커맨드, D-183)·표시·혼합 모드(`표준`·`더하기`·`곱하기`·`스크린`)·불투명도 슬라이더(끌기 하나가
  되돌리기 하나 - `SetLayerCompositeCommand` 가 같은 레이어끼리 합친다)·공간(`MakeLayerSpaceCommand`)·화면 레이어면 맞춤 방식. 새 오브젝트·붙여넣기는 고른
  레이어로 가고(붙여넣기는 나무 전체), Delete 는 고른 레이어를 지운다(마지막 한 장은 막고 까닭을 말한다). 레이어 삭제의 되돌리기는 블렌드·불투명도도 되살린다.
  화면 레이어를 고르면 캔버스 뷰가 UI 보기로 간다. 문구는 `혼합 모드`·`불투명도`·`표준`·`더하기`·`곱하기`·`스크린`·`표시`·`공간` 이다.
  **검증.** 픽셀 시험이 세 백엔드에서 회색 바탕 위 네 블렌드를 잰다 - 겹친 두 스프라이트의 50% 레이어가 0.75(스프라이트마다 곱했다면 0.875), 반투명
  스프라이트의 더하기가 0.7(합성에서 알파를 또 곱하면 0.6), 곱하기 0.5·0.1, 스크린 1·0.6, 그리고 첫 프레임은 그대로·둘째부터 합성. 프레임워크 시험이 캔버스
  레이어에서 화면까지(더하기 월드 레이어·곱하기 화면 레이어·불투명도 0·표준으로 되돌리기). 캔버스 파일 왕복과 바이트 비교. 에디터 시험이 실제 클릭으로
  줄 고르기·인스펙터의 슬라이더(한 커맨드·한 되돌리기)·배타·새 오브젝트와 붙여넣기의 레이어·레이어 지우기와 되돌리기를 본다. 뮤테이션 9/9 가 각자 맞는
  단언에서 잡혔다(D3D12 더하기에 알파 두 번·Vulkan 스크린 계수·불투명도 안 곱함·묶음을 넘는 드로우 구간·브리지가 묶지 않음·줄 클릭 무시·붙여넣기가 레이어
  무시·삭제 되돌리기가 블렌드 잃음·파일이 블렌드 안 읽음). 실제 `JBroEditorHost` 에서 기존 엔진의 `LayerBlendTest` 와 같은 장면을 열어 캔버스 뷰·게임 뷰의
  네 블렌드, 레이어 줄 고르기, 혼합 모드 바꾸기, 불투명도 끌기, 편집 메뉴 실행 취소 두 번을 봤다. 전체 시험 통과(`all tests passed.`) - 렌더러 종료가
  지우는 파이프라인 수를 세는 계약 시험은 합성 파이프라인 넷만큼 8 → 12 로 고쳤다.
  `[열림]` 처음 만난 크기의 첫 프레임은 합성 없이 그려진다(창 크기를 바꾸는 순간 한 프레임). ~~레이어 썸네일·~~`ForceOwnTexture`~~·패럴랙스~~는 없다(썸네일 → D-288, 패럴랙스 → D-286). ~~3D 뷰의
  레이어 블렌드는 없다~~ → D-280. 스크립트에서 레이어 블렌드를 바꾸는 API 는 없다.

- **D-278. 에디터는 글자로 때우던 자리에 아이콘을 쓴다 - 도구 막대는 아이콘 단추, 글자 단추·메뉴·줄은 글자 앞 아이콘이다.**
  (2026-10-06, 사용자 지시: "에디터 확인해보면서 각각 아이콘 사용할만한 곳 찾아봐 … 캔버스 뷰 툴바쪽 ㄹㅇ 다 글자로 떼움", 원래 → 아이콘 목록을
  그림으로 본 뒤 "바로 적용 ㄱㄱ". Updates: D-277(아이콘 목록과 놓는 위젯이 늘었다 - 잉크로 놓는 규칙은 그대로다), D-171·D-184·D-237(로컬·월드,
  단위, 월드·UI 단추가 아이콘이 되고 Id 가 `##canvas_*` 로 바뀐다).)
  **어디에 무엇을.** 캔버스 뷰 도구 막대 전부(이동·회전·크기·로컬/월드·격자·충돌·맞춤·월드/UI 보기·언어·단위·콜라이더 편집), 검색칸(안쪽 돋보기,
  지우기 글리프 - 글자 `x` 였다), 검증 메시지(`[OK]`·`[!]`·`[X]`·`[i]` 글자 → `SeverityIcon`), 목록 `항목 추가`, 숫자 칸 −/+, 알림 제목과 상태 배지의
  단계 아이콘, 계층 창의 줄 종류(캔버스·레이어·화면 레이어·오브젝트, 숨김·꺼짐은 흐리게), 에셋 브라우저(종류별 아이콘 - 그림 없는 칸은 빈 테두리였다,
  폴더 - 이름 뒤 `/` 였다, 폴더 트리, 보기 전환), 인스펙터(컴포넌트 머리의 메뉴 단추 - 우클릭으로만 열렸다, 컴포넌트 추가, 오디오 재생·정지,
  뷰어에서 열기), 로그 창(지우기·자동 스크롤·등급 필터·줄 앞 등급), 메뉴 항목(저장·재생/정지·일시정지·한 프레임·레이어/오브젝트·에셋·컴포넌트 메뉴),
  게임 뷰의 상태, 확인·메시지 팝업, 통계 창 Solo, 프로젝트 설정의 추가·위로·새로 고침. 아이콘은 `EditorIcons.h` 의 55 개이고 `Icons::All` 이
  전부를 든다(목록 시험이 돈다). 쓰는 곳이 없던 `Gear`·`Filter` 는 지웠고, 스크립트 에셋 종류가 없어 `FileScript` 도 뺐다.
  **위젯.** `IconButton` 을 도구 막대 단추로 고쳤다(`##id` 가 곧 ImGui 이름, 줄 높이 정사각형, 잉크 가운데, `Selected` 칠함, `Caption`, 가이드 보고).
  `Icon`(콤보 앞)·`InlineIcon`(글자 앞, 같은 줄 글자가 칸 여백만큼 내려앉으면 같이 내린다 - 로그 필터에서 칸 뒤 아이콘이 3 픽셀 떠 있었다)·
  `Button(label, icon)`(이름을 숨겨 그리게 하고 아이콘과 이름을 얹는다 - Id 가 글자 단추와 같다)·`MenuItem` 의 `icon`(ImGui 의 아이콘 칸에는
  전각 빈칸만 넘겨 자리를 받고 아이콘은 그 칸에 잉크로 그린다)·`CollapsingSection` 의 `allowOverlap`(머리 위 단추가 마우스를 받는다)을 더했다.
  `DrawGlyphCentered` 는 크기를 받는다(에셋 칸의 큰 아이콘). 켜진 상태를 그리지 않던 `ToggleButton` 은 쓰는 곳이 없어져 지웠다.
  **Id.** 도구 막대 단추는 `##canvas_grid` 같은 고정 Id 이고, 둘 중 하나를 고르는 단추는 상태마다 다르다(`##canvas_gizmo_local`/`world`,
  `##canvas_unit_world`/`pixel`, `##canvas_view_world`/`screen`, `##assets_view_icons`/`list`, `##audio_play`/`stop`) - 글자 단추일 때 글자가 바뀌면
  Id 가 바뀌던 것과 같아 "눌렀더니 다른 상태를 말한다" 시험이 그대로 선다. 컴포넌트 머리의 메뉴 단추는 메뉴를 다 그린 뒤에 얹는다 - 우클릭 메뉴는
  바로 앞 항목에 붙으므로 단추를 먼저 그리면 머리의 우클릭이 단추로 옮겨 간다. ko `canvas_view.unit_*` 은 `단위: 유닛` → `유닛` 으로 줄였다(아이콘 뒤 글자).
  **시험.** 도구 막대 단추는 줄 높이의 정사각형이라 창 폭의 5% 간격으로 훑던 `FindItemAnywhereInWindow` 가 사이로 빗나갔다(로컬·월드 단추를
  못 찾았다). 새 도우미 `FindToolBarButton` 이 맨 앞의 이동 단추로 막대 높이를 찾고 그 줄을 3 픽셀씩 훑는다. 실제 에디터에서 툴바·계층 줄·로그
  필터·메뉴 아이콘·컴포넌트 메뉴 단추(눌러 메뉴가 열림)를 봤다.
  **검증.** 전체 시험 통과(`all tests passed.`). 뮤테이션은 돌리지 않았다 - 판정하는 셈은 D-277 의 잉크 가운데(뮤테이션 4/4)를 그대로 쓰고,
  이번에 바뀐 것은 단추의 모양과 Id 라 시험이 단추를 Id 로 찾는 것 자체가 검사다.

- **D-277. 에디터의 아이콘 글꼴은 Material Design Icons(`@mdi/font` 7.4.47)다. ImGui 는 32 비트 `ImWchar` 로 빌드하고, 아이콘은 잉크로 놓는다.**
  (2026-10-06, 사용자 지시: "Font Awesome 7 Free Solid 너무 종류가 없어", 후보 비교 뒤 "Material Design Icons ㄱㄱ". 실제 에디터의 레이어 줄을 보고
  "너무 아래에있네", 숫자로 맞춘 첫 고침에는 "하드코딩으로 보이는데 근본적인 해결책이 아닌건지? 예를 들어 눈 아이콘을 다른걸로 바꿔도 가운데가 유지되게".
  Updates: D-96(글꼴과 아이콘을 놓는 법이 바뀐다 - 본문 글꼴에 합치는 방식·경로 설정·`EditorIcons.h` 에 실제로 쓰는 것만 두는 규칙은 그대로다).)
  **고른 근거(잰 것).** npm 패키지의 CSS·코드 포인트 표에서 센 글리프 수: MDI 7,448 · Tabler 5,184 · Remix 3,229 · Bootstrap 2,078 · Lucide 1,889 ·
  Phosphor 1,512(굵기마다) · Codicons 639. MDI 는 TTF 를 패키지에 그대로 둔다(Bootstrap 은 woff 뿐이라 변환이 한 번 필요했다).
  라이선스는 글꼴·아이콘 모두 Apache 2.0(`LICENSE`). Remix 는 npm 에 Apache 로 적혀 있지만 2026-01 부터 자체 라이선스라 뺐다.
  **32 비트 글자.** 글리프가 U+F0001..F1D17 에 있다(BMP 밖, 자리 표시 `blank` 하나만 U+F68C). 16 비트 `ImWchar` 로는 UTF-8 을 읽을 때
  잘려 네모가 되므로 `imconfig.h` 에 `IMGUI_USE_WCHAR32` 를 켰다. 꺼지면 빌드는 지나고 화면만 네모가 되므로 `EditorTheme.cpp` 에
  `static_assert(sizeof(ImWchar) == 4)` 를 두었다. 합치는 범위는 `Icons::RangeBegin..RangeEnd` = U+F0000..F1FFF 다. ImGui 1.92 는 글리프를
  쓸 때 굽기 때문에 범위가 7 천 개여도 아틀라스가 미리 커지지 않는다.
  **아이콘은 잉크로 놓는다(`ProjectRule.md` §11.1).** 실제 에디터의 레이어 줄에서 눈의 가운데가 이름보다 3.5 픽셀 아래였고, **Font Awesome 일
  때도 같은 자리였다** - 글꼴이 아니라 놓는 법의 문제였다. 원인은 셋이고 모두 재서 갈랐다. (1) `TextButton` 이 글리프를 버튼과 같은 줄에
  이어 그려 줄의 글자 기준선 여백(`FramePadding.y` 3 픽셀)만큼 내려갔다. (2) 구운 글리프의 사각형(`Y0..Y1`)은 잉크에 꼭 맞지 않는다 -
  목록 손잡이(`drag-horizontal-variant`)는 사각형이 7 픽셀인데 칠해진 것은 위쪽 4 픽셀이라, 사각형으로 가운데를 잡으면 숫자보다 2 픽셀
  위에 섰다. (3) ImGui 글자의 잉크는 줄 상자 가운데보다 1 픽셀 아래다(맑은 고딕 15 픽셀). 처음에는 `GlyphOffset.y = -3.5` 로 맞췄으나
  눈 하나를 재서 고른 숫자라 뺐다. 대신 `Widget::DrawGlyphCentered` 가 **아틀라스의 픽셀로 잉크 상자를 재고**, 가로는 칸의 가운데,
  세로는 같은 칸의 본문 글자(`H` 의 잉크 가운데)에 맞춘다. 글자 하나뿐인 `TextButton`(레이어 눈·알림 닫기·목록 삭제 표시)은 저절로 이것을
  쓰고, 목록 손잡이와 경로 칸의 폴더 단추도 이것으로 그린다. 자리는 전처럼 글자 항목이 잡고 보이지 않게 둔다 - 줄 높이와 마지막 항목이
  그대로다. 목록 삭제 표시에 손으로 넣었던 `(0, -1)` 보정은 뺐다.
  **실측(시험이 백버퍼를 읽어 잰 밝은 픽셀).** 레이어 줄: 이름 154..161, 눈 154..161. 목록 첫 줄: 숫자 257..264, 손잡이 259..262, 삭제 표시 257..264.
  세 자리 모두 가운데가 같다.
  **바뀐 것.** `ThirdParty/FontAwesome/` 을 지우고 `ThirdParty/MaterialDesignIcons/`(TTF·`LICENSE`·README)를 두었다. 기본 경로
  (`EditorApplicationConfig::iconFontPath`, 호스트의 `--content-root` 기준 경로)와 `JBroEditorHost.vcxproj` 의 복사 단계가 새 폴더를 본다.
  `EditorIcons.h` 의 이름(`GripLines`·`Xmark`·`Eye`…)은 그대로 두고 값만 MDI 글리프로 바꿨다(`drag-horizontal-variant`·`close`·`cog`·`eye`·
  `eye-off`·`filter`·`magnify`·`folder-open`).
  **시험.** 목록 시험이 숫자로 적은 두 코드 포인트를 보던 것을, `Icons` 의 글리프 여덟 개를 ImGui 가 UTF-8 에서 읽은 값으로 바꿔 모두 글꼴
  안에 있는지 본다 - 글꼴과 글자 읽기(32 비트)를 함께 본다. 목록 시험과 계층 눈 시험은 화면을 읽어 아이콘과 옆 글자(값 칸의 숫자, 오브젝트
  이름)의 밝은 픽셀 위아래를 재고 가운데가 반 픽셀 안인지 본다 - 그리는 쪽의 셈으로 재면 같이 틀려도 지나므로 화면을 읽는다.
  **뮤테이션 4/4.** 잉크 대신 글리프 사각형으로 맞추기·글자 높이 보정 빼기·`TextButton` 이 글리프를 글자로 그리기·목록 손잡이를 글자로 그리기가
  모두 죽는다. 처음에는 허용 오차가 1 픽셀이라 둘(보정 빼기·손잡이를 글자로)이 살아남았다 - 둘 다 1 픽셀 어긋남이었고, 맞춘 결과가 0 픽셀이라
  반 픽셀로 좁혔다.
  ~~`[열림]` 위키 `09-Editor.md` 에 "FontAwesome 아이콘" 을 못 옮긴 것으로 적은 옛 문장이 있다(D-96 에서 이미 옮겼다). 위키 수정은 사용자 확인을 기다린다.~~ → D-431 로 위키가 없어졌다.

- **D-276. 캔버스 뷰의 선택은 바운드 사각형과 실제 외곽선을 둘 다 그린다. 실제 외곽선은 기존처럼 GPU 로 마스크를 키워 둘레만 칠한다.**
  (2026-10-05, 사용자 지적: "스프라이트 렌더러 선택 시 외곽선은 왜 폐기된거임?", 돌린 흰 사각형에 축 정렬 사각형만 선 화면을 보이며
  "선택 외곽선이 제대로 되어있다고? … 기존엔진 제대로 안본거지?", 이어서 "기존엔진은 지금처럼 전체 바인드영역 렉트랑 실제 외곽선 둘 다 그렸어".
  Updates: D-149.)
  지금까지는 텍스처가 있는 스프라이트에만 미리 구한 알파 윤곽선(D-149)을 ImGui 선으로 그렸고, **그것을 그리면 사각형을 그리지 않았다**.
  윤곽선을 못 구하는 것(텍스처 없는 스프라이트·텍스트)은 회전을 무시한 축 정렬 사각형만 남았다. 기존 엔진은 `COutlineRenderer2D` 로
  고른 스프라이트를 그려진 그대로 마스크에 그리고, 가로·세로로 2 픽셀 키워 키운 곳이면서 마스크 밖인 픽셀만 노랗게 칠했다.
  (기존 소스에는 `CCanvasViewContour::DrawOutlinesImGui` 도 있지만 부르는 곳이 없다.)
  - **렌더러**: `CameraParams` 에 `outlineMask`·`outlineScratch`·`outlineColor`·`outlineWidth` 를 두었다. 셋이 다 있으면 그 뷰를 그린 직후
    `RecordOutline` 이 화면을 덮는 사각형 패스 둘을 기록한다 - ① 마스크를 가로로 키워 임시 텍스처에(덮어쓰기), ② 임시 텍스처를 세로로 키우며
    키운 곳이면서 마스크 밖만 색을 칠해 뷰의 타깃에(알파 섞기). 새 셰이더 `BuiltinOutlineGrow.hlsl`·`BuiltinOutlineComposite.hlsl`(공통 `BuiltinOutline.hlsli`)이
    세 백엔드 바이트 코드로 있다. **Vulkan 백엔드는 진입점을 `VSMain`·`PSMain` 이름으로 묶으므로** 패스마다 파일을 나눴다 - 한 파일에 진입점
    둘을 두었더니 Vulkan 에서만 파이프라인이 서지 않아 렌더러가 뜨지 않았다. 텍스처는 `Load` 로 읽어 크기 상수가 없다. 키우는 폭은 8 픽셀까지다.
  - **편집 뷰 요청**: `EditorViewDesc` 에 고른 오브젝트의 인스턴스 번호 배열과 마스크·임시 텍스처를 두었다. 에디터가 캔버스 뷰 텍스처와
    같은 크기·포맷으로 둘을 만들고 놓는다(프레임 안에서는 자원을 만들 수 없다). 번호 배열은 에디터의 멤버라 그 프레임의 그리기까지 산다.
  - **2D 렌더 브리지**: 고른 것이 있으면 본 뷰보다 **먼저** 같은 카메라로 마스크 뷰를 내고(투명하게 지운다) 고른 오브젝트의 스프라이트만 넣는다.
    본 뷰에는 마스크·임시 텍스처와 폭 2 를 건다. 자손은 따로 고른 것만이다 - 캔버스 뷰의 고르기가 자손까지 담는다(D-253·D-254).
  - **캔버스 뷰**: 바운드 사각형(주황, 주된 선택은 진하게)은 **늘** 그린다. ImGui 윤곽선(`DrawSpriteContour`)은 지웠다.
    `EditorSpriteContours` 는 이제 이 그리기에 쓰이지 않는다(그것을 재는 시험만 남았다).
  - 3D 의 편집 뷰는 이 값을 읽지 않는다. 화면 레이어(UI 보기)에서도 같은 규칙으로 고른 것의 외곽선이 선다.
  시험: `TestTheSelectionOutlineFollowsTheDrawnPixels` 가 45 도 돌린 텍스처 없는 2 x 2 사각형을 고르고 화면을 읽는다 - 마름모 변 바로 바깥이 노랗고,
  안쪽은 흰색이며, 변에서 12 픽셀 바깥은 노랗지 않고, 축 정렬 바운드 사각형의 변은 주황이며, 고르지 않으면 노란 선이 없다. 측정 자리는 로컬 축
  기즈모의 화살표가 놓이는 위쪽 대각선을 피한다(처음에 그 자리를 재서 화살표의 빨강을 읽었다). 렌더러 계약 시험의 파이프라인 수는 8 이다.
  마스크 뷰를 끄는 뮤테이션과 바운드 사각형을 빼는 뮤테이션이 이 시험에서 죽는다(마스크 뮤테이션의 첫 실행은 앞쪽의 키보드 시험이 흔들려 멈춰, 다시 돌려 확인했다).
- **D-275. 캔버스 뷰 격자의 숫자는 월드의 칸 번호로 고른다 - 배율만 간격을 바꾸고, 화면을 옮겨도 같은 선에 같은 숫자다.**
  (2026-10-05, 사용자 지적: "캔버스 뷰에서 그리드 격자 단위 표시가, 자꾸 위치별로 갱신해서 눈아픈데 4 -> 2 -> 4 -> 2 자꾸 왓다갓다거려.
  그냥 명백한 기준을 만들면 안됨?" Updates: D-144·D-162.)
  예전에는 보이는 첫 선부터 숫자를 붙이고, 앞 숫자와 겹치면 건너뛰었다. 숫자가 붙는 선이 **화면 왼쪽 끝에서 첫 선이 어디냐**에 달려,
  화면을 칸보다 조금만 옮겨도 붙는 선이 하나씩 엇갈렸다(2·4·6 → 1·3·5).
  - 이제 `ChooseLabelStride` 가 **배율만으로** 몇 칸마다 숫자를 붙일지(1·2·5·10·20·50 … 칸) 정한다. X 는 기준 글자 `-00000` 의 폭에
    24 픽셀을 더한 만큼, Y 는 글자 높이의 2.2 배만큼 칸 사이가 벌어지는 가장 작은 값이다.
  - 숫자는 **칸 번호가 그 배수인 선**에만 붙는다. 0 은 늘 들어가고, 화면이 어디를 보든 같은 선에 같은 숫자다. 줌을 바꿀 때만 바뀐다.
  - 아래쪽 X 숫자 줄과 겹치는 Y 숫자를 건너뛰는 것은 그대로다(화면에 고정된 자리라 위치에 따라 엇갈리지 않는다).
  시험: `TestTheCanvasViewGridLabelsStayOnTheirLines` 가 카메라를 칸보다 작게 다섯 번 옮겨 보고, 숫자가 붙은 값이 모두 같은 간격의 배수이고
  간격이 그대로이며 원점에 늘 숫자가 있는지 본다. 숫자를 붙이는 기준을 보이는 첫 선으로 되돌리는 뮤테이션이 이 시험에서 죽는다.
  시험이 읽도록 `EditorApplication::SetCanvasViewCamera`·`GetCanvasViewGridLabelsX` 를 두었다.
- **D-274. 성능 규칙(`ProjectRule.md` §9 의 프레임 경로 금지)은 게임이 도는 프레임 경로의 MUST 이고, 에디터 화면에서는 권고다.** (2026-10-05, 사용자 정정
  "매 프레임 문자열 비교 금지 규칙은 게임 프레임워크에서야. 에디터에서는 지키면 좋으나, 필수는 아니라 권고임. 심지어 가이드는 성능이 중요하지 않기 때문에".
  Updates: D-54 - 정상 프레임의 할당 0 회·조회 0 회 계약은 그대로 게임 프레임(캔버스·렌더러·스크립트 훅)의 것이고, 에디터 패널·가이드의 판단은 그 대상이 아니다.)
  `dynamic_cast`·힙 할당·문자열 생성과 비교를 매 프레임 경로에 두지 않는 MUST 는 게임 실행(에디터의 재생 포함)이 도는 경로에 건다. 에디터 화면의 코드는
  지키는 것이 좋지만, 읽기 쉬움과 맞바꿀 수 있다. 에디터가 그리는 게임 뷰·캔버스 뷰의 렌더러 경로(§2 의 정상 렌더 프레임 MUST)는 렌더러의 것이라 그대로다.
  처음 쓰는 곳: 가이드의 `field.edit` 가 매 프레임 필드 값을 글자로 읽어 견준다(D-273).

- **D-273. 가이드의 필드 단계는 `Value` 로 기다릴 값을 적고, 할 수 없는 단계는 다음 단추가 없어도 까닭을 적는다.** (2026-10-05, 사용자가 실제 에디터에서
  시험 가이드를 돌리다 "shape를 Box로 둔 채 넘어가는거 내가 해봤는데 그냥 넘어가지더라?", 이어서 "그건 그 가이드만을 위해 하드코딩 해야하는거 아님?" 에
  리플렉션으로 어느 필드에나 같은 코드라고 답하자 "실수처리는 분명 방법이 있을거라고 본다". Updates: D-267 - 단계의 키에 `Value`·`Tolerance` 가 더해지고,
  `Component` 를 적은 `Field` 는 읽을 때 그 필드가 있는지 본다. 계획은 [guide-focus-plan.md](./guide-focus-plan.md) §2.14·§3 의 12 단계.)
  (1) **값의 생김새는 리플렉션이 안다**: 필드의 지금 값을 `SetPropertyCommand::ReadValue`(실행 취소가 되살릴 값을 뜨는 길)로 글자로 읽고, 가이드에 적은 YAML 과
  같은 모양의 조각(칸·키·여닫음)으로 펴서 조각마다 견준다. enum 은 이름, bool 은 `true`, `Vector2` 는 블록 차례열이다. 필드마다 맞추는 코드가 없다.
  (2) **숫자 칸은 허용 오차**(`Tolerance`, 기본 0.0005 - 인스펙터가 보이는 소수 셋째 자리의 반)로 견준다. 글자째 견주면 `0.4` 와 `0.400` 이 다르다.
  (3) **못 읽히는 값은 읽을 때 거절한다**: `Field` 없는 `Value`, `Value` 없는 `Tolerance`, 컴포넌트에 없는 필드, 코덱이 있는 단순한 값이면 그 타입으로 읽히지 않는 값.
  (4) 끝은 여전히 다음 단추다. 막힌 까닭에 필드와 값을 적는다("먼저 shape 값을 Polygon(으)로 바꾸세요").
  (5) **다음 단추가 없는 단계도 막힌 까닭을 말풍선 한 줄에 적는다.** `collider.point_move` 는 캔버스 뷰가 편집하는 것과 같은 콜라이더와 포인트를 보고, 포인트로
  모양을 정하는 콜라이더가 없거나 그 번호의 포인트가 없으면 까닭을 적는다. 전에는 Box 인 채로 들어서면 `콜라이더 편집` 을 켠 뒤 포인트가 그려지지 않아
  경로가 끊길 뿐이었다(사용자가 본 것은 그 앞 단계에서 다음이 눌린 것이다).
  (6) 검증: 시험 둘, 변이 18 개 가운데 17 개가 잡혔다(맵 값의 키 비교만 살아남았다 - §3 의 12 단계, §4).
  (7) **같은 타입의 컴포넌트가 둘이면 첫째를 가리킨다**(사용자가 실제 에디터에서 찾았다: 콜라이더가 이미 있는 오브젝트에서 구멍이 멈추지 않고 인스펙터가 오르내렸다).
  표식이 타입과 필드 이름뿐이라 둘째의 같은 줄도 같은 대상이었고, 두 줄이 서로 그리로 굴렸다. 인스펙터는 그 타입의 첫째에만 표식을 단다. 시험이 고치기 전 코드에서 재현했다.

- **D-272. 가이드는 캔버스 뷰의 기즈모 손잡이와 폴리곤 포인트를 가리키고, 점은 둥글게 뚫는다.** (2026-09-30, 반례 ⑦. 사용자 지시 "캔버스 건은 스프라이트
  렌더러의 min max, 없으면 포인트 기반 작은 원으로 포커스", "애초에 에디터가 오브젝트 바운딩박스 계산해놓지 않난?", 이어서 "ㅇㅋ 그거도 해". Updates: D-268 - 행동 표에
  메뉴 항목이 아닌 행동 넷과 `Point` 인자를 더한다. 계획은 [guide-focus-plan.md](./guide-focus-plan.md) §2.13·§3 의 11 단계.)
  (1) **오브젝트의 자리는 이미 클릭 고르기와 같은 상자였다**(`CanvasViewPanel::GetWorldBounds` - 스프라이트의 크기·피벗·회전, 글자 블록, 없으면 원점 둘레의
  작은 상자). 달라진 것은 그릴 것이 없는 오브젝트를 **둥근 구멍**으로 뚫는 것 하나다(`GetWorldBounds` 의 `drewNothing`).
  (2) **둥근 구멍**: `EditorGuideFocus::Report`·`Widget::ReportGuideTarget` 의 `round`, `IsHoleRound`. 막은 사각형을 뺀 뒤 그 안에서 내접하는 타원 밖의 네 귀퉁이를
  다시 칠하고 테두리를 타원으로 그린다. 누를 수 있는 자리(허용 영역)는 여전히 그 사각형이다 - 귀퉁이 몇 픽셀은 가려져 보여도 눌린다(§4).
  (3) **새 대상**: `GizmoModeButton(모드)`(열림은 그 모드가 켜져 있는가), `GizmoHandle(모드, 축)`(자리는 집기가 쓰는 모양 - 축은 집는 거리만큼 부풀린 선분,
  가운데와 회전 고리는 둥글다), `ColliderEditButton()`(새 `Widget::ToggleButton` - 열림은 켜져 있는가), `PolygonPoint(번호)`(둥글다). 손잡이와 포인트가 선
  오브젝트가 화면 밖이면 카메라를 그리로 옮긴다.
  (4) **새 행동**: `object.move`(이동 → 가운데 손잡이) · `object.rotate`(회전 → 고리) · `object.scale`(크기 → 가운데) 는 끝이 `Gizmo` 커맨드,
  `collider.point_move`(`콜라이더 편집` → `Point` 번 포인트, 기본 0) 는 `Set Property` 커맨드다. 모두 적힌 오브젝트 하나만 고르고 시작하고, 끝나며 그 오브젝트를
  남긴다. `SetPropertyCommand::GetSubject` 가 값을 바꾼 컴포넌트의 오브젝트를 돌려준다(D-268 의 "오브젝트를 다루는 새 커맨드는 `GetSubject`"). 2D 캔버스 뷰만이다.
  (5) 사용자 보고 "캔버스 빈 곳 눌러도 오브젝트 포커스 해제 안됨" 은 재현하지 못했다 - 오브젝트를 골라 두고 빈 곳을 한 번 누르면 풀렸다. 코드상 안 풀리는
  경우는 가이드의 막 밖을 누른 것, 기즈모 손잡이 위를 누른 것, 두 번 눌러 오브젝트 안에 **들어간** 상태(빈 곳을 두 번 눌러야 한 층 나온다)다. 사용자에게 어느 경우인지 물었다.
  (6) 검증: 시험 다섯을 더했다 - 모델이 둥근 대상을 알고 네모 대상은 아니다 / 옮기기: 이미 이동 모드면 가운데 손잡이로 곧장 가 둥글게 뚫고, 끌면 오브젝트가 옮겨지고 `Gizmo` 가 끝을 알리며, 화면 밖 오브젝트면 카메라를 옮겨 손잡이가 뷰 안에 선다 / 돌리기: 회전 단추를 사용자가 누를 때까지 기다린 뒤 고리를 둥글게 뚫고, 고리를 끌면 돈다 / 포인트: `Point` 를 받지 않는 행동·음수·글자를 거절하고 목록에 행동 넷과 `Point` 가 적힌다, `콜라이더 편집` 을 켜면 2 번 포인트로 가 둥글게 뚫고 끌면 `Set Property` 가 끝을 알린다, `End: target` 이면 포인트를 잡는 것으로 끝난다 / 그릴 것이 없는 오브젝트는 둥글고 스프라이트를 붙이면 네모이며, 막 창의 꼭짓점 수로 귀퉁이를 다시 칠한 것을 본다. **변이 14 개가 모두 잡혔다**(실패한 단언의 글로 확인). 처음 돌렸을 때 둘이 남았다 - 화면 밖 오브젝트로 카메라를 옮기는 변이는 시험이 없어 살아남아 시험을 더했고, 포인트를 잡은 눌림을 빼는 변이는 상관없는 시험(키보드 Esc)의 흔들림으로 죽어 보였으나 따로 돌리니 살아남았다 - `End: target` 시험을 더해 잡았다. 실제 에디터(2026-09-30): 제어 포트로 "오브젝트 추가 → `$made` 옮기기" 를 보내, 둘째 단계에서 기즈모 가운데 손잡이만 둥글게 뚫린 것을 찍었다.

- **D-271. 가이드는 목록의 한 항목까지 가리키고, 가리킨 것이 회색이면 까닭을 적는다.** (2026-09-30, 사용자 지시 "④⑥ 먼저 해" - 반례 ④ 목록의 항목,
  ⑥ 회색 항목. Updates: D-268 - (1)의 인스펙터 칸 그릇이 목록의 항목까지 가고, `component.add` 가 오브젝트 메뉴에도 든다. 계획은
  [guide-focus-plan.md](./guide-focus-plan.md) §2.12·§3 의 10 단계.)
  (1) **목록의 항목에 표식을 단다.** 새 대상 `GuideFocusTargets::ComponentListItem(타입 번호)` 를 인스펙터의 컴포넌트 추가 목록(`FilterCombo::ItemTargets`)과
  오브젝트 메뉴의 `컴포넌트 추가` 하위 메뉴의 항목이 함께 단다 - 한 번에 열린 목록은 하나다. 하위 메뉴 자체는 `Action("component.add")`, 그 안의 갈래 하위 메뉴는
  `ComponentCategoryMenu(번역하지 않은 갈래 이름)` 이다.
  (2) **`component.add` 에 `Component` 를 적으면 그 항목까지 간다.** 인스펙터 길은 `칸(사용자가 연다) → 항목`, 오브젝트 메뉴 길은 `줄 우클릭 → 컴포넌트 추가 → 갈래 →
  항목` 이고 셋 다 사용자가 연다. 항목을 가리키는 단계는 키보드를 닫는다 - 검색에 글자를 치면 그 항목이 걸러져 사라진다. 적지 않으면 전처럼 칸(또는 하위 메뉴)이
  끝이고 검색을 쓴다. 메뉴 표에서 인스펙터 칸을 맨 앞으로 옮겨, 오브젝트를 적어도 길을 적지 않으면 붙인 것이 바로 보이는 인스펙터로 간다.
  (3) 콤보 트리거는 **목록이 떠 있는가**를 열림으로 알린다(전에는 늘 닫힘) - 그래야 칸에서 항목으로 한 칸 들어간다.
  (4) **회색 항목은 `enabled` 와 까닭을 알린다**(`EditorGuideFocus::Report`, `Widget::Internal::ReportLastItem`). `MenuItem`·`BeginMenu`·목록의 항목이 넘긴다.
  모델은 까닭을 베껴 들고(`GetDisabledReason`) **지금 칸이 이번 프레임에 회색으로 그려졌으면** `IsCurrentDisabled` 가 참이다. 말풍선이 "지금은 누를 수 없습니다:
  <까닭>" 을 적는다 - 까닭은 위젯이 이미 툴팁으로 쓰는 글자다("복사해 둔 것이 없습니다", "이미 추가됨"). 구멍만 뚫고 기다리면 왜 안 눌리는지 모른다.
  (5) 시험을 쓰다 **빈자리 메뉴의 `붙여넣기` 에 표식이 없던 것**을 찾았다(D-268 의 결함). 행동 표에는 빈자리 길이 있었지만 그 항목이 그려지지 않아 늘 편집 메뉴로
  넘어갔다. 표식을 달았다.
  (6) 검증: 시험 넷을 더했다 - 모델이 지금 칸의 회색과 그 까닭을 베껴 안다(지금 칸이 아닌 칸·그려지지 않은 프레임은 아니다, 긴 까닭은 잘린다) / 인스펙터 목록의 그 항목까지 가고 나머지는 막이 덮으며 키보드를 닫고, 누르면 붙는다 / 회색 항목에서 모델이 까닭을 알고 말풍선이 한 줄 커진다(이미 붙은 트랜스폼 · 복사해 둔 것이 없는 빈자리 붙여넣기) / 오브젝트 메뉴의 하위 메뉴 · 갈래 · 항목을 차례로 올려 열고 누르면 붙는다, 길을 적지 않으면 인스펙터가 먼저다. **변이 14 개 가운데 13 개가 잡혔다**(실패한 단언의 글로 확인). 하나(그려지지 않은 칸의 회색 검사)는 `BeginFrame` 이 이미 켜진 것으로 비워 두어 같은 뜻이라 조건을 지웠다. 말풍선의 회색 한 줄을 빼는 변이는 처음에 살아남아(글자를 읽는 시험이 없다) 말풍선 높이로 잡았다. 실제 에디터(2026-09-30): 제어 포트(3664)로 가이드를 보내, 인스펙터 목록에서 SpriteRenderer2D 한 줄만 뚫린 것과 빈자리 메뉴의 회색 붙여넣기에 "지금은 누를 수 없습니다: 복사해 둔 것이 없습니다" 가 뜬 것을 찍었다. SpriteRenderer2D 는 여럿 붙일 수 있어 두 번째도 회색이 아니다 - 회색 목록 항목은 트랜스폼처럼 하나만 붙는 타입이다.
  (7) **다 한 뒤의 말풍선과 구멍을 고쳤다**(2026-09-30, 사용자 지적 "스프라이트 렌더러를 추가하니까 콤보가 닫히면서 다시 컴포넌트를 추가하라고
  전단계로 돌아가", 이어서 "2번에서 넘어가면 완료가 뜨는데 문구는 안달라져서 헷갈리게 해놨네"). 단계는 끝나 확인을 기다렸는데, (a) 고르면 목록이 닫혀
  기구가 추가 칸으로 한 칸 물러났고 D-267 의 "확인을 기다리는 동안 경로 끝이 안 보이면 첫 칸으로" 는 그 칸이 보여 걸리지 않았다 - 다시 추가하라는 것처럼
  칸을 가리켰다. (b) 말풍선은 단계의 제목·본문("목록을 열고 … 누르세요")을 그대로 두고 흐린 한 줄만 붙였다. 이제 확인을 기다리는 동안 **지금 칸이 경로
  끝보다 앞이어도** 첫 칸(그 일을 한 패널)으로 물러나고, 말풍선은 걸음 표시 "완료" · 가이드의 제목 · "다 했습니다. 확인을 누르면 가이드를 마칩니다." 로
  바뀐다. 시험이 구멍이 패널로 물러나는 것을 잰다(새 조건을 빼는 변이가 그 단언에서 죽는다). 말풍선의 글자는 글자를 읽는 시험이 없어 실제 에디터로 본다.

- **D-270. 에디터는 제어 포트 `127.0.0.1:3663` 을 연다 - 밖의 프로세스가 글로 가이드를 켠다.** (2026-09-29, 사용자 지시 "차후를 위하면 포트는 여는게
  맞는 것 같은데. 애초에 에디터 호스트잔아. 3663으로 열어서 통신해". Updates: D-267 - (8)의 "건네는 길은 같은 프로세스 안의 호출이다" 에 밖의 길을 더한다.
  에디터 안의 호출은 그대로다. Updates: D-97 - 호스트 인자에 `--control-port` 를 더한다. 계획은 [guide-focus-plan.md](./guide-focus-plan.md) §2.11·§3 의 9 단계.)
  (1) D-267 은 사용자의 "호스트를 통해 신호 못주나?" 를 "에디터 안의 에이전트가 같은 프로세스에서 부른다" 로 읽어 밖에서 들어올 길이 없었다. 그래서 실행 중인
  에디터에 가이드를 보낼 수 없었다("호스트에 니가 메세지 보내라고").
  (2) **`EditorApplication` 이 `EditorApplicationConfig::controlPort` 로 연다**(0 이면 열지 않는다 - 테스트의 기본). 에디터 호스트가 `EditorControlPort::DefaultPort`
  (3663)를 주고 `--control-port <번호>`(0 이면 끔)로 바꾼다. 소켓은 플랫폼의 `CreateSocketProvider` 로 받는다(D-122 의 규약). 못 열면(에디터를 둘 띄웠다)
  경고를 남기고 포트 없이 돈다.
  (3) **루프백에만 연다.** `IStreamSocket::Listen` 은 모든 주소(`INADDR_ANY`)에 열었다 - 에디터를 움직이는 포트가 같은 망에 열리면 안 되므로
  `ListenLoopback` 을 더했다(Winsock 은 `INADDR_LOOPBACK`, 메모리 소켓은 `Listen` 과 같고, 웹은 거짓).
  (4) **글은 첫 줄이 명령, 그 뒤가 본문이고 `...` 한 줄로 끝난다**(YAML 의 문서 끝 표시). 답도 `ok` 나 `error: <까닭>` 한 줄 뒤에 본문과 `...` 이다.
  명령은 `guide.start`(본문이 가이드) · `guide.stop` · `guide.status` · `guide.catalog`. 길이를 앞에 적는 이진 틀보다 사람이 손으로 쳐 볼 수 있고,
  가이드가 이미 YAML 이라 본문을 따로 감싸지 않는다. 끝 표시 없이 64 KB 를 넘으면 까닭을 답하고 끊고, 접속은 넷까지다(다섯째는 까닭을 듣고 끊긴다).
  (5) 프레임마다 `Tick` 첫머리(UI 보다 먼저)에서 메인 스레드가 한 번 돈다 - 가이드는 메인 스레드의 것이다. 접속이 없으면 받을 것을 묻고 돌아간다.
  (6) 검증: 시험 셋을 더했다 - 메모리 소켓으로 형식 전체(목록 · 한 번에 둘 · `\r\n` · 나눠 온 글 · 못 읽는 가이드는 까닭 한 줄로 답하고 돌던 가이드를 둔다 · 모르는 명령 · 명령 없는 글 · 멈춤 · 끝 표시 없는 64 KB 는 까닭을 듣고 끊김 · 다섯째 접속) / 실제 에디터가 `controlPort` 로 Winsock 루프백에 열고 틱마다 답하며, 닫으면 번호를 놓는다 / 실제 에디터의 포트가 이 기계의 바깥 주소로는 붙지 않는다(`EditorControlPortTests.cpp`). 네트워크 시험에 `ListenLoopback` 이 바깥 주소를 거절하는 것을 더했다 - 대조로 `Listen` 한 포트는 같은 주소로 붙는 것을 먼저 본다. **변이 11 개 중 10 개가 잡혔다**(실패한 단언의 글로 확인). 에디터가 `Listen` 으로 여는 변이는 처음에 살아남았다 - 에디터 시험이 루프백으로만 붙어서다. 바깥 주소 시험을 더해 잡았다. 남은 하나(까닭의 줄바꿈을 공백으로 바꾸지 않는 변이)는 지금 까닭에 줄바꿈이 들어갈 입력이 없어서다. 실제 에디터(2026-09-29): 워크트리 빌드의 `JBroEditorHost.exe` 를 띄워 파이썬 소켓으로 `3663` 에 `guide.start` 를 보냈다 - 로그에 "the control port listens on 127.0.0.1:3663" 이 서고, 세 단계 가이드(`object.create` → `$made` 에 `component.add` → `$made` 의 `Transform2D.position`)가 한국어 원문 말풍선으로 1 → 2 → 3 단계를 따라갔으며 `guide.status` 가 단계마다 맞게 답했다. 처음 쓴 시험 도우미가 접속이 받아지기 전의 `WouldBlock` 에서 포트를 돌리지 않고 제자리를 돌아 시험이 멈췄다 - 보내는 동안 포트를 돌리게 고쳤다.

- **D-269. 가이드 도중에 생긴 오브젝트는 `$단계Id` 로 받는다 - 단계가 끝나며 남긴 에디터 번호다.** (2026-09-29, 사용자 지시 "반례 ③ 단계 사이 참조부터
  구조 잡아봐", 한 줄 행동(D-268)을 먼저 하고 "끝나면 커밋하고 ③ 이어서 해". Updates: D-267 - (4)의 오브젝트 인자에 `$단계Id` 를 더하고, 들어설 수 없는 단계를
  앞으로 건너뛰던 것을 받을 것이 빈 경우에는 남긴 단계로 돌아가게 바꾼다. 계획은 [guide-focus-plan.md](./guide-focus-plan.md) §2.10·§3 의 8 단계.)
  (1) 가이드를 짓는 때에는 없던 오브젝트(도중에 만든 것)를 가리킬 길이 없었고, `Selection` 은 사용자가 사이에 다른 것을 고르면 빗나갔다(계획 §4 반례 ③).
  (2) **단계는 끝날 때 오브젝트를 남긴다**(`GuideStep::result`) - 커맨드로 끝나면 맞은 커맨드가 다룬 것, 선택이면 끝날 때 선택된 것. `EditorGuide` 가 한 편
  동안 에디터 번호로 들고(`GetResult`) 켤 때 비운다. 번호라서 지웠다 되돌려도 같은 오브젝트다. 끊겨서 넘어간 단계는 남기지 않는다.
  (3) **뒤 단계는 `Object`·`Parent` 에 `$단계Id` 로 받는다.** 앞에 없는 단계나 남기지 않는 행동을 가리키면 읽을 때 거절한다. 문법은 블록 모양보다 짧고
  틀리기 어려운 `$` 로 했다(제안의 권고 - 사용자는 순서만 정했다).
  (4) **받은 것을 잃으면 남긴 단계로 돌아간다** - 들어설 때 비었으면 `retreatOnMissing`, 도중에 사라지면 `retreatOnBreak`. `RetreatTo` 를 적으면 그쪽이다.
  (5) 검증: 가이드 시험 셋을 더했다. **변이 11 개 중 10 개가 잡혔다**(실패한 단언의 글로 확인). 켤 때 결과를 비우지 않는 변이는 처음에 살아남았다 - 앞 가이드가 남긴 것이 지운 오브젝트라 새어 들어도 빈 결과와 같아 보였다. 앞 가이드가 살아 있는 오브젝트를 남긴 채 멈추게 고쳐 잡았다. 남은 하나(끊겨서 넘어간 단계도 결과를 남기는 변이)는 결과를 남기는 단계가 끊기는 경우를 만드는 시험이 없어서다(계획 §4).

- **D-268. 가이드의 행동은 한 줄이다 - 길은 메뉴가 짓고, 끝은 커맨드가 알린다.** (2026-09-29, 사용자 문의 "행동별로 object.select 이렇게 다
  하나하나 만들어야하는거야?", 제안에 "ㅇㅇ 그 순서로 진행해" - 반례 ③(단계 사이 참조)보다 먼저. Updates: D-267 - (1)의 행동 표를 메뉴 표와 한 줄 행동으로
  다시 짜고, (5)의 "판정은 행동이 든다" 를 메뉴 항목에서는 "커맨드가 알린다" 로 바꾼다. 계획은 [guide-focus-plan.md](./guide-focus-plan.md) §2.9·§3 의 7 단계.)
  (1) **길은 메뉴(그릇)가 짓는다.** 오브젝트 메뉴·빈자리 메뉴·편집 메뉴·파일 메뉴·인스펙터의 컴포넌트 추가 칸, 다섯 그릇의 길을 메뉴 표에 한 번 적는다.
  오브젝트가 적혔는지로 그릇이 갈린다(`object.create` 는 `Parent` 가 있으면 부모의 메뉴, 없으면 빈자리 메뉴).
  (2) **끝은 커맨드가 알린다.** `EditorCommandManager` 가 최근 실행 32 개의 이름과 다룬 오브젝트(`EditorCommand::GetSubject`, 에디터 번호)를 적고, 단계는
  들어선 뒤 새로 적힌 것만 훑는다. 되돌리기·다시 하기는 세지 않는다. 대상과의 사이는 행동이 적는다(그것 · 그것의 자식 · 상관없음). 커맨드가 없는 항목은 누르면 끝이다.
  (3) **그래서 메뉴 항목인 행동은 행동 표 한 줄과 항목의 표식 한 줄이다.** 행동은 열둘이다. 메뉴 항목이 아닌 `object.select`(선택은 커맨드가 아니다)와
  `field.edit`(필드 줄이 대상이다)만 전용 함수를 둔다.
  (4) 대상의 에디터 번호는 단계에 들어설 때 적는다 - 지우는 일을 판정할 때 오브젝트는 이미 없다.
  (5) 새 대상: 계층 창과 캔버스 뷰의 빈자리 메뉴(`HierarchyBackground`·`CanvasViewBackground`). `게임 빌드` 항목의 표식은 `Action("game.build")` 이다.
  (6) 검증: 가이드 시험 여섯을 더했고(실행 기록, 빈자리 두 길로 만들기, 부모 메뉴로 자식 만들기, 부모 해제, 이름·대상·타입 판정), 변이 19 개 중 18 개가
  잡혔다. 남은 하나(오브젝트를 받지 않는 메뉴를 막는 검사)는 계획 §4.

- **D-267. 가이드를 글자(YAML)로 적는다. 적는 것은 경로가 아니라 행동이고, 행동이 제 길을 안다.** (2026-09-29, 사용자 문의 "이걸 직렬화로
  제어할 수 있게 구조 짤 수 있어? 나중에 에이전트한테 유저가 물어보면 유동적으로 에이전트가 만들어서 안내해줄 수 있게", "오브젝트 삭제는 자신의
  루트를 알아서, 가이드포커싱만 유도해도 갈 수 있게". 열린 넷에 대한 답: "규칙상은 코드 내에서. 명확하지 않다면 이 부분 수정해", "인스턴스아이디로",
  "호스트를 통해 신호 못주나? … 우리 에디터 내장 에이전트 말한거긴함", "text: {쓸 키} string: loc:", "오브젝트 선택하면 자동으로 넘어가고 그런거
  있었잔아? 그런거도 생각해야됨". Updates: D-251 - 계획 §2.6 의 "파일 형식은 `[열림]`" 을 닫고, 내장 가이드를 C++ 에서 글자로 옮긴다.
  계획은 [guide-focus-plan.md](./guide-focus-plan.md) §2.8·§3 의 6 단계.)
  (1) **단계에는 `Do: object.delete` 처럼 할 일을 적는다.** 경로를 적게 하면 적는 쪽이 계층의 조상 사슬과 저장되지 않는 에디터 번호까지 알아야 한다.
  일에 드는 길은 에디터의 행동 표(`EditorGuideActions.cpp`)가 안다 - 행동 다섯(`object.select`·`object.delete`·`field.edit`·`component.add`·`game.build`).
  (2) **오브젝트 삭제의 길은 셋이다**: 계층 줄의 우클릭 메뉴 · 캔버스 뷰의 우클릭 메뉴 · 편집 메뉴(그 오브젝트 하나만 고른 뒤). Del 단축키는 가리킬
  위젯이 없고 가이드 중에는 단축키가 돌지 않는다. 두 우클릭 메뉴는 한 벌(D-132·D-170)이라 삭제 항목의 표식(`GuideFocusTargets::Action`)은 한 번이다.
  `Via` 를 적지 않으면 지을 수 있는 첫 길로 가고, 그 길이 끊기면 다음 길로 간다(`GuideStep::nextRoute`).
  (3) **새 대상 둘**: 계층 줄의 우클릭 메뉴(`HierarchyObjectMenu` - 줄과 자리는 같고 열림이 "메뉴가 떠 있는가" 다)와 캔버스 뷰의 오브젝트
  (`CanvasViewObject` - 화면에 비친 사각형을 뷰로 자르고, 화면 밖이면 카메라를 옮긴다).
  (4) **오브젝트는 `InstanceId` 또는 `Selection` 으로 가리킨다.** `InstanceId` 는 저장본에서 그대로 되살아나고(`Canvas::CreateObject(name, preferredId)`),
  에이전트가 "무엇을 말씀하신 건가요?" 에 사용자가 고른 오브젝트에서 읽을 수 있다. 단계에 들어설 때 캔버스에서 찾아 `SafePtr` 로 들고, 지워지면 비는 것으로
  "지웠다" 를 안다.
  (5) **저절로 넘어가는 판정은 행동이 든다.** C++ 조건 함수는 글자로 적을 수 없으므로 행동마다 판정을 두고, 들어설 때와 견주는 규칙(D-251 (12))을 따른다.
  `End`·`Keyboard`·`Skip`·`Back`·`Next`·`RetreatTo` 로 단계마다 바꿀 수 있다.
  (6) **글자는 `Key` · `String` · `Loc` 셋을 함께 든다.** 보일 글자는 `Loc::TextFor`: 현재 로케일의 표 → 원문이 현재 로케일이면 원문 → 폴백 표 → 원문.
  **로컬라이징 규칙(§11.2)은 코드 안의 글자라는 것을 `ProjectRule.md` 에 적었다** - 데이터로 오는 화면 글자에 대한 말이 없었다.
  (7) **모르는 것은 거절한다**: 모르는 키·행동·길, 받지 않는 인자, 앞에 없는 `RetreatTo`, 셋 중 하나가 빠진 글자는 줄 번호와 까닭을 돌려준다.
  (8) **건네는 길은 같은 프로세스 안의 호출이다**: `EditorApplication::StartGuideFromText`. 읽지 못하면 돌던 가이드를 건드리지 않는다.
  에이전트가 읽을 행동 목록은 `EditorGuides::WriteCatalog` 가 같은 YAML 로 쓴다. 에이전트 자체는 아직 없다.
  (9) **내장 가이드 둘도 같은 형식으로 옮겼다** - 길이 둘이면 한쪽만 고쳐진다. 앞 단계의 가이드 시험이 그대로 지난다.
  (10) **해낸 일이 대상을 없애면 끊긴 것이 아니다.** 확인을 기다리는 동안 경로 끝이 그려지지 않으면 경로의 첫 칸으로 물러난다 - 실제 에디터 캡처에서
  지운 `삭제` 항목 자리에 빈 테두리와 "path is broken" 경고가 남는 것을 보고 고쳤다.
  (11) 검증: 가이드 시험 여덟을 더했고(세 길 모두 숨긴 창의 실제 에디터에서 우클릭 → 삭제까지, 검색에 가린 길에서 다음 길로, 뷰 밖의 오브젝트로 카메라 옮기기,
  읽기의 거절 아홉 가지), 변이 27 개 중 25 개가 잡혔다. 살아남은 둘(원문이 폴백 표보다 먼저 나오는 분기, 말풍선이 `TextFor` 를 거치는지)과 행동 모델로 아직
  안내할 수 없는 반례 아홉(단축키·끌어 놓기·가이드 중에 생긴 오브젝트 …, 사용자 지시 "일단 냅둬")은 계획 §4 에 적었다. `JBroEditorHost.exe` 에서 계층·캔버스 뷰
  길과 내장 가이드를 끝까지 따라갔다(글자로 받은 가이드는 커밋하지 않은 임시 훅으로 켰다).
- **D-266. 게임 스크립트는 에셋 브라우저의 스크립트 자리에서 만들고, 스크립트 프로젝트는 한 번만 쓰며 엔진 위치는 에디터가 열 때마다 맞춘다.** (2026-09-29, 사용자 지시: "에디터 에셋 브라우저에서 우클릭을 통해 생성할 수 있고 ... 필드는 고급옵션 토글로 빼도 될듯", 제안 1~4 번 "ㅇㅇ"·훅은 "기존엔진", 엔진 위치는 레지스트리를 견준 뒤 "그방식으로 진행해")
  Updates: D-263, D-265, cpp-script-plan §2.2·§3.3.
  (1) **만드는 곳.** 에셋 브라우저에 `스크립트` 뿌리(`<프로젝트>/<ScriptSourceDirectory>/Scripts`)가 `에셋` 옆에 선다. 스크립트는 에셋이 아니라 레지스트리에 없으므로
  디스크를 읽는다. 우클릭 `새 스크립트` 가 창(`NewScriptPopup`, 기존 팝업 관리자 `EditorPopup` 위)을 띄운다 - 이름을 받고, 필드(이름·타입)는 접힌 `고급 옵션` 안이다.
  (2) **이름이 겹치면 막는다.** 기존 엔진은 `Name2` 로 조용히 번호를 붙였다. 이 이름이 캔버스 파일의 타입 이름이라(D-265) 막는다. C++ 식별자·예약어·기반 타입의 이름·
  빌트인과 로드된 스크립트의 이름·그 폴더의 파일을 본다. 필드 타입은 리플렉션 설명자가 있는 것만이다(`bool`·`int`·`float`·`String`·`Vector2`·`Vector3`·`Color`·
  `GameObjectHandle`·`AssetHandle`). 배열·표·컴포넌트 참조(`Ref<T>`, 설명자가 없다)는 뒤로 미뤘다. 훅은 기존 엔진처럼 다섯이다(`OnCreate`~`OnDestroy`).
  (3) **프로젝트 파일은 한 번만 쓴다**(기존 엔진의 C2). 처음 스크립트를 만들 때 `GameScript.sln`·`GameScript.vcxproj`·`Scripts/ScriptModule.cpp`·`.gitignore` 를
  없는 것만 만든다. vcxproj 는 `Scripts\**\*.cpp` 와일드카드로 소스를 잡고, 빌드 설정은 엔진의 `JBro.GameScript.props`·`.targets` 에서 가져온다 -
  엔진 모듈이 늘어도 사용자 파일을 고치지 않는다.
  (4) **엔진 위치는 `JBroEngine.props` 이고 에디터가 프로젝트를 열 때마다 맞춘다**(같으면 쓰지 않는다). 이 PC 의 경로라 `.gitignore` 에 든다.
  환경 변수 `JBRO_ENGINE_ROOT` 가 먼저다(빌드 서버). 둘 다 없으면 빌드가 "에디터로 한 번 여세요" 로 멈춘다. 레지스트리(`HKCU`)도 견줬다 - 파일도 열 때 갱신하면
  이점이 "다른 프로젝트로 켜도 고쳐진다" 하나뿐이고, 버전 키를 맞춰야 하며 사용자 레지스트리에 값이 남아 파일을 골랐다.
  (5) **엔진 폴더는 에디터 실행 파일에서 위로 찾는다**(`JBro.GameScript.props` 가 있는 곳). 지금은 엔진 소스 폴더다 - 엔진 설치본에는 헤더와 `.lib` 가 없어
  (launcher-plan Q2) 설치본의 SDK 모양이 열려 있다. 못 찾으면 스크립트를 만들지 않는다.
  (6) 실측: 에디터가 만든 프로젝트를 MSBuild 로 빌드하면 한글 경로에서도 `<프로젝트>/x64/Debug/GameScript.dll`(`.jproject` 기본값)이 나온다. 필드 타입 아홉이 모두
  컴파일된다 - `Vector3` 는 2D 프렐류드에 설명자가 없어 그 필드가 있을 때만 `Math3DReflection.h` 를 더 들인다. 그 DLL 을 에디터로 열면 실리고, `Player` 가 붙일 수 있는 목록에 들어오며 필드 표(`Speed`)가 서고 오브젝트에 붙는다 - 3.3 의 완료 조건이다(커밋하지 않은 임시 확인 코드로 쟀다).

- **D-265. C++ 게임 스크립트는 `JBRO_FIELD` 매크로로 필드를 적고, 진입점과 등록은 매크로 한 줄씩이다.** (2026-09-29, 사용자 지시: "가로 가자. 나머지도 권한 대로 진행해")
  Updates: D-56(`JBRO_FIELD` 는 "당분간 C++ 스크립트" 가 아니라 C++ 스크립트의 문법이다 - `jbroc` 이 멈췄다, D-263), D-44, D-264.
  (1) **필드는 매크로다.** 기존 엔진처럼 헤더를 읽어 소스를 생성하지 않는다. 그 정규식 생성기는 중첩 템플릿·`const`·포인터 필드를 경고만 남기고 빠뜨렸고,
  주석 처리한 필드를 등록해 생성 파일에서 컴파일 에러를 냈으며, 필드의 진실이 에디터를 돌려야 갱신되는 생성 파일에 있었다(jbroscript-plan §2, 실측).
  libclang 으로 제대로 읽어 빌드 단계에서 생성하는 길도 두고 견줬으나 의존·생성 파일·빌드 시간을 들여 선언 모양만 얻는다고 보고 매크로를 골랐다.
  (2) **스크립트 본문은 `JBRO_SCRIPT_BODY(Type)`** 한 줄이다 - 타입 이름(클래스 이름 그대로)·`GetTypeId`·리플렉션 기준점. 이름을 바꾸면 저장된 캔버스는 그 스크립트를 모르는 컴포넌트로 든다(D-264).
  (3) **등록은 스크립트의 `.cpp` 에 `JBRO_REGISTER_SCRIPT_2D(Type)`**(3D 는 `_3D`) 한 줄이다. 목록 파일이 없다. 정적 객체가 모듈의 목록에 제 주소만 걸고,
  실제 등록은 `Load` 가 호스트 표를 모두 묶은 **뒤에** 한다 - 정적 초기화 때 하면 이름이 DLL 사본의 이름표에 들어간다(D-44). 스크립트 `.cpp` 를 정적 라이브러리에 넣으면
  링커가 그 오브젝트 파일을 버려 등록이 사라지므로 DLL 프로젝트에 직접 넣는다.
  (4) **진입점은 `JBRO_SCRIPT_MODULE_2D()`**(3D 는 `_3D`)를 프로젝트의 `.cpp` 하나에 쓴다. 매크로는 `JBroScriptModule_GetApi` 만 내고, 컨텍스트 검증·바인딩·해제·등록은
  `JBroFramework2D`/`3D` 의 `Scripting/ScriptModule.cpp` 에 있다 - 새 모듈이 없다(두 프레임워크가 이미 서비스 모듈을 모두 참조하고 스크립트 DLL 이 이미 링크한다).
  차원과 무관한 서비스의 바인딩 줄은 두 파일에 같게 있다. 서비스를 더하면 두 곳을 함께 고친다.
  (5) **왜 지금.** 손으로 쓴 진입점은 시험 DLL 조차 호스트가 넘기는 오디오·네트워크를 묶지 않았다(`Probe.cpp`, `EngineInstance.cpp` 가 두 블록을 넘긴다).
  (6) 2D 스크립트 프로젝트는 3D 진입점 헤더를 include 하면 C1083 으로 실패한다(`/p:JBroTierProbe=OtherDimension`, 실측).

- **D-264. 스크립트 DLL 이 프로퍼티 표를 호스트에 등록하고, 캔버스 파일은 모르는 컴포넌트를 읽은 그대로 들고 있다가 되쓴다.** (2026-09-29, 사용자 지시: "그럼 작업 진행해" - cpp-script-plan §3.1 을, 그 안에서 권한 대로 캔버스 쪽이 원문을 보관하는 모양으로 진행)
  Updates: D-44(로드 컨텍스트가 호스트 표를 하나 더 넘긴다), D-98(DLL 을 못 실어도 프로젝트를 연다 - 이제 스크립트가 든 캔버스도 연다), D-163(게임으로 묶는 쓰기가 모르는 컴포넌트를 거절한다), D-263.
  (1) **프로퍼티 표.** 로드 컨텍스트(ABI 6, 80 바이트)가 호스트의 스크립트 프로퍼티 표(`Properties`)를 들고, DLL 은 `BindScriptModuleContexts` 에서 그것에 묶는다.
  `RegisterScriptType<T>`(2D 는 `RegisterScriptType2D`)가 스크립트 타입 표와 프로퍼티 표에 **함께** 넣고, 두 표가 받아 줄지 먼저 본다 - 표에서 하나만 빼는 길이 없다.
  로더는 내릴 때와 **로드가 실패했을 때** 두 표를 비운다. 그전에는 `Load` 가 타입을 등록한 뒤 실패하면 그 항목이 사라진 코드를 가리킨 채 남았다(코드로 읽었고, 지금은 시험이 잡는다).
  (2) **이름으로 붙이는 길은 `ComponentRegistry::FindAttachable` 하나다.** 빌트인 먼저, 그다음 `ScriptRegistry`. 스크립트 항목은 표에 넣지 않고 물을 때마다 만든다 -
  넣어 두면 DLL 이 내려간 뒤에도 없는 타입을 붙일 수 있다고 말한다. 만든 항목의 함수는 호스트 코드라 DLL 을 가리키지 않는다. `ComponentTypeInfo::Attach` 는 이름을 받는다.
  캔버스 파일 읽기·컴포넌트 추가/제거 커맨드·나무 스냅숏·추가 목록이 이 길을 쓴다. 추가 목록에서 스크립트는 빌트인 뒤의 `Script` 갈래(`스크립트`)다.
  (3) **모르는 컴포넌트.** 캔버스 파일은 둘 다 모르는 이름을 만나면 멈추지도 버리지도 않는다. 그 맵을 YAML 조각으로 `Canvas` 의 오브젝트 옆(`UnresolvedComponent`)에 두고,
  저장할 때 읽을 때 앞에 있던 컴포넌트 개수 자리에 되쓴다(`WriteYamlNode`). 새 컴포넌트 종류로 만들지 않았다 - 실행도 값 편집도 풀도 필요 없는 자료라, 컴포넌트로 두면
  스크립트 목록·물리·입력 체인이 모두 그것을 걸러야 한다. 게임으로 묶는 쓰기(`Package`)는 그런 컴포넌트를 만나면 실패한다. 나무 스냅숏이 함께 떠서 지우기 되돌리기·복사에서 남고,
  오브젝트를 지우면 함께 지워진다. 인스펙터는 타입 이름의 섹션과 안내 한 줄(`inspector.unresolved_component`)을 보이고, 에디터와 게임 호스트는
  캔버스를 열 때 그 개수를 경고로 남긴다 - 게임 빌드는 캔버스 파일을 에셋으로 그대로 싣기 때문에(`GameBuild.cpp` 가 `Package` 쓰기를 거치지 않는다, 코드로 읽었다) 게임에서는 이 경고가 유일한 표시다.
  (4) **바꾼 계약.** "이 엔진에 없는 컴포넌트는 읽기를 멈춘다"(`CanvasFile.h`, 시험 `TestReadingRefusesRatherThanGuessing`)를 위와 같이 바꿨다. "파일에 있는데 코드에 없는 **필드**는 실패" 는 그대로다.
  (5) **남은 것.** DLL 을 새로 실은 뒤 이미 열린 캔버스의 보관 컴포넌트를 스크립트로 되살리기(3.5 핫 리로드와 함께), 스크립트가 붙은 캔버스의 재생 시작·멈춤을 실제 에디터로
  재 보기(재생이 쓰는 `WriteCanvasText` 가 스크립트를 적는 것은 시험으로 봤다), 스크립트 필드 편집을 인스펙터에서 눌러 보기. 계획의 진행은 cpp-script-plan §3.1 에 있다.

- **D-263. `jbroc` 은 렉서·파서에서 멈추고, C++ 게임 스크립트 지원을 먼저 한다.** (2026-09-29, 사용자 지시: "스크립트 컴파일러는 여기까지 만들고, 우선 c/c++ 스크립트를 우선적 지원하게 만들자")
  Updates: D-56(JBroScript 는 추가 프론트엔드라는 자리는 그대로이고 순서만 뒤로 간다), ide-plan §8.4(권하는 순서).
  (1) **멈춘 자리.** 렉서·파서·명령줄 `JBroc`(jbroc-rules §11)까지다. 타입체커·이미터·`--lsp` 는 시작하지 않는다. 파서는 옛 문법을 읽는 채로 두고,
  D-262 의 새 문법을 읽게 하는 일은 jbroc-rules §11.4 에 적어 두었다. 문법 문서 §13(옛 예시)은 파서 시험이 읽으므로 그대로 두고 새 예시는 §14 다.
  (2) **왜.** 사용자가 게임 스크립트를 쓰는 길은 지금 C++ 하나뿐인데, 그 길이 시험용 DLL 밖에서 서 있지 않다 - 진입점 보일러플레이트를 손으로 쓰고,
  프로젝트를 만드는 곳·에디터 빌드·핫 리로드를 거는 곳·스크립트가 오브젝트를 만드는 길이 없다(cpp-script-plan §2, 코드로 확인). JBroScript 도 결국 C++ 로 내려
  이 길을 탄다(D-56). 계획과 단계는 [cpp-script-plan.md](./cpp-script-plan.md) 에 있다.
  (4) **소스 자리는 기존 엔진과 같다**(사용자 지시: "C++소스 위치는 기존엔진과 동일하게"): `<프로젝트>/Contents/` 에 `GameScript.sln`·`vcxproj`,
  스크립트는 `Contents/Scripts/`. **기존 엔진의 라이브 컴파일은 참고만 하고 모방하지 않는다**(사용자 지시: "좀만 다른게 개발되어도 컴파일이 안되는 버그가
  있었기 때문") - 사용자 코드의 모양을 읽는 생성기를 빌드 경로에 두지 않는다(cpp-script-plan §1 의 C3).
  (3) **거둔 제안.** 같은 날 분석에서 `Ref<T>::operator bool` 을 `GameObjectHandle` 처럼 해석하게 하자고 했으나, ProjectRule §6 의 `Ref<T>` 접근자 절이
  "설정됨만 본다"·"확인 안 하고 쓰면 무효에서 멈춘다" 를 계약으로 적고 있어 거뒀다(cpp-script-plan §2).

- **D-262. JBroScript 의 참조와 null 을 다시 정한다 - `ref` 는 빌림, null 은 `?` 타입, 자동 null 검사는 없앤다.** (2026-09-29, 사용자 지시: "문법체계를 갈아엎어도 좋으니 지적해봐", 이어서 "그럼 그렇게 해줘")
  Updates: jbroscript-syntax §8·§9·§10.4·§12·§14, jbroc-rules §4·§5.4·§10. Obsoletes: 옛 syntax §9.2 의 `autochecknullable`, 옛 §8.2 의 대상별 표, syntax §12 의 1번·4번.
  (1) **왜.** 옛 `ref` 하나가 ① 엔진 객체를 오래 가리키기(대상이 사라지면 스스로 무효) ② 값을 빌려 고치기(댕글링) ③ 출력 인자를 모두 맡았다. 엔진은 이미
  ①을 `Ref<T>`·`GameObjectHandle` 로, ②를 C++ 참조로 나눠 다룬다. 둘을 문법에서 섞은 탓에 "스스로 null 이 되지 않는 대상을 멤버로 드는 경우" 가 열려 있었다.
  또 자동 null 검사는 문장을 조용히 건너뛰어 상태를 틀리게 남긴다 - `Float hp = enemy.GetHp()` 가 걸러지면 `hp` 가 0 이 되어 다음 줄의 `if (hp <= 0) { Die() }` 가
  대상이 없다는 이유로 죽인다. 이것은 ProjectRule §6.1 의 "대상이 없을 때 기본값을 조용히 돌려주면 찾기 어려운 논리 버그가 된다" 와 부딪힌다.
  (2) **정한 것.** 엔진 객체(script·컴포넌트·게임 오브젝트)는 값으로 담지 못하고 언제나 핸들이며 핸들 타입에는 `?` 를 붙인다. `ref` 는 매개변수와 `for` 변수의
  빌림만 뜻한다. `class` 는 값으로만 소유한다. 출력 인자는 없고 `RaycastHit2D?` 같은 반환으로 투영한다. `?` 에 검사 없이 닿으면 컴파일 에러이고,
  `is null` 뒤로 흐름을 좁히며, `?.`·`??` 로 건너뛴 값을 쓰는 사람이 정한다. `x!` 단언이 틀리면 로그를 남기고 그 콜백만 멈춘다. 서비스는 C++ 게터 대신
  `Physics`·`Time` 같은 이름으로 쓴다.
  (3) **열린 것**(syntax §12 의 6~9번): 값 `?` 를 내릴 JBroCore 타입(새 공개 타입이라 확인이 필요하다), 멤버를 좁힌 상태가 풀리는 때, `!` 가 콜백을 멈추는 구현,
  서비스 이름표. 모두 D-263 으로 `jbroc` 이 멈춘 동안은 문서로만 남는다.

- **D-261. 스크립트 편집기 리포를 엔진 리포의 `source/JBroScriptEditor` 로 합친다. upstream 체크아웃과 도구는 엔진 리포 밖에 둔다.** (2026-09-29, 사용자 지시: "같은 리포선상에 두는건 별로?", 이어서 "ide브랜치 퍼블릭으로 만들어서 합쳐줘") **D-87 의 "편집기 리포는 엔진과 분리한다" 를 대체한다.**
  Updates: D-87(리포 분리만 대체한다. `.jscript` 전용·내장 확장·마켓 없음·`jbroc --lsp` 는 그대로다), D-102(패치 목록은 그대로이고 적용 스크립트의 위치만 바뀐다).
  (1) **왜 합치나.** 분리의 이유는 D-87 에도 ide-plan 에도 적혀 있지 않았다. 편집기 리포가 실제로 추적하는 것은 파일 29 개(패치 셋·빌드 스크립트·문법 확장)뿐이고, 무거운 upstream 과 `node_modules` 는 처음부터 ignore 였다. 반면 떨어져 있어서 생기는 비용은 있었다 - `jbroc` 문법이 바뀌면 다른 리포의 TextMate 문법을 따로 맞춰야 했고, 두 리포의 짝을 기록하는 장치가 없었으며, 편집기 리포는 원격이 없어 F: 에만 있었다. 런처가 같은 까닭("엔진 에디터와 항상 같이 배포한다")으로 이미 같은 리포에 있다(D-100, launcher-plan §0).
  (2) **히스토리는 `git subtree add` 로 가져왔다.** 편집기 리포의 커밋 8 개가 부모로 남는다(`607dc3c` 까지). 옛 리포 `F:\Project\JBroScriptEditor` 의 `.git`·추적 파일·`node_modules`·`.omc` 는 2026-09-29 에 휴지통으로 보냈다(사용자 지시: "기존꺼는 삭제점"). 지우기 전에 브랜치가 `main` 하나이고 stash 가 없으며 `607dc3c` 가 `ide` 의 조상인 것을 확인했다. 그 폴더에는 이미 빌드해 둔 upstream 체크아웃과 `.toolchain` 만 남아 작업 폴더로 쓴다(다시 받고 빌드하는 데 스파이크 기준 9.0 GB·컴파일 421 초).
  (3) **upstream 과 `.toolchain` 은 환경 변수 `JBRO_EDITOR_WORK` 가 가리키는 엔진 리포 밖 폴더에 둔다.** 빌드는 C: 에 쓰지 않는다는 ide-plan §4.2 를 그대로 따른다. 변수가 없으면 스크립트가 멈춘다 - 스크립트 옆으로 되돌아가면 조용히 C: 에 수 GB 를 쓰기 때문이다. 이 기계에서는 옛 리포 자리(`F:\Project\JBroScriptEditor`)를 준다.
  (4) **실측(2026-09-29)**: 옮긴 자리에서 `npm test`(번역 키·문법 단언 157 개·스냅숏)가 통과한다. `upstream-env.cmd` 는 변수가 없을 때와 체크아웃이 없는 폴더를 줄 때 1 로 끝나고, F: 를 주면 `.toolchain` 의 Node 를 PATH 앞에 둔다. `apply-patches.mjs --check` 는 변수가 없으면 멈추고, F: 를 주면 그쪽 upstream 을 찾는다(이미 패치가 걸려 있어 "local changes" 로 멈춘다 - 걸려 있는 수정은 세 패치 모두 `git apply --reverse --check` 를 통과했다). 옛 리포를 지운 뒤에도 `upstream-env.cmd` 가 F: 의 upstream 과 `.toolchain\node\node.exe` 를 찾는다. 포크 빌드와 창 띄우기는 이번에 다시 돌리지 않았다.

- **D-260. 고정 버퍼 문자열은 `JBro::Fixed::String<N>` 이다 - 힙 문자열과 이름은 같고 자리가 다르다.** (2026-09-29, 사용자 지시: "고정 버퍼 문자열도 따로 타입 만들지 말고 String<N> 만들어서", 이어서 "String이랑 String<N>은 이름만 같이 완전 다른 애야. 아예 다른 곳에 있다고") **번호를 D-257 에서 D-260 으로 옮겼다** - 합칠 때마다 main 이 먼저 D-257·D-259 를 썼다(두 번)(커밋 메시지에는 옛 번호가 남아 있다).
  (1) **왜 필요한가.** `char buf[N]` 과 `snprintf` 로 같은 일을 하는 자리가 54 곳이고(`EditorApplication.cpp` 11, `ProjectFile.cpp` 9, `ProjectSettingsPanel.cpp` 8, `CanvasViewPanel.cpp` 8 …), 그 가운데 **49 곳이 반환값을 버린다.** 잘림을 판정하는 곳은 저장소에 하나도 없다 - `Log.cpp` 만 반환값을 보는데 그것도 음수(인코딩 오류)만 본다. 버퍼가 작으면 글자가 조용히 잘리고 아무도 모른다.
  (2) **잘림은 칸에 적어 두고 한 번만 묻는다.** `Append` 마다 확인하게 하면 지금처럼 아무도 확인하지 않는다 - 매번 물어야 하는 것이 반환값을 버리게 된 까닭이므로, 묻는 횟수를 줄이는 것이 설계의 핵심이다. 한 번 참이 되면 `Clear`·`Assign` 전까지 참으로 남는다(뒤의 성공이 앞의 손실을 덮지 않는다).
  (3) **표면은 잇기다.** 실제 서식 문자열을 세어 보니 `%s` 37, `%u` 6, `%llu` 3 으로 대부분이 글자 잇기와 숫자 변환이었다(`"%s - %s"`, `"Layer %d"`, `"%s###action"`). 그래서 `Append` 를 타입마다 얹고 자기를 돌려주어 이어 쓰게 했다. 복잡한 서식(`%05.2f`)은 드물어 `float` 의 소수 자리 수만 받는다.
  (4) **이름을 `JBro::String` 과 같게 두고 `JBro::Fixed` 아래에 둔다.** 기존 `String` 을 템플릿으로 바꾸는 것이 아니라 **별개의 타입에 같은 이름을 쓰는 것**이다. 실측: 정규화해서 부르면(`JBro::String`, `JBro::Fixed::String<32>`) 문제없이 컴파일되고, `using namespace` 로 **둘을 함께 열 때만** `C2872: 모호한 기호` 가 난다. 게임 스크립트 프렐류드(`ScriptAPI.h`)는 `JBro` 만 열므로 스크립트의 `String` 은 그대로 힙 판이다. 흔한 이름을 하위 네임스페이스로 피하는 것은 이 저장소가 이미 쓰는 방식이다(`JBro::Attribute`, `Field.h` 의 같은 까닭).
  (5) **음성 시험**을 `ScriptApiPreludeTests.cpp` 에 두었다. 평상시에는 수식 없는 `String` 이 `JBro::String` 으로 풀리는지 단언하고, `JBRO_TEST_FIXED_STRING_IN_PRELUDE` 를 켜면 두 이름이 한자리에 놓여 컴파일이 실패한다.
  (6) 실측: `Fixed::String<32>` 는 **40 바이트**, `<256>` 은 264 바이트다 - 부가 정보가 8 바이트로 고정이다. 길이를 `std::size_t` 로 두고 글자 배열을 앞에 두었을 때는 44 바이트였다. **셈하는 칸을 앞으로 옮기고 길이를 32 비트로 줄여** 넷을 덜었다 - 글자 배열이 뒤에 오면 1 바이트 정렬이라 빈틈이 생기지 않는다.
  (7) **뮤테이션 열둘이 모두 시험에 잡혔다**(살아남음 0). 그 과정에서 **실제 결함 하나**를 찾았다: 종단 문자를 제자리에 쓰지 않아도 시험이 통과했는데, `Clear` 뒤에 짧게 다시 담으면 `CStr()` 이 **지난번의 긴 글자를 마저 읽는다**. 길이와 `View()` 만 보는 시험은 이것을 놓친다 - `CStr()`·`strlen` 으로 확인해야 한다. 견주기가 첫 바이트만 봐도 통과하던 구멍도 함께 메웠다.
  (8) **잡을 수 없는 것 하나를 남겼다.** 가장 작은 정수를 `-value` 로 뒤집는 변이는 살아남는다 - 부호 있는 정수의 넘침이라 정의되지 않은 동작인데 이 컴파일러에서는 우연히 같은 비트가 나온다. 구현이 `-(value + 1) + 1` 을 쓰는 까닭을 주석에 적어 두었다.
  (9) **기존 54 곳은 이번에 옮기지 않았다.** 타입과 시험만 세우고 새로 쓰는 자리부터 적용한다.
- **D-259. 값을 옮기는 두 가지를 값 타입으로 둔다 - 길이 정해진 `EaseKind` 와 목표를 쫓는 `SpringDamper`.** (2026-09-29, 사용자 지시: "SpringDamper·Easing 좋은데? 언젠간 쓸 타입임") **번호를 D-256 에서 D-259 로 옮겼다** - 합칠 때마다 main 이 먼저 D-256·D-258 을 썼다(두 번)(커밋 메시지에는 옛 번호가 남아 있다).
  (1) 둘은 쓰는 자리가 다르다. **이징은 시작과 끝이 정해진 길을 진행도로 걷고**, 도중에 목표가 바뀌면 길을 새로 잡아야 해서 속도가 튄다. **감쇠기는 길이 없고 속도를 들고 있어** 목표가 언제 바뀌어도 이어서 따라간다. 패널이 미끄러져 들어오는 것은 앞쪽, 카메라가 인물을 쫓는 것은 뒤쪽이다.
  (2) `EaseKind` 는 22 가지(Linear + Sine·Quad·Cubic·Expo·Back·Elastic·Bounce 의 In/Out/InOut)를 **열거형 한 칸**에 담는다. 곡선을 자리마다 손으로 적으면 모양이 제각각이 되고 무엇보다 **에디터에서 고르게 할 수 없다** - 열거형이면 직렬화와 드롭다운이 따라온다. 진행도는 0..1 로 자르지만 **결과는 자르지 않는다** - `Back` 과 `Elastic` 은 벗어나는 것이 그 모양의 전부다. 모르는 값은 `Linear` 로 본다(파일에서 읽은 열거형이 범위를 벗어날 수 있고, 그때 화면이 굳는 것보다 곧게 가는 편이 낫다).
  (3) `SpringDamper` 는 임계 감쇠라 지나치지 않고, 상태는 속도 하나(4 바이트)이며 POD 다. `SpringDamper2D`·`SpringDamper3D` 는 성분마다 하나씩 든다. `smoothTime` 이 0 이하면 곧바로 두고, `maxSpeed` 는 **0 이하가 "제한 없음"** 이다 - 구조체 칸에 두었을 때의 기본값 0 이 그대로 뜻이 되게 했다.
  (4) **실측으로 죽은 코드 하나를 지웠다.** 널리 쓰이는 판에는 목표를 넘었을 때 목표에 세우는 분기가 붙어 있는데, 이 근사식에서는 발동하지 않는다 - 매끄러움 0.05~1 초, 델타 1/240~2 초, 속도 제한 없음~50 의 **140 가지를 걸어 보았고 한 번도 넘지 않았다**. 목표가 도중에 뒤집혀도 마찬가지였다. 잡지 못하는 분기를 두면 시험이 닿지 않는 코드가 남으므로 지웠다.
  (5) **뮤테이션 열여섯이 모두 시험에 잡혔다**(살아남음 0, 컴파일 오류나 크래시로 죽은 것 없음). 거기까지 가는 동안 시험 구멍 넷을 찾았다: (ㄱ) `Bounce` 를 단조 곡선 목록에 넣은 것이 **시험 쪽 잘못**이었다 - 튀는 것이 그 곡선의 전부라 값이 한 번 내려간다. 목록에서 빼고 **튄다는 사실을 따로 확인하는 시험**을 더했다. (ㄴ) 3D `Reset` 이 축 하나를 빠뜨려도 통과했다 - 수렴한 뒤에 지워서 속도가 이미 0 이었다. **아직 달리는 중에** 지우게 고쳤다. (ㄷ) 델타 0 방어를 빼도 통과했다 - 매끄러움도 0 인 조합을 안 봤다. (ㄹ) **`smoothTime` 이 실제로 얼마나 걸리는지를 재는 시험이 하나도 없어**, 따라가는 세기를 반으로 줄여도 전부 통과했다.
  (5-1) **쓸 자리가 이미 셋 있다**(이번에는 고치지 않았다 - 다른 작업이 손대는 중인 파일이다). `CanvasViewPanel.cpp` 의 편집 카메라는 `1 - exp(-속도 * 델타)` 로 따라간다(D-252) - 프레임률에는 매이지 않으나 **속도를 들고 있지 않아** 목표가 바뀌는 순간 이어지지 않는다. `ProfilerPanel.cpp` 의 표는 `값 + (새값 - 값) * 0.1` 인데 **델타를 아예 쓰지 않아** 144 프레임에서 60 프레임보다 두 배 넘게 빨리 수렴한다 - 같은 화면이 기계마다 다르게 보인다. `EditorNotifications.h` 의 쌓인 알림도 같은 부류다.
  (6) 자리는 `JBroCore` 의 `JBro/Types/Easing.h`·`SpringDamper.h` 다. 컴포넌트도 서비스도 만들지 않았다 - 값 타입만 세우고, 쓰는 쪽(카메라 추적·UI 전환)은 필요할 때 각자 든다.
- **D-258. 마우스 엄지 버튼 둘을 에디터 단축키로 걸 수 있다. 다른 마우스 버튼과 게임패드는 여전히 받지 않는다.** (2026-09-29, 사용자 지시:
  "에디터 단축키매니저에 마우스 엄지버튼 바인딩 가능한지 봐바." 이어서 "계약 수정도 해. 엄지버튼만 제외라고". Updates: D-228.)
  번호: 커밋 `b6562fba` 은 D-257 로 적었다. 곧이어 다른 세션의 D-257 이 main 에 먼저 들어와 D-258 로 옮겼다.
  **전에는 안 됐다.** 입력은 끝까지 와 있었다 - 플랫폼이 `WM_XBUTTON*` 을 `MouseButton::Extra1/2` 로 받고, `EditorUI` 가 ImGui 버튼 3·4 로 넘겨
  `ImGuiKey_MouseX1/X2` 의 눌림이 생기며, 바인딩의 `ImGuiKey` 도 그 값을 담을 수 있었다. 막은 것은 관리자의 `IsKeyboardKey` 하나였다
  (`< ImGuiKey_GamepadStart`, 주석 "마우스 단추와 게임패드는 이 범위 밖이다"). 그래서 설정 화면의 잡기 칸이 엄지 버튼을 잡지 못했고,
  설정 파일의 `MouseX1` 은 모르는 키로 버려졌다. 누름 판정(`IsKeyPressed`)은 처음부터 마우스 키도 보았다.
  1. `IsBindableKey` 가 키보드 키에 더해 `MouseX1`·`MouseX2` 를 받는다. `CaptureBinding` 은 `ImGuiKey_NamedKey_END` 까지 훑고 `Parse` 와 같은 판정을 쓴다.
  2. **보이는 이름은 ImGui 의 것(`MouseX1`)이다.** 한국어 이름(`마우스 뒤로`)을 붙이자고 했다가 두었다 - 조합 글자는 어디서나 번역하지 않은
     ImGui 키 이름(`Ctrl`·`Space`·`Delete`)이고 설정 파일의 저장 글자와 같다. 엄지 버튼만 표를 따로 두면 저장 글자와 보이는 글자가 갈린다.
  3. 기본으로 엄지 버튼에 건 단축키는 없다. 사용자가 `설정` → `에디터 설정` 에서 건다.
  `[열림]` 엄지 버튼은 누른 창에 포커스를 옮기지 않는다(ImGui 는 왼쪽 누름으로만 창 포커스를 옮긴다, `UpdateMouseMovingWindowEndFrame`). 패널 범위 단축키는 포커스를 가진 패널에서 돌므로,
  마우스만 올린 패널에서 엄지 버튼을 눌러도 그 패널의 것은 돌지 않는다. 필요해지면 그때 정한다.
  시험: `TestAThumbButtonIsCapturedAndRunsAShortcut`(왼쪽·가운데는 잡지 않고, 엄지 버튼은 `MouseX1`·`Shift+MouseX2` 로 잡히며, 건 엄지 버튼만 단축키를 부른다),
  `TestDescribeAndParseAgree` 에 엄지 버튼의 글자 왕복과 오른쪽·가운데·게임패드의 거절을 더했다. 뮤테이션 다섯(엄지 빼기·X1 만·잡기가 게임패드 앞에서 멈춤·
  마우스 전부 받기·게임패드 받기)이 모두 제 검사에서 죽었다. 실제 `JBroEditorHost.exe` 의 `설정` → `에디터 설정` 에서 `캔버스 저장` 의 둘째 칸을 누르고
  `WM_XBUTTONDOWN` 을 보내자 칸이 `MouseX1` 이 되고 환경설정 파일에 `Secondary: MouseX1` 이 적혔다(사용자 파일은 백업해 두었다가 되돌렸다).
- **D-257. 들어갈 때 적는 카메라는 나올 때 한 번 돌아갈 자리일 뿐이다. 들어가면 늘 오브젝트에 맞춘다.** (2026-09-29, 사용자 지적:
  "아니 설마 캐싱해두는거야? 나갔다 들어오니까 다시 그 줌을 기억하는데? 그게 아니라 그냥 1회용 저장이야. 다시 들어오면 원래 들어오던 줌 동작으로 해야해".
  Updates: D-254 의 3.)
  D-254 는 "층마다 마지막 카메라" 로 읽어, 나올 때 안에서 보던 자리를 적어 두고 다시 들어가면 그리로 갔다. 뜻은 그것이 아니었다.
  - `StepInto` 는 지금 층의 카메라를 **돌아올 자리**로 적고, 들어간 오브젝트에는 늘 D-252 대로 맞춘다. 새로 선 층에 남아 있던 돌아올 자리는 버린다
    (계층 창으로 건너뛰어 쓰이지 않은 채 남은 것이다).
  - `StepOut` 은 안에서 보던 자리를 적지 않는다. 돌아갈 층에 적힌 자리로 가고 **그것을 지운다**(`TakeCamera`). 적힌 것이 없으면 나온 오브젝트를 비춘다.
  - 그래서 뿌리 → A → B 로 들어갔다 나오면 B 에서 A 로는 A 안에서 B 에 들어가기 직전의 자리, A 에서 뿌리로는 A 에 들어가기 직전의 뿌리 자리다.
  시험: 포커스 시험이 몸 안에서 당겨 두고 나왔다가 뿌리에서 한 칸 물린 뒤 다시 들어가면 몸에 새로 맞추고(2.5), 다시 나오면 **물린 그 뿌리 자리**인지 본다.
- **D-256. 창을 여는 스레드의 COM 은 플랫폼 초기화가 STA 로 먼저 켠다. 파일 대화상자는 MTA 스레드에서 열지 않는다.** (2026-09-29, 사용자 지적:
  "프로젝트 열기 하니까 대화상자도 안열리고 팅긴다." Updates: D-93.)
  번호: 커밋 `c531e7ac` 은 D-255 로 적었다. main 에 합치기 직전 다른 세션의 D-254 가 먼저 들어와 D-256 으로 옮겼다.
  **원인.** 엔진은 메인 스레드에서 오디오 장치를 연다(`EngineInstance` → `CreateAudioOutput` → `ma_device_init`). miniaudio 는 장치를 여는
  스레드의 COM 을 `COINIT_MULTITHREADED` 로 켠다(`MA_COINIT_VALUE` 기본값). 그 뒤로 메인 스레드는 STA 가 될 수 없고, `ShowFileDialog` 의
  `CoInitializeEx(STA)` 는 `RPC_E_CHANGED_MODE` 를 받았다. 코드는 그 값을 "쓸 수 있음" 으로 받아 MTA 에서 `IFileDialog::Show` 를 불렀고,
  그 호출이 대화상자 창(`#32770`)을 띄우지 못한 채 멈췄다 - 에디터 창이 응답하지 않게 되어 사용자에게는 튕긴 것으로 보였다.
  오디오가 들어온 날(2026-09-25, D-197) 부터의 결함이다. 기존 주석("COM 은 부르는 자리에서 켜고 끈다, 게임은 COM 을 들지 않는다")의 근거는
  오디오가 메인 스레드에서 COM 을 켜면서 이미 깨져 있었다. 대화상자 시험은 모두 `fileDialog` 훅을 써서 진짜 대화상자를 부르지 않아 잡지 못했다.
  **실측.** 실제 `JBroEditorHost.exe` 를 PostMessage 로 몰아 "프로젝트 열기" 를 누르면 main 의 실행 파일과 고치기 전의 브랜치 모두 창이 응답을 멈추고
  (`SendMessageTimeout` 실패) 대화상자 창이 생기지 않았다. 스크래치 실험(`ma_device_init` 뒤 `CoInitializeEx(STA)`)이 `RPC_E_CHANGED_MODE` 를 돌려주는 것도 보았다.
  메인 스레드를 먼저 STA 로 켜 두자 대화상자가 뜨고, 닫은 뒤 에디터가 응답했으며, 오디오 출력도 그대로 열렸다(miniaudio 는 `RPC_E_CHANGED_MODE` 를 받아들이고
  자기가 켠 것만 끈다).
  1. `WindowsPlatform::Initialize` 가 `CoInitializeEx(STA)` 를 부르고, 켰을 때만 `Shutdown` 이 끈다. 이미 MTA 인 스레드면 경고를 남긴다.
  2. `ShowFileDialog` 의 `ComScope::Usable` 은 `SUCCEEDED` 만 받는다. MTA 스레드에서는 대화상자를 열지 않고 오류 로그를 남긴다.
  시험: `TestThePlatformThreadStaysSingleThreadedForDialogs` - 제 스레드에서 플랫폼을 켜면 STA 이고, 뒤의 MTA 요청(miniaudio 가 하는 것)이
  `RPC_E_CHANGED_MODE` 로 물러나며, 끄면 COM 이 꺼지는지. MTA 스레드에서 대화상자를 부르면 3 초 안에 거절하는지. 스피커는 열지 않는다.
  뮤테이션 셋(초기화의 STA 빼기·대화상자가 MTA 받기·끌 때 COM 남기기)이 모두 제 검사의 메시지로 죽었다.
- **D-255. 에디터의 끌어 놓기는 공용 층 `Widget/DragDrop.h` 를 거치고, 받는 자리는 외곽선을 긋지 않는다.** (2026-09-28, 사용자 지시:
  "드래그 드롭 인터페이스 만들어줘. 그리고 드래그드롭 외곽선 안나오게 해줘." Updates: D-152·D-154.)
  번호: 커밋 `d9280e95` 은 D-254 로 적었다. main 에 합치기 직전 다른 세션의 D-254(캔버스 뷰의 누르기·들어가기)가 먼저 들어와 D-255 로 옮겼다.
  그전에는 공통 인터페이스가 없었다. 계층·에셋 브라우저·목록·에셋 칸·오브젝트 칸이 저마다 `ImGui::BeginDragDropSource`·`AcceptDragDropPayload` 를
  직접 불렀고, 꾸러미 이름 문자열을 파일마다 적었다 - 인스펙터가 계층의 `"JBRO_HIERARCHY_MOVE"` 를 한 번 더 적어 두어 한쪽 이름이 바뀌면 드롭이
  조용히 끊기는 모양이었다. 기존 엔진 `EditorDragDrop` 은 이름을 한 헤더에 모았지만 받는 쪽은 여전히 ImGui 를 직접 불렀고, 꾸러미에 날 포인터
  (`CGameObject*`·`CGameLayer*`)를 실었으며, 받기 함수가 안에서 `BeginDragDropTarget` 을 열어 부르는 쪽이 또 감싸면 안 되는 함정이 있었다.
  1. **꾸러미 종류는 `DragKind` 표 하나다**(`Asset`·`HierarchyObject`·`HierarchyLayer`·`ListReorder`). 이름 문자열은 `DragDrop.cpp` 한 곳에만 있다.
     끌기는 `BeginDragSource`/`SetDragValue`/`EndDragSource`, 받기는 `BeginDropTarget`/`AcceptDrop`/`EndDropTarget` 이고 여는 것과 받는 것은 나눠 둔다
     (기존의 감싸기 함정을 만들지 않는다). 값은 복사 가능한 것만 싣는다(`static_assert`), 읽을 때는 크기가 정확히 맞아야 읽는다(`ReadDropValue`).
     `AcceptDrop` 은 놓기 전에도 꾸러미를 돌려주고(`delivered` 가 거짓) 놓는 프레임에만 `delivered` 가 참이다 - 끼울 선은 위에 있을 때, 옮기기는 놓였을 때다.
     `PeekDrag` 는 받는 자리 밖에서 지금 끄는 꾸러미를 본다. `AssetDrag.h` 는 그 위의 에셋 전용 머리·경로 묶음으로 남는다.
  2. **외곽선을 긋지 않는다.** ImGui 기본 표시(`RenderDragDropTargetRectEx`)는 받는 자리를 `DragDropTargetPadding` 만큼 넓혀 테두리를 둘렀고,
     계층은 자식으로 넣는 줄과 레이어 줄·빈자리에 따로 `AddRect` 를 그었다. 빽빽한 줄에서 테두리는 위아래 줄에 겹쳐 끼울 선과 헷갈렸다.
     이제 기본은 받는 자리를 넓히지 않고 `DragDropTargetBg` 로 옅게 칠하는 것(`DropFeedback::Fill`)이고, 끼울 선을 그리는 자리는 `None` 을 주고
     `DrawDropLine`·`DrawDropFill` 을 부른다. 기본 표시는 **받는 쪽과 끄는 쪽 양쪽에서** 끈다(`ImGuiDragDropFlags_AcceptNoDrawDefaultRect`) -
     ImGui 는 끄는 쪽의 깃발을 모든 받는 자리에 걸므로, 공용 층을 거치지 않은 받는 자리가 새로 생겨도 테두리가 돌아오지 않는다.
  3. **목록 행은 제 목록 안에서만 옮겨진다**(옮기다 찾은 결함). 목록 위젯은 행 번호만 실었고 꾸러미 이름은 전역이라, 인스펙터에 나란히 있는
     다른 목록(구조체 원소 안의 목록까지)의 사이 칸이 그 번호를 제 원소 번호로 받아 엉뚱한 원소를 옮겼다. 이제 `ListReorderPayload` 가 목록 몸통 창의
     Id 를 함께 싣고, 제 목록의 행을 끌 때만 사이 칸이 받는 자리가 된다 - 에셋 같은 다른 종류를 끌고 지나갈 때 사이 칸마다 선이 그어지던 것도 없어졌다.
  4. **`TestPanelsGoThroughTheWidgetLayer` 가 끌어 놓기 원시 호출 일곱 개를 막는다**(D-152 의 목록에 더함). `ObjectField` 는 꾸러미 이름 대신 `DragKind` 를 받는다.
  시험: `TestADropTargetIsFilledNotOutlinedAndTakesOnlyItsKind`(공용 받는 자리·ImGui 를 직접 부른 받는 자리·다른 종류의 받는 자리 셋 위에서 그리기 목록의
  정점 색으로 외곽선이 없고 칠하기만 있는지, 놓기 전에는 받지 않고 놓으면 한 번 받는지. 끄는 쪽도 공용 층의 것과 ImGui 를 직접 부른 것 둘이다 -
  끄는 쪽의 깃발이 받는 쪽의 것을 가리므로), `TestAListRowDroppedOnAnotherListMovesNothing`.
  뮤테이션 다섯이 모두 제 검사에서 죽었다: 끄는 쪽 깃발 빼기("a target that calls ImGui directly must not draw an outline"), 받는 쪽 깃발 빼기
  ("... even for a source that did not turn it off"), 칠하기 빼기("it is filled instead"), 놓기 전에 받기("a row dropped inside its own list still moves"),
  목록 주인 비교 빼기("a row from list A dropped on list B must not move anything in B"). 크기 검사(`ReadDropValue`)를 빼는 변이는 재지 않았다 -
  크기가 틀린 꾸러미를 실을 공용 층의 길이 없어서다.
  에디터 렌더(숨긴 창의 백 버퍼)를 끄는 도중에 찍어 보았다: 오브젝트 줄 사이에는 파란 끼울 선만, 레이어 줄 위에서는 줄이 옅게 칠해질 뿐 테두리가 없다.
- **D-254. 캔버스 뷰의 누르기도 자손까지 고르고, 계층 창에서 두 번 눌러도 들어가며, 들어가고 나올 때 층마다 마지막 카메라로 돌아간다.**
  (2026-09-29, 사용자 지시: "누르기도 맞춰야해. 그리고 하이어라키에서도 더블 클릭하면 되야하는데 안되네? 그리고 오브젝트 포커스 모드에 진입하면
  지금은 그냥 마냥 줌하는데, 각 옵젝별로 줌 콘텍스트를 보관했다가 해당 오브젝트로 나오면 그 오브젝트 줌으로 되돌아가기. 루트면 루트 마지막 줌 상태,
  AObject면 AObject 포커스 마지막 줌 상태". Updates: D-157·D-252·D-253 - D-253 의 `[열림]` 을 닫는다.)
  1. **누르기도 자손까지다**(기존 `SelectEntities(CollectSubtree(...))`). 캔버스 뷰에서 한 번 누르면 누른 층의 오브젝트가 주된 선택이고 그 자손이
     뒤에 붙는다. 들어가 있는 오브젝트 자신을 누르면 그것 하나다. Ctrl·Shift 로 붙이고 떼는 단위도 같다. 두 번 눌러 들어가면 들어간 오브젝트와 자손,
     나오면 나온 오브젝트와 자손이 골라진다(기존과 같다). 인스펙터는 주된 선택을 먼저 보이고 고른 것 전부를 여럿 편집한다.
     오른쪽 누르기는 여전히 선택을 바꾸지 않고 누른 것의 메뉴를 연다(기존은 골랐다 - 이번 지시 밖이라 두었다).
  2. **계층 창의 두 번 누르기**(기존 `LayerTool` 의 `SetFocusContext`). 줄을 두 번 누르면 그 줄 하나를 고르고 캔버스 뷰가 그 오브젝트 안으로 들어간다 -
     어느 층에 들어가 있었든 곧장 간다. 패널끼리는 `EditorApplication::StepCanvasViewInto` 로 만난다(`CanvasViewWorldToScreen` 과 같은 길).
  3. **층마다 마지막 카메라.** (→ D-257 가 고쳤다: 적은 자리는 나올 때 한 번 돌아갈 곳이고, 다시 들어가면 늘 오브젝트에 맞춘다. 아래는 처음 판이다.) `CanvasViewPanel` 이 층(들어간 오브젝트의 에디터 번호, 뿌리는 0)마다 가려는 카메라를 적어 둔다(`m_cameraMemos`).
     `StepInto` 는 지금 층의 카메라를 적고, 들어갈 층에 적힌 것이 있으면 그리로, 없으면(처음 들어간다) D-252 대로 오브젝트에 맞춘다.
     `StepOut` 은 나오는 층의 카메라를 적고, 돌아갈 층에 적힌 자리로 간다 - 뿌리로 나오면 뿌리에서 마지막으로 보던 자리, A 로 나오면 A 안에서
     마지막으로 보던 자리다. 돌아갈 층을 본 적이 없으면(계층 창에서 곧장 깊이 들어왔다) 나온 오브젝트를 비춘다. D-252 의 "나오면 나온 오브젝트를
     비춘다" 를 이것이 바꾼다. 이미 들어가 있는 오브젝트를 다시 두 번 누르면 기억한 자리가 아니라 오브젝트에 다시 맞춘다(제자리로 돌아오는 손짓이다).
     기억은 월드/UI 보기를 함께 적어, 보기가 다르면 쓰지 않는다(단위가 다르다). 세션에는 남기지 않는다.
  시험: 들어가 고르기 시험이 누르기의 자손 선택과 들어간 뒤 팔 하나만 고르는 것을, 포커스 시험이 몸 안에서 당긴 자리 → 나오면 뿌리의 (0, 0, 5) →
  다시 들어가면 당긴 그 자리를, 새 `TestDoubleClickingAHierarchyRowStepsTheCanvasViewInside` 가 계층 줄 두 번 누르기로 들어가 한 줄만 고르고
  카메라가 그리로 가며 한 번 누르기는 들어가지 않는 것을 본다.
- **D-253. 캔버스 뷰의 상자 선택은 걸린 오브젝트의 자손도 함께 고른다.** (2026-09-28, 사용자 지적: "드래그 다중선택 자식이 선택안됨." Updates: D-136·D-157.)
  기존 `CCanvasViewTool` 은 상자에 걸린 오브젝트마다 `CollectSubtree` 로 **그 오브젝트와 자손 전체**를 골랐고, 들어가 있는 오브젝트 자신이
  걸렸으면 그것 하나만 골랐다. 우리는 D-157 에서 지금 층의 오브젝트(부모)로 올리기만 하고 자손을 빠뜨려, 부모만 골라졌다.
  `CanvasViewPanel::AddTreeToSelection` 이 걸린 층의 오브젝트와 자손을 모두 더한다. 들어가 있는 오브젝트 자신은 그것 하나다.
  상자 밖에 있는 자식도 부모가 걸리면 골라진다(기존과 같다).
  **옮기기·지우기·복사는 그대로 안전하다** - 기즈모(`GizmoEditing::Begin`)·삭제·복사가 모두 `GetTopLevelSelectedObjects` 로 조상이 함께 골라진
  것을 빼므로 자식이 두 번 옮겨지지 않는다. 인스펙터는 고른 것 전부를 여럿 편집한다.
  ~~`[열림]` 기존 엔진은 **한 번 누르기**도 자손까지 골랐다. 우리는 누른 오브젝트 하나다.~~ → 2026-09-29 D-254 에서 누르기도 자손까지로 맞췄다(사용자 지시).
  시험: `TestBoxSelectInTheCanvasViewPicksWhatItTouches` 에 상자 밖의 자식·손자를 두고, 넷이 겹치지 않게 골라지며 맨 위 선택은 둘뿐인지 본다.
- **D-252. 캔버스 뷰의 편집 카메라는 가려는 카메라를 부드럽게 따라가고, 두 번 눌러 들어가면 카메라가 그리로 줌하며 나머지는 흰 막에 가린다.**
  (2026-09-28, 사용자 지시: "기존 엔진은 캔버스 뷰에서 더블클릭하면 해당 오브젝트가 카메라 줌 포커스하고, 해당 오브젝트 외에는 다 비활성
  (반투명흰색 렉트에 가려짐)처리했는데 지금 엔진엔 그 연출이 없네? 그리고 그 이전에 캔버스 뷰는 카메라 움직이면 스무싱효과 있었는데 그게 아예 없네.
  그거 넣어줘." 이어서 "빈공간 더블클릭 시 빠져나오는 것도 구현해. 기존엔진 잘 보고". Updates: D-157.)
  기존 `CCanvasViewTool` 에 있었는데 옮기지 않은 셋이다. D-157 은 두 번 눌러 들어가는 **고르기의 층**만 옮겼다.
  1. **스무딩.** `CanvasViewPanel` 이 카메라를 둘 든다: 가려는 카메라(`m_goalX`·`m_goalY`·`m_goalSize`)와 그리는 카메라(`m_centerX`·…).
     팬·휠·`맞추기`·들어가기는 가려는 카메라만 바꾸고, `OnDraw` 첫머리의 `FollowCameraGoal` 이 그리는 카메라를 남은 거리의
     `1 - e^(-10 x 델타)` 만큼 옮긴다(기존 `CAMERA_SMOOTH_SPEED = 10`, 0.3 초에 95%). 남은 거리가 배율의 0.05% 보다 작으면 붙인다 -
     지수로 다가가면 영영 닿지 않아 상태 글자의 숫자가 끝없이 떨린다. 그림·격자·고르기·기즈모는 모두 그리는 카메라로 센다.
     - **휠의 붙잡는 점은 가려는 카메라에서 잰다**(기존과 같다). 따라가는 도중에 거듭 돌리면, 그리는 카메라로 잰 점은 칸마다 다른 곳이다.
     - **세션에 남는 값과 `SetCamera` 는 가려는 카메라다.** 넣으면 따라가지 않고 곧바로 그 자리다 - 세션을 되살리며 날아가는 화면을 보일 까닭이 없다.
       월드/UI 보기를 바꿀 때도 곧바로 맞춘다(둘은 단위가 다르다). 3D 궤도 카메라는 따라가지 않는다.
  2. **들어가면 카메라가 그리로 간다**(기존 `FocusOnEntity`). 두 번 눌러 들어갈 때와 빈 곳을 두 번 눌러 나올 때, 그 오브젝트로
     `FocusCameraOn` 이 가려는 카메라를 옮긴다. 세로 절반은 오브젝트 반지름의 2.5 배(기존 `FOCUS_PADDING`), 가장 당겨도 0.5 다.
     **기존과 달리 자손까지 잰다** - 그림 없는 묶음 오브젝트로 들어가면 제 몸은 점이라, 제 몸만 재던 기존은 화면이 빈 곳으로 당겨졌다.
     **두 번 누르기를 기존 `OnDoubleClick`·`OnDoubleClickEmpty` 와 한 줄씩 대조했다.** 어긋난 것은 하나였다: 이미 들어가 있는 오브젝트의 몸을
     두 번 누르면 기존은 그것을 고르고 카메라를 다시 맞췄는데 우리는 무시했다 - 팬·줌으로 벗어난 뒤 제자리로 돌아오는 손짓이다. 이제 같다.
     뿌리에서 빈 곳을 두 번 누르면 기존은 선택을 비웠고 우리 코드에는 그 줄이 없어 보였지만, **두 번 누르기의 첫 누름이 빈 곳 누르기로 이미 비운다**
     (그 줄을 넣고 뮤테이션으로 빼 보니 시험이 그대로 통과해 알았다 - 넣지 않았다). 빈 곳을 두 번 눌러 한 층 나오고, 나온 오브젝트를 고르고,
     그리로 카메라를 맞추는 것은 기존과 같다. 들어간 오브젝트 밖의 오브젝트를 두 번 누른 것도 빈 곳이다(D-157 의 `MapToLevel`).
  3. **흰 막.** `EditorViewDesc::focusObject` 에 들어간 오브젝트의 인스턴스 번호를 실어 보내면(편집 뷰 요청은 한 프레임짜리라 포인터 대신 번호다),
     `SubmitEditorView2D` 가 장면을 다 낸 뒤 화면을 덮는 흰 사각형(틴트 알파 0.7, 기존 `FillViewportColor(1,1,1,0.7)`)을 내고,
     그 오브젝트와 자손의 아이템만 한 번 더 낸다. 렌더러는 낸 순서대로 그리므로(D-53) 새 파이프라인이 없다 - 막은 텍스처 없는 스프라이트다.
     뒤의 오브젝트에 가린 자손 조각도 막 위로 올라와 다 보인다. 캔버스 뷰가 겹쳐 그리는 콜라이더 선도 그 안의 것만 그린다(기존과 같다).
     3D 의 편집 뷰는 이 값을 읽지 않는다.
  시험: `TestSteppingInsideFramesTheObjectAndVeilsTheRest` 가 화면에서 잰다 - 두 번 누른 프레임에 가려는 카메라가 몸을 2.5 배로 담고,
  그 직후 한 유닛의 픽셀 수가 처음과 끝 **사이**에 있으며(스무딩), 다 온 뒤 목표 배율이고, 이웃의 빨강이 옅어지고 몸의 파랑은 그대로이며,
  휠로 벗어났다가 들어간 몸을 다시 두 번 누르면 2.5 배로 돌아오고, 빈 곳을 두 번 눌러 나오면 나온 몸을 담으며 빨강이 돌아오고,
  뿌리에서 한 번 더 두 번 누르면 선택이 빈다. D-157 시험은 들어간 뒤 카메라가 움직이므로 누를 자리를 다 온 카메라로 다시 잰다.
- **D-251. 에디터의 가이드 포커스: 막에 대상 위젯만 뚫고, 대상은 표식으로 가리키며, 부모부터 한 칸씩 열고, 입력은 ImGui 에 넣기 전에 거른다.**
  (2026-09-28 제안·확정. 사용자 문의 "반투명 렉트에 해당 위젯 부분만 마스킹해서 포커스를 두고, 그 위젯만 상호작용 가능하게" 에
  "애니메이션", "부모부터 차근차근 열리게" 가 이어졌다. 이름은 사용자 지시 "튜토리얼을 직접적으로 언급하기보단 GuideFocus 정도가 나은 듯",
  열린 둘은 "2번은 권고대로". 계획은 [guide-focus-plan.md](./guide-focus-plan.md).)
  (1) 기존 엔진에 같은 기능이 없다(소스·YAML·문서·git 로그를 찾았다). 새 계약이다.
  (2) 기구(`EditorGuideFocus` 모델 + `Widget::GuideFocus` 그리기)와 내용(`Guide`·`GuideStep`·`EditorGuide`)을 나눈다. `Tutorial` 이라는 말은 쓰지 않는다.
  (3) **대상은 ImGui ID 가 아니라 표식 `GuideFocusTarget{ NameId, key }` 로 가리킨다.** 메뉴 ID 는 번역된 글자이고 계층의 줄 ID 는 주소라
  둘 다 가리키는 데 못 쓴다. 그리는 쪽이 `Widget::SetNextItemTarget` 을 부르고 래퍼가 사각형을 기록한다. 표식 없는 위젯은 가리킬 수 없다.
  (4) **경로는 부모부터 적고 한 칸씩 연다**(이동 → 머묾 → 열기 → 다음). 패널·탭·헤더·트리·스크롤·계층 조상은 기구가 열고,
  메뉴·콤보·우클릭 메뉴는 사용자가 연다 - ImGui 에 메뉴를 코드로 여는 API 가 없다. 경로가 끊기면 로그를 남기고 그 단계를 건너뛴다.
  (5) **입력은 `PushInput`·`SubmitHostInput` 전에 거른다.** 허용 영역(구멍 ∪ 이 단계에서 열린 팝업 ∪ 말풍선) 밖의 누름·휠은 버리고,
  넘긴 누름의 뗌은 늘 넘긴다. 에디터 단축키는 ImGui 를 거치지 않으므로 `SetSuspended` 로 멈춘다.
  (6) 막은 foreground draw list 가 아니라 입력을 받지 않는 창에 그린다 - foreground 는 말풍선의 단추까지 덮는다. 구멍 테두리는 상호작용 색(D-245)이다.
  (7) 가이드가 연 패널·마디는 끝난 뒤 닫지 않는다. 대상 경로에 없는 모달이 뜨면 막을 걷고 기다렸다가 닫히면 잇는다.
  (8) **1 단계(모델과 입력 문)가 섰다**(2026-09-28). 둘을 설계에서 고쳤다. ① 단축키는 `SetSuspended` 가 아니라 켜진 동안
  `ProcessInput` 을 부르지 않는 것으로 막는다 - 키를 새로 잡는 설정 창이 `SetSuspended` 를 켜고 끄므로 함께 쓰면 한쪽이 다른 쪽을 푼다.
  ② 거르기는 **꺼져 있어도 매 프레임 거친다.** 켜기 전에 누른 버튼의 뗌을 켠 뒤에도 넘겨야 하는데, 켤 때에야 세기 시작하면 그 버튼을 모른다.
  변이 18 개 중 17 개가 잡혔고, 살아남은 것은 죽은 검사여서 지웠다.
  (9) **2~5 단계가 섰다**(2026-09-28, 사용자 지시 "다하고 보고해"). 표식(`Widget::SetNextItemTarget`, 래퍼 여덟과 `ReportGuideTarget`),
  막(입력을 받지 않는 창에 구멍을 뺀 격자 칠하기)·구멍 애니메이션·말풍선, 칸마다 이동 → 머묾 0.35 초 → 열기, 가이드 둘(`컴포넌트 추가하기`·
  `게임 빌드하기`). 여는 자리로 **새 최상위 메뉴 `도움말`** 을 두고(가이드 · 단축키 안내), 테마에 `GuideVeil`(`#11151A` 72%)·`GuideRing`(= `Accent`)을
  더했다. 변이 32 개가 모두 잡혔고, 실제 에디터를 캡처해 두 가이드를 끝까지 따라갔다. 팝업 기준선 내리기와 막의 그림은 자동 시험이 없다(계획 §4).
  (10) **말풍선의 단추는 단계가 정한다**(2026-09-28, 사용자 지시 "건너뛰기, 이전, 다음을 에디터 개발자 역량에 맡기자. 뭐는 되고 뭐는 안되고").
  `GuideStep::canSkip`·`canGoBack`(기본 켜짐)·`canGoNext`(기본 꺼짐). 다음 단추로 끝나는 단계에는 다음이 늘 있고, **Esc 는 막을 수 없다.**
  이전은 편집을 되돌리지 않고, 돌아온 단계는 조건이 이미 맞아도 다음을 기다린다. 처음에는 이전 자체가 없었다 - 계획에서 빠뜨린 것이었다.
  (11) **마지막 단계는 해낸 뒤 `이전 · 확인` 을 두고 확인으로 끝나며, 팝업은 대상을 품었는지로 가른다**(2026-09-28, 사용자 지적 "다 하면 이제 확인이
  나와야 할 것 같아", "메뉴 다른 것도 클릭이 되는데?"). 경로의 메뉴(대상을 품은 팝업)는 대상만 뚫리고, 대상이 연 목록(품지 않은 팝업)만 통째로 열린다.
  둘 다 처음 구현에 없던 것이었다 - 앞의 것은 설계에서 빠뜨렸고, 뒤의 것은 콤보 목록에 맞춘 규칙을 메뉴에도 그대로 쓴 설계 잘못이었다.
  (12) **조건은 단계에 들어설 때와 견준다**(2026-09-28, 사용자 지적 "이미 추가되어 있어서 그런 거 아님? 추가만 하니까 바로 넘어가더라").
  `GuideStep::onEnter` 가 들어설 때의 값을 `GuideStepMemo` 에 적고 `condition` 이 그것과 견준다. 지금 상태만 물으면 이미 맞아 있는 단계가 보이지도 않고 지나간다.
  (13) **예외는 단계가 다룬다**(2026-09-28, 사용자 지시 "오브젝트 선택 안 되어 있으면 다음 못 넘어가게 해. 그거 외에도 예외 처리 유의 좀").
  `nextBlockedReason`(다음을 회색으로 막고 까닭을 띄운다)·`retreatOnBreak`(끊기면 돌아갈 단계 - 선택을 잃으면 고르는 단계로)·조건이 기준을 다시 잡기
  (옮겨 고른 오브젝트)·치는 중의 Esc 는 칸의 것·허용 영역은 반열린 칸. 앞의 넷은 모두 말없이 끝나거나 넘어가지 않던 자리였다.
  (14) **계층 패널은 경로에 든 줄의 번호만 푼다**(2026-10-05, 사용자 지시 "계층 패널부터 고쳐"). 가이드가 켜진 동안 줄마다 선형 탐색인
  `Track` 을 불러 계층이 오브젝트 수의 제곱으로 돌고 번호표가 자랐다. 프레임 첫머리에 경로의 번호만 풀어 둔다(계획 §3.2).
  실측: 오브젝트 5000 개에서 틱이 1.15 ms → 14.79 ms 였던 것이 1.27 ms 가 되었다(Release, VSync 끄고 잼).

- **D-250. 벡터 타입의 이름을 `Vector2`·`Vector3`·`Vector4` 로 바꾼다. 줄이지 않는다.**
  (2026-09-27 이름 확정, 2026-09-28 적용. 사용자 지시 "Vec 대 Matrix도 이후에 고치자. 일관성 맞게
  Vector2,3,4로 고치는걸로" 와 "지금 아니면 아예 못 바꿔. 지금 바꿔야 해. 다 바꿔")
  Updates: D-241, D-57. 2026-09-15 에 스크립트 쪽에서 이미 `Vec2` → `Vector2` 로 정해져 있었고
  (jbroscript-syntax §7.1·§12 의 2 번), 여기서 **3·4 차원까지 넓혀 확정하고 실제로 바꿨다.**
  **왜**: `Vec` 은 줄이고 `Matrix` 는 안 줄여서 같은 헤더 안에서 규칙이 둘이었다. 줄이는 쪽으로
  맞추면(`Mat3x2`) 이미 `Matrix` 로 적힌 자리가 전부 바뀌는데 그쪽이 더 많고, 스크립트가 보는
  이름도 `Vector2` 다. **안 줄이는 쪽으로 맞춰야 엔진과 스크립트가 같은 말을 쓴다.**
  **바꾼 것**: `Vec2`→`Vector2`, `Vec3`→`Vector3`. 소스 87 개 파일, 문서 13 개 파일.
  `Matrix3x2`·`Matrix4x4`·`Quaternion`·`Color`·`Size`·`Rect` 는 그대로다.
  **`Vector4` 는 새로 만들었다** - 4 차원 자리가 비어 있었다(`Color` 와 `Quaternion` 이 각자 들고
  있었다). `Math3D.h` 에 `Quaternion` 옆에 두었고, **배치가 같아도 뜻이 달라 겸하지 않는다**:
  사원수는 회전이라 `w` 기본값이 1 이고 `Vector4` 는 숫자 넷이라 전부 0 이다. 겸하면 "기본값이
  무엇이냐" 에서 반드시 틀린다. 연산은 `Add`·`Subtract`·`Scale`·`Multiply`·`Dot`·`Length`·
  `Normalize`·`NearlyEqual` 과 동차 좌표의 `MakePoint`(`w=1`)·`MakeDirection`(`w=0`)·`ToVector3`
  (원근 나눗셈, **`w` 가 0 이면 나누지 않는다** - 무한히 먼 점이라 나눌 수 없고, 여기서 무한을
  만들면 그 값이 뒤로 번진다)다. 외적은 두지 않았다 - 4 차원에서 벡터 둘의 외적은 뜻이 없다.
  리플렉션 서술자 `"JBro.Vector4"` 도 함께 넣었다. **쓰는 자리는 아직 없다.**
  **걸릴 줄 알았는데 안 걸린 것**(2026-09-28 실측, 처음 적었던 경고는 틀렸다):
  - **저장 파일은 타입 이름을 담지 않는다.** `ReflectedYaml` 은 갈래(`Scalar`·`Sequence`·`Map`)로만
    읽고 쓴다 - 소스에 `typeName` 이 한 번도 나오지 않는다. 캔버스 파일의 `Type` 은 **컴포넌트**
    이름(`Transform2D`)이지 필드의 값 타입이 아니다. **파일을 옮길 일도 별칭을 둘 일도 없었다.**
  - **인스펙터도 안 걸렸다.** 타입 이름으로 위젯을 고르는 자리는 `Color`·`Radian`·`Degree`·
    `AudioBusName`·`PhysicsLayerMask`·`GameObjectHandle`·`Uuid`·`TextId` 여덟이고 벡터는 없다.
  - **스크립트 컴파일러도 이 이름을 모른다**(`JBroScriptCompiler`·`JBroc` 에 나오지 않는다).
  - 이름 충돌 없음: `Vector` 로 시작하는 타입이 트리에 하나도 없었다.
  **어떻게 바꿨나**: 단어 경계(`\bVec2\b`)로 걸어 `source`·`docs`·`tasks` 의 `.h`·`.cpp`·`.md`·
  `.vcxproj` 를 훑었다. `ThirdParty`·`Build`·`.vs` 는 뺐다. 단어 경계 덕에 ImGui 의 `ImVec2`·
  `ImVec4` 는 애초에 걸리지 않는다(`m` 과 `V` 사이가 경계가 아니다). 바꾼 뒤 남은 자리 0 으로 확인.
  **되레 물린 것 하나**: 치환이 **이 항목의 본문까지 먹어서** `Vec2`→`Vector2` 라고 적어 둔 줄이
  `Vector2`→`Vector2` 가 되었다. 뜻이 깨진 것을 보고 이 항목을 통째로 다시 썼다.
  문서를 일괄 치환할 때는 **그 문서가 자기 자신을 설명하고 있지 않은지** 먼저 본다.
  검증: Debug·Release 솔루션 전체 빌드 오류 0, `JBroTests` 양쪽 전부 통과.
  남긴 것: `Vector4` 를 쓰는 자리가 없다. 셰이더 상수와 동차 좌표를 다룰 때 쓰게 된다. [열림]

- **D-249. 기존 엔진에 있었는데 옮기지 않은 공용 값 타입을 Core 로 들인다.**
  (2026-09-27, 사용자 지시 "기존 엔진이 구현했던 걸 놓쳤던 거나 획기적인 타입들 있으면 말해봐" 와
  "다 필요해. 다 추가해") Updates: D-38, D-241, D-247. 기존 엔진 `Engine/Utillity` 를 훑어
  신규 트리와 대조한 결과다.
  **`Size`**(`Types/Size.h`): `SizeT<T>` 와 별칭 `Size`(실수)·`SizeU`(픽셀)·`SizeI`. 크기가 세 갈래로
  흩어져 있었다 - `Vector2 size`(렌더 월드·디버그 드로·물리 질의), `std::uint32_t width/height`
  (에셋·이미지 디코더·스프라이트 외곽선), `float width/height`(화면 좌표·기즈모 모델).
  **RHI 의 `Extent2D` 가 이미 `SizeU` 와 같은 모양이었으나 렌더 계층에 있어서** 에셋과 에디터가
  그것을 쓰지 못하고 낱개 멤버를 들고 다녔다. `Extent2D` 를 `SizeU` 의 별칭으로 만들어 합쳤다
  (쓰는 자리 72 곳은 그대로 컴파일된다 - 멤버 이름이 `width`·`height` 로 같다).
  **`BitFlag`**(`Types/BitFlag.h`): `HasAll`·`HasAny`·`HasNone` 을 이름으로 가른다. 생 정수로 쓰면
  `(flags & X) == X` 와 `!= 0` 을 자리마다 손으로 골라야 하고, X 가 비트 둘 이상이면 뜻이 다르다.
  **정수로 암시 변환하지 않는다** - 그러면 `flags & X` 가 되살아나 타입을 둔 뜻이 없어진다.
  **`Rect` 의 연산**(`Types/Math2D.h`): 타입은 있었으나 `{min, max}` 뿐이라 34 곳이 판정을 각자
  적고 있었다. `Width`·`Height`·`GetSize`·`Center`·`IsEmpty`·`Contains`·`Intersects` 와
  `MakeRect`·`MakeRectFromCenter`·`MakeRectFromPoint`·`IntersectRect`·`UnionRect`·`OffsetRect`·
  `ExpandRect` 를 더했다. **맞닿은 것은 겹친 것으로 센다** - 물리의 점 질의가 `Rect{ point, point }`
  이기 때문이다. **모서리는 `fmin`/`fmax` 로 고른다**(삼항 비교가 아니다): 한 점이 NaN 이라고 상자
  전체가 NaN 이 되면 그 물체가 모든 질의에 걸리거나 아무 질의에도 안 걸린다. 물리가 전부터 그렇게
  쌓아 왔고, 그 동작을 그대로 옮겼다. `IntersectRect`·`UnionRect` 가 `constexpr` 이 아닌 까닭도 이것이다.
  **`SafeAreaInsets`**(`Types/SafeArea.h`): 휴대 기기의 노치·홈 표시줄이 먹는 띠다. 신규 트리에도
  계획(`ui-plan.md`)에도 없었다. `WindowState` 가 표면 픽셀로 들고, 호스트가 화면 기준
  (`ScreenSpaceFrame`)으로 옮기며, `GetSafeScreenArea` 가 안쪽 사각형을 답한다.
  **그리는 영역은 줄지 않는다** - 그림은 화면 끝까지 가는 것이 맞고, 줄어드는 것은 사람이 눌러야
  하는 것이 놓이는 안쪽뿐이다. 데스크톱은 전부 0 이라 동작이 바뀌지 않는다.
  **`RemoveStaleEntries`**(`Types/FrameLiveness.h`): `Text2DSystem` 과 `Text3DSystem` 이 같은 청소를
  글자까지 똑같이 두 벌로 들고 있었다. 하나로 합쳤다. **도는 중에 지우지 않는다** - `Table` 은
  지우면 자리를 다시 놓으므로 아직 보지 않은 항목을 건너뛴다.
  **프렐류드**(`Types/Types.h`): D-241 로 수학 타입을 Core 로 올리고도 목록을 고치지 않아, 이 헤더
  하나만 넣어서는 `Vector2` 도 `Degree` 도 쓸 수 없었다. 각·수학·크기·`Delegate`·`Uuid`·`NameTable` 을
  더했다. `Simd128.h`(플랫폼 내장 함수)와 `TextOptions.h`(리플렉션 계층에 기댄다)는 뺐다.
  **프로파일러의 호출 횟수를 평균한다**: 기존 엔진 `CFrameSectionProfiler` 가 남긴 교훈이다.
  시간은 눌러 보여 주면서 횟수는 그때그때 값을 그대로 보여 주고 있었는데, 50Hz 고정 스텝을
  200fps 로 돌리면 네 프레임 중 셋이 0 으로 찍혀 **그 시스템이 안 도는 것처럼 읽힌다.** 실수로 들고
  평균해 `0.25` 처럼 보인다. (기존 엔진의 다른 교훈인 "프레임 안에서는 누적만 하고 끝에 한 번
  접는다" 는 신규 `Profiler` 코어가 이미 그렇게 하고 있었다 - `Push`/`Pop` 이 같은 이름·같은 겹을
  한 줄로 합쳐 `totalNanoseconds` 에 더한다.)
  **적용**: 물리의 경계 상자 쌓기(`ComputePolygonBounds`)·여유 넓히기·스윕 겹침 판정이 새 연산을
  쓴다. 브로드페이즈의 축별 비교는 **그대로 뒀다** - 쓸어 담기 알고리즘이 x 를 이미 걸렀으므로
  온전한 겹침 판정으로 바꾸면 한 축을 두 번 본다.
  검증: Debug·Release 솔루션 전체 빌드 오류 0·경고 0, `JBroTests` 양쪽 전부 통과.
  새 시험 묶음 `CoreValueTypeTests.cpp` 12 개. 헤더 자립성 번역 단위 5 개가 새로 생겼다
  (`Types_Angle`·`Types_BitFlag`·`Types_FrameLiveness`·`Types_SafeArea`·`Types_Size`) -
  **`Angle.h` 는 D-247 에서 생성기를 돌리지 않아 여태 빠져 있었다.**
  뮤테이션 4 개로 시험이 실제로 잡는지 쟀다(스크래치 `cl` 빌드, 초 단위): `HasAll` 을 `HasAny` 로,
  `UnionRect` 를 삼항 비교로, 생존 판정을 뒤집기, `Contains` 를 열린 구간으로 - **넷 다 잡혔고
  기준선은 통과했다.**
  `GameObject::m_flags` 가 `BitFlag` 이 되었다. **공개 API 는 생 정수 그대로다** - 캔버스 파일에
  숫자로 적히고 스크립트 경계를 건너므로, 바꾸면 저장 파일과 사용자 코드가 함께 바뀐다.
  **들이지 않은 것**: 기존 엔진의 `Layout2D`(정규화 비율 + 픽셀 오프셋)는 **D-237 이 이미 같은 일을
  한다** - `Transform2D::anchor`(0..1)가 정규화 채널이고 `position`(기준 픽셀)이 픽셀 채널이라
  `anchor * 화면 + position` 이 `Normalized * 해상도 + Pixel` 과 같은 식이다. 들이면 같은 뜻의
  길이 둘이 된다. D-57 논의에서 "Framework2D 에 남긴다" 고 제안만 되고 이식되지 않았던 것인데,
  이식하지 않은 것이 결과적으로 맞았다. 이 항목은 여기서 닫는다.
  남긴 것: 플래그 묶음마다 타입을 갈라 서로 섞는 것까지 막으려면 플래그 상수를 `enum class` 로
  바꿔야 하는데, 지금 상수들은 직렬화와 스크립트 경계를 함께 건너므로 따로 잡는다. [열림]
  **안전 영역을 어느 레이어가 따를지**는 정하지 않았다 - 배선만 해 두었고, 화면 레이어마다 켜고 끌지
  아니면 늘 따를지는 방향을 바꾸는 판단이라 사용자 확인이 필요하다. [열림]
  `Size` 를 컴포넌트 필드에 쓰려면 리플렉션 서술자가 있어야 한다. 아직 넣지 않았다. [열림]

- **D-248. 담는 것과 내주는 것이 다른 필드는 `JBRO_FIELD_PRIVATE` 로 닫고 접근자로 연다.**
  (2026-09-27, 사용자 지시 "로테이션은 내부에서 쓰는용 따로, 외부용 따로 둬야지" 와 "그냥 깨고 public, private
  둘로 나눌 수 있나?". 래퍼 타입으로 `rotation = 90` 문법을 지키는 안도 보였으나 사용자가 "걍 지금대로 하자,
  너무 헷갈린다" 로 접근자 쪽을 골랐다) Updates: D-247, D-38, D-47.
  **매크로**: `JBRO_FIELD_PRIVATE` 는 등록 함수만 public 으로 두고 필드를 `private:` 뒤로 옮긴다.
  리플렉션은 그대로 닿는다 - `JBroFieldAt` 이 클래스 안의 static 멤버라 멤버 포인터를 접근 제어 안에서
  가져오고, 그 뒤로는 `MakeFieldEntry` 의 람다가 주소만 들고 다닌다(`Field.h` 주석이 전부터 "private 멤버도
  같은 길이다" 라고 적고 있었다). 스크래치 실행으로 재 봤다: private 필드를 리플렉션이 읽고(`text=1.5707964`)
  쓰고(`FromText` 뒤 도로 180), 같은 클래스의 public 필드는 그대로였다.
  **`JBRO_FIELD` 는 public 인 채로 끝난다** - 필드 선언이 매크로의 맨 끝이고 `= 0.0f;` 가 매크로 밖에서
  이어져 뒤에 무엇도 붙일 수 없다. `JBRO_FIELD_PRIVATE` 는 private 인 채로 끝난다. 둘 다 자기 접근 지정으로
  시작하므로 섞어 써도 안전하지만, 매크로가 아닌 멤버를 이어 쓸 때는 접근 지정을 손으로 적는다.
  **적용**: `Transform2D::rotation` 은 `Radian` 으로 담고 `GetRotation()`/`SetRotation(Degree)` 로 도를,
  `GetRotationRadian()`/`SetRotationRadian(Radian)` 으로 라디안을 낸다. `worldRotation` 은 계산 캐시라
  `Radian` 으로 되돌렸다(D-247 에서 한 번 `Degree` 로 만들었던 것이 잘못이었다 - 시스템이 채우고 계산하는
  쪽만 읽는 값이다). **그래서 매 프레임 경로에는 변환이 하나도 없다.**
  기억해 두는 값도 담는 단위를 따른다: 물리의 `writtenRotation`·`pushedAngle`·`referenceAngle` 과
  계층 커맨드의 `Placement::rotation` 이 모두 `Radian` 이다.
  **컴파일러가 잡은 것**: 엔진 12 곳(트랜스폼 시스템·물리 기하와 어댑터·네트워크 복제·기즈모·캔버스 뷰·계층 커맨드)과
  시험 11 개 파일이 필드를 직접 만지고 있었다. 닫지 않았으면 그대로 남았을 자리다.
  **되레 만든 함정 하나**: 일괄 치환이 `x->rotation = v;` 를 `x->GetRotationRadian() = v;` 로 바꿨는데,
  `Radian` 이 클래스라 **임시 객체 대입이 컴파일을 통과하고 아무 일도 하지 않았다.** 물리 시험이 잡아 네 곳을 고쳤다.
  기각: 래퍼 타입(`Rotation2D`)으로 `rotation = 90` 문법을 지키는 안 - 쓰는 쪽이 헷갈린다는 사용자 판단.
  `__declspec(property)` - 멤버 포인터를 못 만들어 리플렉션이 못 잡는다. 어트리뷰트에 훅 함수 - `FieldAttributes` 가
  정적 자료뿐이고, 인스펙터·역직렬화만 걸리고 C++ 직접 대입은 못 막는다.
  검증: 솔루션 전체 Debug 빌드 오류 0, `JBroTests` Debug 전부 통과.
  남긴 것: `Camera3D::verticalFieldOfView` 와 `HingeJoint2D` 는 사용자가 고치는 값이라 `Degree` 로 열어 둔 채다. [열림]

- **D-247. 각도는 `Degree`·`Radian` 강타입으로 말하고, 사용자가 만지는 각은 도다.**
  (2026-09-27, 사용자 문의 "Degree랑 Radian 있어?" 에서 시작했다. 기존 엔진에 있는지를 내가 한 번 잘못 답했고,
  사용자가 "분명 있을텐데" 로 되짚어 `Engine/Utillity/Types/Degree.h`·`Radian.h` 를 찾았다.
  범위는 사용자가 "타입 + 쓰는 자리까지", 표기는 "외부 사용자 표기는 디그리" 로 정했다)
  Updates: D-38, D-47(`Transform2D` 의 필드), D-199(물리 커널 경계), D-241(Core 의 값 타입).
  **타입**: `JBro/Types/Angle.h` 에 `Degree`·`Radian` 과 `Pi`·`TwoPi`·`DegreesToRadians`·`RadiansToDegrees`.
  둘 다 `float` 하나를 감싸고 `sizeof`·`alignof`·trivially copyable·standard layout 이 `float` 와 같다.
  서로를 받는 생성자가 계수를 곱한다. 각끼리의 곱·나눗셈은 뜻이 없어 두지 않고, `/` 는 좌항 전용이다.
  리플렉션 설명서는 `CoreTypeDescriptors.h` 에 있고 `float` 코덱을 이름만 바꿔 쓴다
  (`MakeScalarTypeDescriptor` 가 이름을 인자로 받는 이유가 이것이었다 - 주석에 적혀 있던 `JBro.Degree` 가 이제 실제로 있다).
  **단위의 자리**: 사용자가 고치는 컴포넌트 필드는 도다 - `HingeJoint2D` 의 한계와 모터가 `Degree` 이고
  `Camera3D::verticalFieldOfView` 는 전부터 도였다. 엔진 안쪽은 전부 라디안이다 -
  `MakeTransformMatrix2D`·`FromAxisAngle`·`ObjectPose::angle`·`Transform2D` 의 회전과 월드 캐시가 `Radian` 이다.
  **`Transform2D` 의 회전은 담는 것과 내주는 것이 다르다**(D-248 로 이어진다): 라디안으로 담고
  `GetRotation()`·`SetRotation(Degree)` 로 도를 내준다. 저장 파일과 인스펙터도 도다.
  변경 전 조사에서 **엔진 계산에 도를 쓰던 자리는 하나도 없었다** - 도는 사용자가 고치는 필드와
  에디터 궤도 카메라뿐이었고, 기즈모만 예외였는데 그것이 아래의 결함 (1) 이다.
  **암시 변환은 열어 둔다.** `Float`·`Int`·`UInt` 와 같은 모양이라야 `angle = 0.0f` 가 된다. 그래서
  `Radian r = 30.0f`(사실은 도) 는 여전히 막지 못한다 - 얻는 것은 경계에서의 안전이고 리터럴의 단위는 사람이 맞춘다.
  양쪽으로 변환이 열려 있어 `Degree = Radian` 대입이 모호해지므로 정확 일치 대입을 양쪽에 따로 둔다.
  **깨워 낸 결함 (1)**: 에디터 기즈모가 `Transform2D` 의 회전을 **도로 읽고 도로 썼다**
  (`FromDegreesAboutZ(worldRotation)`, `localAngleDegrees = transform->rotation`). 렌더러·물리는 라디안이므로,
  캔버스 뷰에서 기즈모로 90° 돌리면 `rotation` 에 90 이 적히고 화면에는 90 라디안으로 그려졌다.
  기즈모 안에서는 읽기와 쓰기가 둘 다 도라 자기들끼리 앞뒤가 맞아 테스트를 통과했고, 기즈모와 렌더러를
  한 번에 재는 테스트가 없어 지금까지 드러나지 않았다. 사용자 확인 뒤 라디안으로 고쳤다.
  **깨워 낸 결함 (2)**: 물리 어댑터의 `writtenRotation` 이 한 곳에서는 도(컴포넌트를 되비추며), 다른 곳에서는
  라디안(커널에서 되받으며)으로 채워졌다. 그래서 "사용자가 그 사이 옮겼나" 를 재는 비교가 늘 참이 되어
  **몸이 영원히 잠들지 않았다.** 되비추는 필드는 되비추는 대상과 같은 타입이어야 한다.
  **깨워 낸 결함 (3)**: 캔버스 뷰의 콜라이더·폴리곤·스프라이트 그리기 네 곳과 계층 커맨드 하나가
  회전을 `float` 로 받아 `std::cos` 에 바로 넣고 있었다. 도가 되면 전부 틀리므로 `Radian` 으로 받게 했다.
  **걷어낸 중복**: `Pi` 세 벌(기즈모 편집·기즈모 모델·캔버스 뷰의 `HalfTurn`), `TwoPi` 두 벌(2D·3D 디버그 그리기),
  그리고 물리 어댑터의 `constexpr float Radian`(이름이 타입과 같은 변환 계수).
  검증: 솔루션 전체 Debug 빌드 오류 0, `JBroTests` Debug 전부 통과. 변환·정규화·코덱은 스크래치 실행으로 실측했다
  (180° → 3.141593 rad, 되돌려 180.000, `Normalized180(370°)` → 10°, `NormalizedPi(2π+1)` → 1.0000, size 4·align 4).
  남긴 것: 스크립트 문법(JBroScript)에서 각을 어떻게 적을지는 언어가 설 때 정한다. [열림]

- **D-246. 경계를 넘는 콜백은 함수 포인터와 사용자 자료를 묶은 `Delegate<Sig>` 한 값으로 적는다.** (2026-09-27, 사용자 문의: "게임엔진에서 사용할만한 특이한 유틸같은거 또 없을까" 에서 후보를 추려 첫째로 고른 것이다)
  (1) 엔진은 경계를 넘는 콜백을 `void (*)(void* user, ...)` 와 그 짝인 `void* user` **두 칸**으로 적어 왔다(`AudioMixerDesc::openStream`·`openStreamUser`, `AudioBusProcessCallback`, `IPlatform::AudioRenderCallback`, `JAllocator::AllocateThunk`). 모양 자체는 옳다 - POD 라서 경계를 넘고 캡처를 소유하지 않아 프레임 경로에서 할당하지 않는다. **틀린 것은 둘이 별개의 변수라는 점이다** - 한쪽만 대입하거나 엉뚱한 `user` 를 건네는 실수를 컴파일러가 잡지 못하고 실행 중에야 드러난다.
  (2) `JBroCore` 의 `JBro/Types/Delegate.h` 에 `Delegate<R(Args...)>` 를 두었다. 칸은 `function`(첫 인자가 `void*` 인 썽크)과 `user` 둘뿐이고, 거는 길은 셋이다 - 멤버 함수 `Bind<&Cls::Method>(instance)`, 자유 함수 `Bind<&Func>()`, 기존 짝을 그대로 받는 `FromThunk(thunk, user)`. 부르는 것은 `IsBound()` 로 본 뒤 `Invoke(...)` 다. **비었을 때 무엇을 돌려줄지 타입이 정하지 않는다** - 반환값이 있는 델리게이트에서 임의의 기본값을 만들지 않기 위해서다.
  (3) 실측: `sizeof` 는 포인터 둘(16 바이트), `is_trivially_copyable` 과 `is_standard_layout` 이 참이다. `memcpy` 로 바이트 왕복한 뒤에도 같은 대상을 부른다(`DelegateTests.cpp` 의 아홉 시험, `/W4 /WX` 경고 없음). 기존 `int (*)(void*, int)` 짝과 **양방향으로** 오간다 - 그래서 경계를 한 번에 바꾸지 않고 한 자리씩 옮길 수 있다.
  (3-1) **뮤테이션 아홉이 모두 잡혔다**(살아남음 0). 처음 여섯 가운데 셋은 단언이, 둘은 `/WX` 의 미사용 인자 경고가 잡았고, 하나(`Invoke` 가 엉뚱한 `user` 를 건넨다)는 **단언이 아니라 크래시로만** 죽었다. 컴파일러가 잡은 둘을 컴파일되는 판으로 고쳐 다시 넣자 **하나가 살아남았다** - 동등 비교에서 `function` 검사를 빼도 시험이 통과했다. 그래서 시험을 셋 보강했다:
  (ㄱ) 부르기 **전에** `user` 칸을 직접 본다(부른 뒤에 보면 빈 `user` 로 멤버 함수를 불러 먼저 터지고 진단이 남지 않는다), (ㄴ) 같은 대상에 **다른 멤버 함수**를 건 둘이 서로 다름을 본다, (ㄷ) 넘어온 `user` 를 적어 두는 자유 함수 썽크로 `Invoke` 가 제 사용자 자료를 건네는지를 크래시 없이 본다. 이 시험은 멤버 바인딩 시험보다 **앞에** 둔다 - 뒤에 두면 앞에서 터져 도달하지 못한다.
  (3-2) 얻은 것: **"잡혔다" 를 셀 때 무엇이 잡았는지를 본다.** 컴파일 오류나 크래시로 죽은 것은 시험이 잡은 것이 아니고, 그 자리를 고쳐 보면 시험의 구멍이 드러난다.
  (4) **이 타입이 풀지 못하는 것.** 수명은 책임지지 않는다 - `user` 가 먼저 죽으면 매달린 포인터이고, 거는 쪽이 떼야 한다. 그리고 16 바이트 값은 x64 에서 무잠금 원자 교체가 보장되지 않아, 오디오 버스 처리기(D-206)처럼 다른 스레드가 읽는 중에 갈아 끼우는 자리는 지금의 "떼고 · `inProcessor` 가 내려가기를 기다리고 · 새로 거는" 차례가 여전히 필요하다. 그 차례를 `AtomicDelegate` 한 자리로 모으는 것은 남긴다.
  (5) **기존 코드는 이번에 바꾸지 않았다.** 타입과 시험만 세우고, 새로 쓰는 자리부터 적용한다 - 오디오 쪽은 스레드 차례가 얽혀 있어 옮길 때 따로 검증해야 한다. 멀티캐스트(여럿 걸기)도 필요해질 때 더한다.
- **D-245. 에디터 색은 뜻으로 쓰고, 밝기 계층을 지키며, 뷰포트 바탕은 전역 스타일 밖에 둔다.** (2026-09-27, 사용자 지시:
  "에디터 레이아웃이나 테마, 스타일 등을 관리할 거야" 에 이어 팔레트와 치수 표를 넘겨받았다. **D-73 을 대체한다** - 기존 엔진
  테마를 그대로 옮긴다는 조항과 "바꿀 이유를 적고 바꾼다" 는 단서를 함께 걷는다)
  (1) 색 63 개를 다시 잡았다. **파랑 `#3B82F6` 은 상호작용에만**(고른 것·초점·체크·슬라이더·도킹·탐색·주 동작),
  **호박색 `#E0A33C` 은 주의에만**(경고·저장 안 됨), **빨강 `#E05A52` 은 오류에만**(틀린 칸·`Severity::Error`) 쓴다.
  금색 체크 표시는 없앴다 - 늘 켜져 있는 자리가 경고와 같은 색이면 경고가 눈에 들어오지 않는다. 체크된 칸은
  `CheckboxSelectedBg` 를 파랑으로, 표시를 흰색으로 둔다.
  (2) 밝기 계층은 `#11151A`(작업 공간) → `#171C23`(패널) → `#202731`(떠 있는 면) → `#252E39`(글자 칸·단추) →
  `#303B49`(올림)이고, 누른 상태(`#1B222B`)는 글자 칸보다 어둡다. 테두리는 **불투명하다**(`#2C3542`) - 반투명한 테두리는
  뒤에 무엇이 오느냐에 따라 두께가 달라 보인다. 전에 비워 두던 `CheckboxSelectedBg`·`DragDropTargetBg`·`UnsavedMarker`
  세 개도 채웠다.
  (3) 치수: 창과 자식 창의 모서리를 **0 으로 되돌렸다**(도킹으로 맞닿은 자리마다 바탕이 비치는 틈이 생긴다). 팝업은 4,
  **탭의 위 모서리는 6** 이다 - 각진 탭은 띠를 칸으로 나눈 것처럼 보였다. `FramePadding (6,4)`·`ItemSpacing (8,6)`·
  `CellPadding (6,4)` 로 숨통을 텄고, `GrabMinSize 18`·`ScrollbarSize 12`·`IndentSpacing 18`·`SelectableTextAlign (0,0.5)`·
  `InputTextCursorSize 1.5`·`DisabledAlpha 0.55`·`TabBarBorderSize 2`·툴팁 지연 `(0.20 / 0.25 / 0.50)` 이다.
  `WindowMinSize` 는 (60,30) 에서 **(80,40)** 으로 올렸다.
  (3-1) **띠와 탭을 면으로 갈랐다.** 메뉴 줄과 상태 표시줄은 `Raised`(#202731) 로 패널보다 한 단 위이고, 맞닿는 쪽에
  `Line`(#2C3542) 선을 긋는다(`Widget::EndMenuBar` 와 `DrawStatusBar`). 탭은 띠 `#11151A`(초점 없음) / `#161C24`(초점 있음),
  고르지 않은 탭 `#1B222B`, 고른 탭 `#2A333F` 다. **처음에는 띠(`TitleBgActive`)와 고른 탭(`TabSelected`)에 둘 다
  `Raised` 를 주었는데, ImGui 가 도크의 탭 띠 바탕을 `TitleBgActive` 로 그리는 탓에**(`imgui.cpp` 의 `DockNodeUpdateTabBar`)
  **초점이 가는 순간 어느 탭이 열려 있는지 사라졌다.** 고르지 않은 탭도 띠와 같은 색이면 탭이 아니라 띠에 얹힌 글자로
  보여, 탭 사이의 틈만 도드라졌다. 화면을 직접 보고서야 드러난 것들이다.
  (3-2) `[열림]` 고른 탭 위의 강조선은 모서리가 둥글면 ImGui 가 **호로 그린다**(`imgui_widgets.cpp` 의 `TabItemEx`,
  `style.TabRounding > 0` 분기). 직선으로 긋고 모서리에서 끊으려면 그 자리를 고쳐야 하는데, 그러면 저장소의 첫 ImGui
  수정본이 된다(`ThirdParty/README.md` 의 "고치지 않는다"). 지금은 호로 둔다.
  (4) **뷰포트 바탕은 전역 스타일이 아니다.** `EditorTheme::ViewportBackground`(`#0E1115`)를 캔버스 뷰와 게임 뷰가 직접
  쓴다. 가운데가 가장 깊은 작업 공간으로 읽혀야 하는데, 그만큼 `WindowBg` 를 내리면 패널 위 글자 대비가 함께 무너진다.
  (5) **실측으로 드러난 것 둘.** ① `WindowMinSize.y` 를 40 으로 올리자 알림 상자가 그 높이로 늘어나 상태 표시줄을 덮었다
  - ImGui 는 `SetNextWindowSize` 로 잡은 크기도 `WindowMinSize` 로 올린다(`CalcWindowMinSize`, `AlwaysAutoResize` 만 예외).
  상태 표시줄이 이미 같은 이유로 풀고 있었고, 알림 더미도 `ImGuiStyleVar_WindowMinSize (1,1)` 를 밀어 고쳤다.
  ② 글자색을 순백에서 `#E4E8EE` 로 내리자 `EditorUITests` 의 "밝은 픽셀" 셈(채널 > 200)이 글자 가장자리를 전부 놓쳐
  무너졌다. 그 검사가 묻는 것은 폰트 아틀라스가 올라갔는지이지 글자색이 아니므로 문턱을 150 으로 내렸다.
  (6) **에디터 테스트의 좌표를 실제 자리에서 받아 오게 고쳤다.** 창 한가운데에 픽셀을 더해 캔버스의 오브젝트를 짚던
  네 자리(사각 선택·우클릭 메뉴·기즈모 공간·감춘 오브젝트)는 `EditorApplication::CanvasViewWorldToScreen` 으로 바꿨고,
  인스펙터에서 항목을 훑던 세 헬퍼(`FindInspectorItem`·`FindListItem`·`FindListItemNearRightEdge`)는 패널을 굴려 가며
  찾는다(`ScrollingInInspector`). 간격이 조금만 바뀌어도 그 자리들이 화면 밖으로 밀려 났다 - 테마를 만질 때마다
  다시 깨질 자리라, 값이 아니라 자리를 묻게 바꿨다.
- **D-244. 임시 시험 코드는 커밋하지 않고 main 에 절대 병합하지 않는다.** (2026-09-27, 사용자 지시: "테스트 코드는 메인에 절대 병합하지
  않는다는 규칙 추가해" - 범위를 물었고 "임시 시험 코드만" 으로 답했다) 대상은 시험 하나만 돌리는 진입점 훅(환경 변수 분기)·디버그 출력·
  시험 함수 하나만 부르는 임시 분기·뮤테이션 러너와 그 변이다. 스크래치나 커밋하지 않은 작업 트리에만 두고, 커밋 전에 걷어 낸 뒤 `git grep` 으로
  확인한다. 정식 시험(`Tests/*.cpp` 의 검사와 등록)은 대상이 아니다 - `ProjectRule.md` §12 가 변경과 같은 커밋을 요구한다. 계약은 §13.
- **D-243. 디버그 드로는 호스트의 고정 용량 선 저장소이고, 스크립트는 차원별 서비스로 그리기만 하며, 렌더 브리지가 뷰마다 픽셀 두께의 사각형으로 그린다.**
  (2026-09-27, [time-plan.md](./time-plan.md) §2.4. 사용자 요청은 D-242 과 같다) 기존 엔진에 3D 디버그 드로는 없었다.
  (1) `DebugLine`(36 B: 양 끝·RGBA8·픽셀 두께·게임 시간)과 `IDebugDrawSystem::AddLines` 는 `JBroRuntime`, 저장소 `System::DebugDrawSystem` 은
  `JBroHost` 다. 공통 `SystemContext` 5 에 `DebugDraw` 슬롯. 용량은 엔진이 설 때 한 번 잡고(`EngineConfig::maxDebugLines`, 16384) 넘치면 버리고 센다.
  (2) 수명: 0 초짜리는 한 프레임, 0 초 초과는 게임 시간으로 줄고, 고정 스텝에서 그린 0 초짜리는 다음 고정 스텝까지 남는다. 멈춘 프레임에는 거두지
  않는다. 재생을 시작하고 멈출 때 비운다.
  (3) 서비스 `DebugDraw2DService`(Line·Ray·Arrow·Rect·Circle·Polygon·Cross)와 `DebugDraw3DService`(Line·Ray·Arrow·Box·Sphere·Circle·Axes·Cross)가
  차원별 서비스 컨텍스트(2D 4, 3D 2)에 있다. 도형을 선으로 펴 64 개씩 `AddLines` 한 번으로 넘긴다(`Internal::DebugLineBatch`, 힙 없음).
  (4) 그리기는 새 파이프라인 없이 2D 는 흰 스프라이트, 3D 는 월드 텍스트 사각형이다(메시 뒤 깊이 테스트, 컬링 없음). 두께는 뷰의 배율로 바꾼 픽셀이다.
  제출 상한에 걸린 선은 프레임을 실패로 만들지 않는다. 게임 뷰는 게임 실행이 프로젝트의 `DebugModeEnabled`(전에는 읽기만 했다), 에디터가 제 토글로,
  캔버스 뷰는 `EditorViewDesc::debugDraw` 로 정한다.
- **D-242. 시간과 난수는 엔진이 소유한 `TimeSystem`·`RandomSystem` 이고, 스크립트는 공통 `ServiceContext` 의 `Time`·`Random` 으로 읽으며, 훅은 델타를 인자로 받지 않는다.**
  (2026-09-27, [time-plan.md](./time-plan.md). 사용자 요청: "스크립트 인자에 델타를 받는건 뭐냐 - 기존 엔진과 비교해 재설계해서 완전히 이식하고
  추가 기능과 구조 개선까지") Updates: D-43(공통 `SystemContext` 가 처음으로 차원 무관 슬롯을 갖는다), D-131(멈춤은 시계가 든다).
  (1) `GameScriptBase::OnUpdate()`·`OnFixedUpdate()` 는 인자가 없다. §7 의 "매 호출마다 delta time 을 전달하는 구조를 기본으로 삼지 않는다" 를
  어기고 있었다. 기존 엔진도 인자가 없었다. 엔진 시스템의 `GameSystem::OnUpdate(Canvas&, float)` 는 엔진 레이어라 그대로 받는다.
  (2) 인터페이스(`ITimeSystem`·`FrameTime`·`IRandomSystem`)와 값 서비스(`TimeService`·`RandomService`)는 `JBroRuntime` 에, 구현은
  `JBroHost` 에 둔다. 텍스트(`ITextSystem`)가 남긴 길이다. 새 Tier S 모듈을 만들지 않는다 - 공통 블록은 `BindScriptModuleContexts` 가 이미 묶는다.
  판번호: 공통 `SystemContext` 4, `ServiceContext` 2.
  (3) **시간은 한 자리다.** 프레임 델타 상한(0.25 초)·타임스케일(0~100, 스크립트가 바꿀 수 있는 유일한 값)·멈춤·한 프레임 진행·고정 스텝
  누산(상한 4)이 모두 `TimeSystem` 에 있고 두 프레임워크의 누산기를 지웠다. `IFramework::Update()` 는 인자가 없고 `FrameworkContext::time` 이
  필수다. 상한을 넘어 버린 스텝만큼 게임 델타도 줄여 `Time()` 과 `FixedTime()` 이 어긋나지 않는다. 고정 스텝 안에서 서비스의 `DeltaTime()`·
  `Time()` 은 고정 델타·고정 시간이다. 누적 시간은 double 이다.
  (4) **난수는 PCG32 `RandomStream`(`JBroCore`, 16 B 값)** 이고 정수 구간(Lemire 거절)·실수 [0, 1) 매핑까지 우리 코드라 같은 씨앗이면 컴파일러와
  무관하게 같은 수열이다. 엔진 흐름은 잠그지 않고(메인 스레드 전용), 게임은 `MakeStream` 으로 제 흐름을 든다. 씨앗은 프로젝트 `RandomSeed`
  (0 이면 재생마다 새로 뽑아 로그에 남긴다).
  (5) 프로젝트 파일 최상위 `FixedDeltaTime`·`MaxFixedSteps`·`MaxDeltaTime`·`RandomSeed` 를 둔다. 에디터에 한 프레임 진행이 생긴다(기존 엔진에 없었다).
- **D-241. 수학 값 타입을 전부 `JBroCore` 로 옮긴다. D-57 을 뒤집는다.**
  (2026-09-27, 사용자 지시 "이게 뭐 전용타입이야? 그냥 코어로 옮겨". 범위와 스크립트 노출은 사용자가 골랐다:
  "값 타입 + 순수 연산 함수", "그냥 보이게 둔다") Obsoletes: D-57. Updates: D-38(적용 범위가 넓어진다),
  D-199·D-200(두 커널의 의존), ProjectRule §10.1·모듈 계층 표.
  **옮긴 것**: `Vector2`·`Rect`·`Matrix3x2` 와 `MakeTransformMatrix2D`·`MultiplyMatrix3x2` 가
  `JBroFramework2D/Math2D.h` → `JBro/Types/Math2D.h`, `Vector3`·`Quaternion` 과 연산 함수 열셋이
  `JBroFramework3D/Math3D.h` → `JBro/Types/Math3D.h`, `Matrix4x4` 와 `MultiplyMatrix4x4` 가
  `JBroGraphics/Renderer.h`·`Framework3DSystem/Math3DMatrix.h` → 새 `JBro/Types/Matrix4x4.h`.
  리플렉션 설명서 둘은 `JBro/Reflection/Math2DReflection.h`·`Math3DReflection.h` 로 간다 -
  값 타입과 갈라 두는 이유(매 프레임 경로가 리플렉션 기계를 물지 않게)는 옮기기 전과 같다.
  **남긴 것**: 좌표계와 깊이 범위를 전제하는 함수(`MakeRotationMatrix`·`MakeTransformMatrix3D`·
  `MakeViewMatrix`·`MakePerspectiveMatrix`·`MakeOrthographicMatrix`·`TransformPoint`)는
  `Framework3DSystem/Math3DMatrix.h` 에 그대로 둔다. 그 규약은 시스템 단계의 계약이다.
  `Types/Types.h` 프렐류드에는 넣지 않았다 - `Add`·`Scale`·`Multiply`·`Dot`·`Length`·`Normalize` 가
  `JBro` 에 전역으로 퍼지면 이름 충돌이 이 변경과 먼 자리에서 터진다.
  **근거**: D-57 이 든 "2D 프로젝트가 3D 수학을 링크하지 않는다" 는 성립하지 않았다 - 세 헤더는 전부
  `struct` 와 `inline` 함수라 링크할 심볼이 없고, 실제 대가는 include 비용뿐이었다. 그 대신
  2D·3D 를 모두 보는 코드가 양쪽 모듈을 끌어와야 했다.
  **받아들인 대가**: Core 는 모든 스크립트의 include 경로에 있으므로 2D 스크립트에서도
  `Vector3`·`Quaternion`·`Matrix4x4` 가 보인다. 수학 값 타입은 2D/3D 배타성의 대상이 아니라고 정했고,
  배타성은 컴포넌트와 서비스 수준에서만 유지한다.
  **덤으로 걷은 것**: `JBroPhysics2D` 가 `Vector2` 하나 때문에 받던 `JBroFramework2D` include 경로가
  죽어 vcxproj 에서 뺐다. 물리 커널은 이제 문서가 말하던 대로 진짜 `JBroCore` 만 본다.
  검증: 솔루션 전체 Debug 빌드 오류 0, `JBroTests` Debug 전부 통과(`Public header composition`·
  `Script API prelude` 포함), 자체 포함 번역 단위 275 개 재생성. 음성 테스트: `JBroPhysics2D` 소스에
  `JBro/Framework2D/Component/Transform2D.h` 를 넣으면 `C1083` 으로 죽는다.
  이름의 일관성 없음(`Vec` 대 `Matrix`, `Vector4` 없음)은 사용자가 이번에 손대지 말라고 해 남겼다.
  **→ 이름은 D-250 에서 `Vector2`·`Vector3`·`Vector4` 로 정해졌다. 바꾸는 작업은 아직 남았다.**

- **D-240. 오디오 전체 점검: 다섯 갈래(믹서·이펙트·디코드와 스트리밍·게임 쪽 시스템·시험과 문서)를 반례로 훑어 찾은 결함을 고친다.**
  (2026-09-27, [audio-plan.md](./audio-plan.md) §3-13, 사용자 요청 "오디오 싹 훑으면서 검증해봐. devil로 반례도 찾아가면서") Updates: D-203·D-205·
  D-231·D-235. (D-238·D-239 는 브랜치 `text2d`·`pixelperfect` 가 먼저 잡아 건너뛴다.)
  정한 것(고친 것): (1) **`Play` 는 거절할 까닭을 모두 본 뒤에야 훔치거나 줄여 끈다** - 전에는 자리를 훔친 뒤 섞는 자리가 없어 거절하면 옛
  소리만 죽었다(동시 수의 교체도 같다). 디스크 스트림 자리가 없는 것도 미리 본다. (2) 섞는 자리를 내줄 루프는 새 소리보다 우선순위가 높지
  않은 것만이다(훔치기와 같은 규칙) - 우선순위 0 의 한 번짜리가 음악을 밀어냈다. (3) `Update` 는 루프도 끝에 닿으면 거둔다 - 열지 못한
  디스크 스트림 루프가 소리 없이 보이스와 스트림 자리를 영원히 쥐었다. (4) 끝났지만 아직 거두지 않은 한 번짜리를 멈추면 거둔다 - 다시 틀 때
  처음부터 다시 울렸다. (5) 시작 지연 중에 가상이 된 루프는 지연이 끝나는 때부터 센다. (6) 다시 쓰는 클립 자리는 쿨다운 시계를 물려받지
  않는다. (7) 버스에 들어오는 유한하지 않은 샘플과 사용자 처리기가 낸 것을 0 으로 바꾼다 - 필터·컴프레서 상태에 박혀 부모 버스가 영원히
  먹통이 됐다. (8) 끈 메아리·잔향·코러스·피치를 다시 켜면 지연선을 비운다 - 끈 동안 멈춰 있던 옛 소리가 다시 났다. (9) 제 소리가 흘러드는
  버스(조상·센드)를 더킹 트리거로 두지 않는다. (10) 버스 자리를 다시 쓰면 옛 버스의 매개변수와 오디오 스레드 상태를 비운다. (11) 페이드 도중의
  새 페이드는 지금 음량(`gainNow`, 오디오 스레드가 블록마다 내보낸다)에서 남은 거리로 속도를 잰다. (12) 디스크 스트림의 오디오 스레드는
  `written` 을 세대보다 먼저 읽는다 - 거꾸로면 옮기기 직후에 옛 세대로 새 프레임을 읽고 링이 넘쳤다. 옮긴 뒤 첫 채움 전의 무음은 끊김으로 세지
  않는다. (13) `AudioMixer::WaitForStreamsIdle` - 호스트는 프로젝트를 닫을 때 에셋의 바이트 출처를 내리기 전에 스트리머가 열던 파일을 다
  닫기를 기다린다(여는 중에 출처가 풀리면 풀린 메모리를 읽었다). (14) 장치를 원하는데 없는 동안 호스트가 프레임 길이만큼 믹서를 소리 없이
  당긴다 - 믹서의 시계가 멈춰 한 번짜리가 거둬지지 않고 쿨다운이 풀리지 않았다. (15) 프로젝트 설정을 저장해 버스를 다시 세우면 재생 중인
  소스가 제 버스로 다시 이어진다(버스 구성 세대 `AudioSource::Runtime::busGeneration`) - 전에는 Master 에 남았다. 목록에 Master 가 없으면
  Master 는 기본으로 돌아간다. (16) 버스를 **조종**하는 서비스 호출(음량·음소거·이펙트·페이드)은 모르는 이름을 Master 로 보내지 않는다 -
  오타 하나가 게임 전체를 음소거했다. 재생은 전처럼 Master 로 떨어진다. (17) 멈춰 둔 보이스가 거둬지면 소스는 `Finished` 다(전에는
  `Paused` 에 남았다). 믹서가 실제로 멈췄을 때만 `Paused` 가 된다. (18) 게임을 멈추면 리스너 속도의 기준을 버린다(다시 켠 첫 프레임의 도플러 튐).
  시험을 고친 것: 늘 참이던 피치 시프트 검사, 공격 구간을 건너뛰던 리미터 검사, 창의 봉우리만 보던 스트림 이음매(가장 긴 무음·가장 큰 튐으로),
  같은 크기의 새 사인에 기대던 해제 뒤 읽기 검사(표지값으로 덮는다), 프레임워크 갱신을 건너뛰던 할당 검사, 다른 세션과 같은 폴더를 쓰던
  시험 폴더(프로세스 번호). 기각·남긴 것: MP3·OGG·FLAC 의 실제 파일 시험(이 기계에 인코더가 없다 - 계획서 §5), 서로 더킹하는 두 버스(떨림은
  설정의 문제), 2D 리스너의 깊이가 재생 중에 바뀔 때의 감쇠(재시작 때 맞춰진다), 워커 디코드 도중 옵션이 바뀐 에셋(에디터, 다음 변경에 맞춰진다).
- **D-239. 2D 카메라는 그릴 수 없는 값이면 건너뛰고, `PixelPerfect` 는 기준 해상도를 정수 배율로 가운데에 놓고 레터박스를 두며, 카메라가 화면에 무엇을 보이는지는 한 함수가 잰다.** (2026-09-27) Updates: D-58.
  사용자가 정했다("계약 고쳐, 기존 엔진 계약을 따르는 게 아니라 참고한다", 나머지는 권고대로). D-58 의 "세부 계약은 기존 엔진의 것을 따른다" 는
  지킬 수 없었다 - 기존 엔진 `Camera2D` 에는 PixelPerfect 가 없다(`Orthographic`·`PerspectiveReady`). 그 자리를 이 결정이 대신한다.
  - **안전장치**: 그 전에는 `BuildCamera` 가 거절하는 카메라(구현 안 된 투영·크기 0 이하·`nearPlane ≥ farPlane`)가 하나라도 뽑히면 프레임이 `Failed` 가 되어
    에디터가 첫 프레임에 꺼졌다(todo-2d "카메라" 의 실측). 이제 `Camera2DSystem::SelectCamera` 가 그런 카메라를 건너뛴다 - 다음 카메라가 있으면 그것으로,
    없으면 카메라가 없는 것과 같다. 경고는 그런 카메라가 새로 생길 때 한 번 남기고, 게임 뷰는 "카메라 없음" 대신 그 까닭을 보인다.
    캔버스의 값이 잘못된 것은 장치 오류가 아니다 - `Failed` 는 렌더러가 실제로 실패한 경우에만 남긴다.
  - **`PixelPerfect`**: `Camera2D.pixelsPerUnit`(기본 100, 스프라이트 에셋의 기본 PPU 와 같다)을 쓴다. 새 엔진에는 프로젝트 단위 PPU 가 없어 카메라에 둔다
    (Unity 의 Pixel Perfect Camera 도 카메라에 둔다). 보이는 반폭·반높이는 `기준 해상도 / (2 × pixelsPerUnit)` 이고 `orthographicSize` 는 쓰지 않는다.
    배율은 `k = floor(min(대상 폭 / 기준 폭, 대상 높이 / 기준 높이))` 이고, `기준 × k` 사각형을 대상 가운데(정수 픽셀)에 놓는다. 남는 띠는 카메라의
    `clearColor` 다(렌더 패스가 대상 전체를 지운다). 대상이 기준보다 작아 `k < 1` 이면 비정수 배율로 줄여 넣는다 - 픽셀이 맞지 않지만 보이기는 한다
    (에디터의 작은 게임 뷰가 이 경우다). 카메라 위치는 뷰 공간에서 원본 1 픽셀(`1 / pixelsPerUnit`)에 맞춘다. 스프라이트 위치 스냅은 하지 않는다(열림).
  - **화면 레이어도 그 사각형 안에 그린다**(D-237 과 만남). `ScreenSpaceFrame` 에 그려지는 사각형(`area*`)을 두고, 화면 레이어의 크기 재기(`ComputeScreenExtent`)와
    포인터 역투영(`ScreenPixelToNormalized`)이 대상 전체 대신 그것을 쓴다. 비어 있으면 대상 전체다.
  - **한 함수**: 카메라가 화면에 무엇을 보이는지(반폭·반높이·스냅한 뷰)는 `ComputeCameraView2D` 하나가 잰다. 그 전에는 같은 계산이 세 곳에 따로 있었다 -
    그리기(`BuildCamera`), 버튼의 월드 역투영(`Button2DSystem::PixelToLayer`·`LayerToPixel`), 에디터의 레이어 공간 바꾸기(`MakeLayerSpaceCommand`).
    레터박스를 한 곳에만 넣으면 그린 자리와 누르는 자리가 어긋난다(기존 엔진이 두 곳에서 따로 계산해 피킹이 빗나간 것과 같은 모양).
  - 에디터의 캔버스 뷰는 편집 카메라라 이것을 따르지 않는다. 게임 뷰는 게임이 그린 것을 보이므로 따른다.
  - **구현**(2026-09-27, 브랜치 `pixelperfect`): `Framework2DSystem/Rendering/CameraView2D.h`(`IsDrawableCamera2D`·`ApplyCameraArea`·`ComputeCameraView2D`),
    `Canvas/ScreenSpace.h`(`ScreenArea`·`GetScreenArea`·`ComputePixelPerfectArea`, `ComputeScreenExtent`·`ScreenPixelToNormalized` 가 사각형을 씀),
    `Camera2D.pixelsPerUnit`, `Camera2DSystem::SelectCamera` 의 건너뛰기와 수, 렌더 브리지의 뷰포트, `Framework2D::Update` 가 앵커 전에 사각형을 건다.
    에디터: `GetGameCamera2D`·`GetUnusableGameCameraCount`, `GetGameScreenSpace` 가 레터박스를 싣고, 게임 뷰가 "Camera2D 값이 잘못되어 그릴 수 없습니다" 를 말하며,
    인스펙터가 투영이 쓰지 않는 필드(`orthographicSize`·`pixelsPerUnit`) 밑에 한 줄을, PPU 가 다른 스프라이트의 `spriteId` 밑에 경고를 붙인다.
    - 실측: 카메라 하나만 있는 캔버스로 실제 `JBroEditorHost --frames 120` - 고치기 전 `PixelPerfect`·`orthographicSize 0`·`nearPlane 200` 이 모두 0 프레임
      `invalid state`, 고친 뒤 넷(`Orthographic` 포함) 모두 120 프레임 `ready` 이고 잘못된 둘은 경고를 한 번 남긴다.
    - **첫 프레임**: `Framework2D::Update` 는 이번 프레임의 트랜스폼이 돌기 전이라 지난 프레임의 카메라로 사각형을 건다. 캔버스를 연 첫 프레임에는 그 카메라가
      아직 없어 앵커가 대상 전체로 잰다. 그리기는 이번에 뽑힌 카메라로 같은 함수를 다시 불러 첫 프레임부터 레터박스에 그린다 - 첫 프레임의 화면 레이어 앵커
      하나만 한 프레임 어긋날 수 있다(열림).
    - **float 넘침**: 기준 폭 100 을 대상 폭 54 에 줄이면 `100 x (54 / 100)` 이 float 로 `54.0000038` 이라 사각형이 대상을 넘고 가운데 맞춤의 왼쪽이 -1 이 된다.
      렌더러는 대상 밖의 뷰포트를 거절하므로(그러면 다시 프레임 실패다) 사각형을 대상 크기로 자른다. 뮤테이션이 이 검사가 안 재어진다고 알려 준 뒤 찾았다.
    - 검증: `Tests/CameraView2DTests.cpp`(순수 계산 5 묶음), `RendererContractTests` 의 `TestAPixelPerfectCameraLetterboxesSnapsAndPicks`(가짜 장치로 뷰포트·뷰-투영·
      버튼 역투영·화면 레이어 뷰포트)와 `TestAnUndrawableCameraIsSkippedNotFatal`, `EditorApplicationTests` 의 `TestAnUndrawableCameraKeepsTheEditorRunning`
      (실제 에디터가 크기 0·깊이 역전에서 계속 돌고, 레터박스가 게임 화면 기준에 실리고, 레이어를 화면으로 옮길 때 스냅한 뷰로 잰다).
      뮤테이션 `tools/mutations-camera1.txt` 35 개가 모두 각자 겨눈 검사에서 잡혔다(첫 판 생존 3 개 - float 넘침·화면 레이어 뷰포트·에디터 레이어 바꾸기 - 모두
      안 잰 것이라 테스트를 채웠다). 게임 뷰의 까닭 글자와 인스펙터의 안내 줄은 화면 글자라 자동 검사가 닿지 않아 스크린숏(`JBRO_EDITOR_SHOT`)으로만 봤다.
    - 열림: 스프라이트 위치 스냅(움직일 때 계단처럼 보일 수 있어 옵션으로), 첫 프레임의 앵커, 레터박스 띠의 색(지금은 카메라 `clearColor`).

- **D-238. 옛한글 자모 조합은 HarfBuzz 없이 커널이 GSUB 의 `hang` 자모 기능을 직접 읽고, 음절의 뒤 자모는 첫 글리프에 결합 표시처럼 붙는다.**
  (2026-09-27, text-plan §7. 사용자 확인: "직접 읽기 + 폰트 다운로드" - 시험 폰트는 내려받지 않고 설치된 맑은 고딕을 읽게 되었다) Updates: D-200 (2)
  (필요하면 FreeType + HarfBuzz 로 바꾼다 → 옛한글은 GPOS 처럼 직접 읽기), D-216 (8).
  (1) `FontFace::ShapeHangulJamo` 가 `hang` 문자 체계(기본 언어 체계, 없으면 첫 언어 체계)의 `ljmo`·`vjmo`·`tjmo` 조회를 목록 차례로 한 번씩 음절 전체에
  돈다. 읽는 형식은 단일 치환(형식 1·2)·연쇄 문맥 치환 형식 3·확장(7)이고, 조회 번호는 폰트를 열 때 한 번 모은다. (2) `TextLayout` 은 현대 자모만의
  음절(첫소리·가운뎃소리 하나씩과 끝소리 하나까지)을 예전처럼 산술로 합치고, 그 밖(옛 자모가 섞인 음절)만 폰트에 보낸다 - DirectWrite 도 합칠 수 있는
  음절에는 이 기능을 걸지 않는다. 받침 없는 현대 음절 뒤의 옛 끝소리는 음절을 자모로 풀어 한 음절로 모은다. (3) 음절의 첫 글리프는 보통 글자이고 뒤의
  자모는 그 글자에 붙은 결합 표시 항목이다(자리 = 앞 글리프들의 폭 합, DirectWrite 와 같다). 그래서 자모 사이에서 줄이 나뉘지 않고 커닝·금칙은 첫 글리프가
  맡는다. 기능이 없는 폰트는 예전처럼 자모마다 따로 선다. (4) 기대값은 맑은 고딕(설치본, 배포 불가라 저장소에 넣지 않는다)을 DirectWrite 로 모양 잡아
  뽑았다(`Tests/Data/Fonts/DWriteShape.cpp`). 기각: HarfBuzz 들이기(옛한글 하나에 셰이핑 엔진 전체와 FreeType 연결), fontTools 로 기대값 뽑기(이 컴퓨터의
  pip 가 깨져 있고, DirectWrite 가 같은 폰트의 독립된 답을 준다), 시험 폰트 내려받기(맑은 고딕이 이미 있다).
- **D-237. 화면 공간 UI 는 별도 UI 트리가 아니라 캔버스 레이어의 `Space = Screen` 과 `Transform2D.anchor` 이고, 좌표는 기준 해상도의 픽셀이다.**
  (2026-09-27, [ui-plan.md](./ui-plan.md). 사용자 확인: 화면 레이어 + 앵커(기존 엔진과 같은 뼈대), 좌표 단위는 기준 해상도의 픽셀, Space·ScaleMode 는 캔버스의 `Layer`,
  캔버스 뷰는 월드/UI 보기 전환, 범위는 1~3 단계. 처음 D-233 으로 적었으나 물리(D-233·D-234)·오디오(D-235)·에디터 로딩(D-236)이 먼저 들어와 D-237 로 옮겼다 - 커밋 `9bd20dd`·`2ac226f` 의 옛 번호는 이것이다) Updates: D-46(레이어의 값), D-47(`Transform2D` 의 필드), D-214(UI 입력은 `"UI"` 레이어).
  (1) `Layer` 에 `LayerSpace { World, Screen }` 과 `ScreenScaleMode { FixedHeight, FixedWidth, Contain, ConstantPixel }`, 캔버스 파일의 `Space`·`ScaleMode`
  (기본값이면 적지 않는다). `Layer2D` 의 죽은 `Space` 는 지웠다. (2) 화면 레이어의 1 유닛 = 기준 해상도(`ResolutionWidth/Height`)의 1 픽셀, 가운데 원점, y 위.
  보이는 영역은 `ComputeScreenExtent` 하나가 재고 앵커·그리기·역투영이 모두 그것을 부른다(기존 엔진은 둘이 달라 분할 화면에서 어긋났다). (3) 앵커는 화면 레이어
  루트의 부모 행렬이다 - `position` 을 덮지 않는다. 호스트가 `Update` 앞에서 이번 프레임의 대상 크기를 주므로 첫 프레임에도 선다(기존 엔진은 그린 뒤에 알려
  첫 프레임이 0 이었다). (4) 브리지는 월드 뷰 뒤에 화면 뷰를 연다. 화면 레이어는 레이어 차례와 무관하게 월드 위이고 카메라가 없어도 그린다. 화면 레이어의
  스프라이트·글자 크기는 PPU 대신 픽셀이다. 기각: RectTransform 식 UI 트리(오브젝트 계층이 둘이 된다 - 기존 엔진도 거절했다), 앵커 컴포넌트(위치의 출처가 둘),
  유닛 좌표(새 엔진에 프로젝트 PPU 가 없고 UI 는 픽셀로 배치한다).
  (5) 에디터(2 단계): 레이어 메뉴의 화면 레이어 켜기·맞춤 방식은 루트의 자리까지 한 커맨드(`SetLayerSpaceCommand`)이고, 자리는 지난 프레임의 게임 카메라로
  옮겨 게임 화면에서 보이던 곳에 남는다. 캔버스 뷰는 월드/UI 보기를 바꾸고 고른 것의 공간을 따라간다.
  (6) 입력(3 단계): 새 컴포넌트 `Button2D`(갈래 `UI`, 하나만)와 `Button2DSystem`. 버튼 시스템은 입력 체인에 **시스템 핸들러**로 선다
  (`ScriptSystem::AddSystemInputHandler`, `"UI"` 레이어, 같은 순서면 스크립트보다 먼저). 포인터는 첫 손가락, 없으면 마우스 왼쪽이고, 가장 위 버튼은 화면 레이어 →
  레이어 차례 → 스프라이트 `renderOrder` 로 고른다. 버튼 위거나 누르고 있으면 마우스와 터치를 **둘 다** 소비하고(키보드·게임패드는 지나간다), 막지는 않는다.
  꺼진 버튼(`interactable` 거짓)은 누르지 못하지만 포인터는 가져간다. 훅은 `GameScript2D` 의 `OnPointerEnter`·`OnPointerExit`·`OnPointerDown`·`OnPointerUp`·
  `OnClick`(기존 엔진과 같은 다섯, 인자 없음)이고 상태는 `hovered`·`pressed`·`clicked`(한 프레임) 필드로도 읽힌다. `tintSprite` 면 같은 오브젝트 스프라이트의 `tint`
  를 상태 색으로 덮는다. 월드 레이어의 역투영은 그리는 카메라를 고르는 함수(`Camera2DSystem::SelectCamera`) 하나를 같이 쓴다. 스크립트에는 `Screen2DService`
  (`ScreenToLayer`·`LayerToScreen`·`IsPointerOverButton`, 레이어는 오브젝트 핸들로 가리킨다 - 스크립트는 캔버스의 `ScreenScaleMode` 를 모른다)를 낸다.
  2D 서비스·시스템 컨텍스트 ABI 는 5 다. 기각: 버튼이 장치를 직접 폴링하기(기존 엔진 U3 - 게임이 손으로 막아야 했다), `Block`(버튼 위에서 키보드까지 막는다).
- **D-236. 에디터 로딩(4 번)과 상태 표시줄(13 번): 캔버스를 열 때 텍스처·오디오를 워커가 풀고, 캔버스는 곧바로 서며 그림은 로드가 끝난 틱에 붙는다.**
  (2026-09-27) Updates: D-212, D-217, D-219. (처음 코드 주석에 D-227, 문서에 D-231 로 적었으나 강체·오디오·패키지(D-232)·물리(D-233·D-234)·오디오(D-235)가 먼저 가져가 D-236 으로 옮겼다.) 사용자가 4·13 번을 맡기고 10 번(사람이 누르는 취소)은 뺐다 - "에디터에서 로드를 취소할 까닭이 없다".
  - **첫 사용처는 캔버스 열기다.** D-217 의 "프로젝트 열기의 에셋 로드" 는 새 엔진에서는 프로젝트를 연 뒤 **보던 캔버스를 여는 것**이다 - 프로젝트
    열기 자체는 스캔(메타 읽기)과 바인딩뿐이고 무거운 디코드는 캔버스의 해석 패스에서 일어난다. 그래서 보던 캔버스와 에셋 브라우저로 여는 캔버스가
    `LoadCanvasAsync` 로 간다. 스캔은 동기로 둔다 - 레지스트리를 곧바로 쓰고 메타만 읽는다. 동기 `LoadCanvas` 는 시험과 다른 자리를 위해 남는다.
  - **워커로 가는 것은 텍스처와 오디오다.** 스프라이트는 주인 텍스처가 무거운 몫이라 그 텍스처가 대신 간다. 폰트·폰트 패밀리·문자열 표는 파일을
    한 번 읽을 뿐이라 바인딩이 동기로 싣는다. 세 단계다: `AssetSystem::PrepareDecode`(메인: 레코드와 메타, 이미 실렸으면 거짓) →
    `DecodeAssetFile`(어느 스레드든: `ReadWholeFile`·`OpenFileStream` 과 디코더만, 에셋 시스템과 `Log` 를 보지 않고 사유는 `failure` 에 적는다 -
    `Log` 는 메인 전용이다) → `AdoptDecoded`(메인: 풀에 참조 하나로 넣는다. 도는 사이 동기 `Load` 가 먼저 실었으면 두 벌을 만들지 않고 그 핸들에
    참조를 더한다). 동기 `ReadTexture`·`ReadAudio` 도 같은 디코드를 부른다. `ReadWholeFile` 은 어느 스레드에서 불러도 된다고 계약에 적었다.
    오디오 11 단계(D-231)와 합칠 때 `Decompressed` 의 믹서 레이트·모노(`AudioDecodeTarget`)와 스트리밍의 채널 1 을 워커 디코드에도 옮겼다.
    믹서 레이트는 메인이 작업을 만들 때 `AssetDecodeJob::audioSampleRate` 로 떠 간다 - 오디오 시스템을 열고 닫는 메인이 쓰는 값이라 워커가
    읽으면 경쟁이다(오디오 세션의 지적). `TestWorkerLoadShapesClipsLikeTheSyncLoad` 가 워커 로드의 44.1 kHz·모노·채널 평균을 잰다.
  - **패키지(D-232)와 합친 것**: 에셋은 이제 `IAssetSource`(폴더 또는 `.jpak`)로 읽고, 그 `Read`·`Has`·`MakeStreamPath` 는 메인 스레드 전용이다.
    그래서 소스가 `CanReadOnWorkers()`(기본 거짓)로 스스로 말하게 했다 - 폴더 소스(`LooseAssetSource`)만 참이다(플랫폼의 `ReadWholeFile` 하나이고 어느
    스레드든 된다). 패키지는 파일 하나를 열어 두고 자리를 옮겨 읽으므로 거짓이고, 그런 소스와 빌드가 디코드해 둔 텍스처(`CookedTexture`, 복사뿐)는
    `PrepareDecode` 가 거절해 동기 로드로 간다. 작업은 레코드를 **값으로** 든다 - 로드가 도는 동안 메인이 레지스트리를 다시 스캔하면 포인터가 죽는다.
    디스크 스트리밍의 이름(`MakeStreamPath`)은 메인에서 떠 가고 워커는 `OpenStream`(어느 스레드든)만 부른다. `SubmitAssetLoad` 는 플랫폼 대신
    에셋 시스템의 소스를 쓴다.
  - **로드 묶음은 호스트에 둔다**(`SubmitAssetLoad`, `JBroHost/AssetLoad.h`). 호스트는 이미 `JBroTask`·`JBroAsset` 을 둘 다 보므로 새 의존이 없고,
    게임의 캔버스 전환이 서면 그대로 부른다. 파일 하나가 태스크 하나이고(이름은 파일 이름) 병렬 묶음이다. 겹친 아이디·실린 것·워커로 가지 않는 것은
    건너뛰고, 보낼 것이 없어도 빈 묶음을 제출해 다음 `Update` 에서 끝난다. `AssetLoadResult` 가 실은 핸들을 **바인딩한 뒤까지** 잡는다 - 먼저 놓으면
    `CollectUnused` 가 바인딩 전에 내린다. 아이디는 프레임워크의 `CollectCanvasAssetIds` 가 해석 패스와 같은 필드 짝 규칙으로 모은다.
  - **바인딩은 로드가 끝난 틱의 첫머리다**(`PollCanvasLoad`, UI 보다 먼저). 그동안 캔버스와 오브젝트는 서 있고 편집할 수 있다 - 끝날 때 바인딩이 그때의
    캔버스를 푼다. 실패는 경고 알림(`notify.canvas_assets_failed_*`, 수와 첫 사유)이고 누르면 로그 창이 열린다. 성공은 알리지 않는다(D-208).
  - **닫기 규칙**(D-212 의 `[열림]`): 관리자가 묶음을 거두지 않고 **등록한 쪽이 거둔다.** 에디터는 `CloseProject` 첫머리와 다른 캔버스를 읽기 전에
    `CancelCanvasLoad`(취소 표시 → `Wait` → 잡던 참조 놓기, 바인딩하지 않음)를 부른다. 로드 태스크는 파일 하나라 도중에 멈추지 않고, 아직 시작하지
    않은 것만 `Run` 없이 끝난다 - 그래서 닫기는 이미 풀고 있는 파일만큼 기다린다.
  - **상태 표시줄**(13 번): 창 바닥 한 줄(`GetFrameHeight() + 4`)이고 뿌리 도크가 그만큼 줄어든다. 왼쪽에 도는 첫 묶음(스피너·이름·160 px 로딩 바·
    `+N`), 누르면 그 위에 도는 묶음마다 로딩 바와 태스크 목록이 펼쳐지고 묶음이 다 끝나면 접힌다. 오른쪽에 마지막 알림 제목(무게 색), 누르면 로그 창.
    알림 더미는 그 줄 위에 선다(`NotificationStackStyle::bottomInset`). 창의 최소 크기(기본 32)를 풀지 않으면 ImGui 가 띠를 30 px 로 세워 창 아래로
    삐져나갔다(실측: 25 를 달라 해 30).
  - **그리기는 위젯이다**: `Widget::TaskProgress(tasks, id).Bar()/.Circle()/.TaskList()/.Size()`, 셈은 ImGui 없이 `SummarizeTaskGroup`(실패한 하위 작업도
    끝난 수로 센다 - 아니면 실패한 로드가 끝나지 않은 것처럼 보인다), 상태 표시줄 칸은 `TaskStatusItem`·`StatusMessage`·`TaskGroupSection`. 처음에 셸에서
    `ImGui::Text*` 를 직접 불렀다가 위젯 계층 규칙 검사(D-190·D-195)에 걸려 옮겼다. 목록 줄 머리는 기존 엔진처럼 진행 중 스피너·완료 체크, 실패는 ✕,
    취소는 가로줄, 대기는 빈 원이다.
  - **`JBroTask` 를 고쳤다**(재진입): 콜백 안에서 `Update` 가 조용히 무시되어, 그 안에서 기다리는 루프(텍스트의 `WaitForPrewarm`)가 끝나지 않을 수
    있었다. 이제 끝난 태스크를 하나씩 꺼내 부르므로 콜백 안의 `Update`·`Wait` 가 남은 것을 이어서 부르고, 콜백이 던져도 같은 콜백은 다시 불리지
    않으며 남은 것은 다음 `Update` 에서 불린다. 묶음은 콜백 **전에** 세고 한 번의 훑기에서 끝낸다(던져도 묶음이 끝난다). 콜백 안의 `Update` 는 끝난
    묶음을 지우지 않는다 - 바깥에서 부르고 있는 태스크의 묶음일 수 있다. `Shutdown` 은 여전히 콜백 안에서 거절된다.
  - **실측**(실제 `JBroEditorHost`, 4096 px 노이즈 PNG 24 장, 워커 15 개): 상태 표시줄이 `15 / 24` → `18 / 24` 로 오르는 동안 에디터가 계속 그리고,
    오브젝트 자리가 먼저 서고 그림은 끝난 뒤 붙는다. 창이 뜬 뒤 첫 그림까지 캔버스 없음 0.7 초, 있음 0.85~1.8 초였다(다른 세션의 시험 셋이 돌던 기계라
    흔들렸다). 워커 우선순위를 한 칸 낮춘 A/B(보통 1.65·1.14·1.07·0.85 초, 낮춤 1.84·0.92·0.85·0.98 초)는 차이가 없어 **넣지 않았다**.
  - **시험이 드러낸 것**: 도크가 한 줄 줄자 캔버스 뷰 시험 둘이 실패했다 - 둘 다 **창 가운데를 월드 원점으로** 어림해 누르고 있었고(여유가 몇 px 뿐,
    실제 원점은 탭 줄·도구 줄 몫만큼 아래), 고정 150 px 위는 탭 줄에 떨어졌다. `CanvasViewWorldToScreen` 으로 원점과 배율을 묻도록 고쳤다.
    "옆으로 2 유닛" 점은 원점 높이면 고른 것의 기즈모 X 축 위라 위로 1.5 유닛 비켰다. 알림 배치 시험은 바닥 기대값에 상태 표시줄 높이를 더했다.
    다른 세션과 임시 폴더를 함께 써서 흔들리던 컴파일러 시험은 내 실행에 전용 `TEMP` 를 주어 가렸다(제품 결함 아님).
  - 검증: `EditorLoadingTests.cpp`(워커 없는 관리자로 여는 틱에 캔버스가 서고 그림이 없다가 다음 틱에 붙음·로드의 참조를 놓음·다시 열면 보던 캔버스가
    같은 길·망가진 파일은 알림·실패 셈·도는 중에 닫으면 `Canceled`, 그리고 워커 있는 에디터에서 상태 표시줄이 바닥에 붙고 도크가 줄며 셈이 `1/3`→`3/3`,
    누르면 목록이 상태 표시줄 위에 펼쳐지고 끝나면 접힘, 알림 상자가 그 줄을 덮지 않음, 마지막 알림을 누르면 로그), `AssetSystemTests.cpp` 넷(모으기·
    워커 디코드·기본 필터·바인딩과 참조·다시 보내기, 스프라이트와 주인 텍스처는 한 번, 실패 셈과 사유, 동기 로드와 겹침·취소·꺼진 관리자),
    `TaskManagerTests.cpp`(콜백 안의 `Wait` 가 다음 묶음의 콜백까지 부름·그 안에서 정리하지 않음·던지는 콜백은 한 번만). 에셋 시험은 스위트 앞쪽으로
    당겼다. 뮤테이션은 `tools/mutations-editorload1.txt` 38 개(첫 판 33, 오디오와 합친 뒤 워커 오디오 셋, 패키지와 합친 뒤 소스 둘)가 모두
    각자 겨눈 검사에서 잡혔다. 빌드가 디코드해 둔 텍스처를 거르는 갈래는 폴더 소스에 그런 텍스처가 없어 재지 못한다(콜백 안의 `Update` 거절은 무한 대기로,
    콜백 안의 정리는 부르고 있는 태스크의 묶음을 지워 프로세스가 죽는 것으로 잡힌다). 전체 솔루션(Debug·Debug_Game2D) 빌드와 전체 시험 통과.
  - **남은 것**: 게임 쪽은 스크립트가 캔버스를 바꾸는 API 가 없어 비동기 로드를 부를 자리가 아직 없다. 텍스트 미리 채우기 묶음 이름이 키가 아니다
    (`"Prewarm a font"`) - 키 검사가 선언한 키를 에디터 코드에서 불러야 한다고 요구해 엔진 쪽 키를 둘 자리가 없다. `.Circle()` 은 아직 쓰는 곳이
    없다. 무거운 몫이 스캔으로 옮겨 가는 프로젝트(메타 없는 파일 수천 개)는 여전히 메인에서 멈춘다.

- **D-235. 오디오 12 단계: 가상 보이스 - 넘친 루프는 자리를 쥔 채 멈추고 위치만 세다가, 순위에 들면 센 자리에서 잇는다.**
  (2026-09-27, [audio-plan.md](./audio-plan.md) §3-12, 사용자가 권고대로 진행하라고 했다: 루프만, 디스크 스트리밍 제외) Updates: D-197 의
  "보이스 64, 다 차면 훔친다". (D-233·D-234 는 브랜치 `time` 이 먼저 잡아 건너뛴다.)
  정한 것: (1) **소리 표와 보이스 표를 나누지 않는다.** devil 이 처음 설계(논리 소리 표 + 실제 64 칸)를 뒤집었다: 멈춘 `ma_sound` 는 노드
  그래프가 읽자마자 0 프레임으로 돌아와(`miniaudio.h` 의 `ma_node_read_pcm_frames`, 상태가 started 가 아니면 곧 돌아온다) 섞는 비용이
  없으므로, 가상은 "자리에서 떼기" 가 아니라 "자리를 쥔 채 멈추기" 면 된다. 핸들·디코더·필터 노드가 그대로이고 되살릴 때 다시 만들지
  않는다(만들기는 고정 할당기를 쓰고 실패할 수 있다). 대가는 멈춘 자리의 메모리다 - PCM 은 거의 없고 압축 클립은 디코더 상태다.
  (2) `AudioMixerDesc::maxAudibleVoices` 가 실제로 섞는 수다(0 이면 끄고 `maxVoices` 와 같다). 호스트는 `audioMaxVoices`(64)를 섞는 수로,
  그 네 배(256)를 자리 수로 둔다. (3) 가상이 되는 것은 재생 중인 루프이고 디스크 스트리밍이 아닌 것뿐이다. 한 번짜리는 짧아 되살릴 일이
  드물고, 디스크 스트리밍은 되살릴 때 파일을 다시 옮겨야 한다. (4) `Update` 가 프레임마다 루프에 자리를 나눠 준다: 한 번짜리·스트리밍이 쓰고
  남은 자리를 우선순위 → 들리는 크기 → 먼저 시작한 순으로 준다. 들리는 크기는 음량 × 트림 × 버스 이득 × 거리 감쇠(D-231 의 공식)다 -
  전에는 훔칠 때의 들리는 크기에 거리가 없었다(`Audibility`). -60 dB 밑은 자리가 남아도 가상이다. (5) 가상이 될 때 지금 위치를 적고 20 ms 에
  줄여 멈춘다. 위치는 적은 위치 + 흐른 믹서 시간 × 피치 × (클립 레이트 / 믹서 레이트)이고 길이로 감는다. 되살릴 때 그 자리로 옮기고(예약
  이동, 스레드 안전) 20 ms 페이드인으로 튼다. 도플러의 피치 변화는 세지 않는다 - 환경음 루프에는 차이가 들리지 않는다. (6) 한 번 바뀐 것은
  `AudioVirtualDwellSeconds`(0.25 초) 동안 그대로다 - 경계의 소리가 떨지 않게. 그동안 자리를 쥔 루프는 자리 수에서 뺀다. (7) 섞는 수가 찼을 때
  루프가 오면 가상으로 시작하고, 한 번짜리가 오면 가장 약한 실제 루프를 가상으로 돌리며(머무는 시간을 보지 않는다), 그런 루프가 없으면
  실제로 섞는 보이스 가운데서 훔친다. 자리가 모자라 훔칠 때는 가상 보이스가 들리는 크기 0 이라 먼저다. (8) 가상인 동안의 멈춤·다시 틀기·
  옮기기·피치 바꾸기는 센 위치를 굳히거나 옮기고, 루프가 풀리면 곧바로 실제로 돌아와 끝까지 운다. (9) 통계 창이 가상 보이스 수를 안내로 보인다.
  실측: 되살린 위치 0.9027 초(센 값 0.9 초), 전환 120 프레임에 CRT 할당 0 회. 기각: 논리 소리 표(위 (1)), 한 번짜리의 가상화, 도플러를 센 위치에
  넣기, 디스크 스트리밍의 가상화.

- **D-234. 빠른 몸은 이어지는 판정(CCD)으로 정적인 도형을 뚫지 않고, 큰 장면의 접촉 풀이는 색으로 나눠 워커에서 풀며, 질의는 경계로 먼저 거른다.**
  (2026-09-27, physics-plan §4 의 9-4. 사용자 확인: "추천순 제안한거 전부") Updates: D-223.
  (1) **CCD**: 한 서브스텝에 자기 가장 얇은 두께의 절반보다 멀리 가는 동적 몸은 그 서브스텝의 출발 자리에서 끝 자리까지 도형을 밀어(끝 각도,
  돌지 않는다고 본다) 정적·키네마틱 도형(체인 포함, 한 방향·트리거 제외)의 첫 닿는 자리 LinearSlop 앞에 세운다. 출발부터 닿아 있던 도형은
  멈추는 까닭이 되지 않는다 - 바닥을 빠르게 미끄러지는 몸이 서지 않는다. 컴포넌트 설정은 없다(늘 켜져 있다). 동적 몸끼리는 보지 않는다.
  (2) **솔버 병렬**: 풀 접촉이 512 이상이면 움직이는 몸을 함께 쓰지 않는 접촉끼리 색(64 색, 넘치면 한 스레드)으로 묶고, 따뜻한 시작·속도·반발·
  위치 반복에서 색 하나를 물리 전용 워커(D-223)로 나눈다. 솔버는 정적·키네마틱 몸에 쓰지 않는다. 512 보다 적으면 열쇠 순서 그대로 한 스레드다 -
  색 순서는 쌓인 더미의 수렴이 느리다(10 층 더미가 5 초 안에 잠들지 못하고 옆으로 밀렸다). 색칠 여부는 워커 수가 아니라 접촉 수로 정하므로
  결과는 워커 수와 관계없이 같다(D-223 의 약속). 조인트는 한 스레드다. (3) **질의 경계 거르기**: 질의마다 닿을 수 있는 월드 축 정렬 상자(반직선·
  스윕은 민 자리, 겹침은 그 모양)를 주고, 콜라이더는 도형을 굽기 전에 크기·반지름·포인트로 어림한 원이 그 상자와 겹칠 때만 조각을 본다.
- **D-233. 2D 물리에 이어짐 훅(Stay)·한 방향 발판·레이어 이름과 충돌 표·거리와 경첩 조인트를 두고, 조인트의 상대는 새 오브젝트 참조 필드로 가리킨다.**
  (2026-09-27, physics-plan §4 의 9-3. 사용자 확인: "추천순 제안한거 전부", 조인트의 상대는 "오브젝트 참조 필드를 새로 둠") Updates: D-199, D-207, D-28.
  (1) **Stay**: 커널은 지난 Step 에도 이번에도 닿은 쌍을 `GetStayEvents` 로 내고(점·법선은 이번 것), 두 몸이 모두 멈췄거나 잠들었으면 싣지
  않는다. 스크립트는 고정 스텝마다 `OnCollisionStay`·`OnTriggerStay` 를 받는다 - 시작한 스텝은 Enter 만이다. 가상 함수 표가 바뀌어
  `Framework2DServiceContextAbiVersion` 이 4 다. (2) **한 방향**: `Collider2D::oneWay`. 접촉이 시작될 때 발판에서 상대로 향하는 법선이 몸의
  로컬 위(+y)와 60° 안이면 막고, 아니면 그 접촉이 끝날 때까지 흘려보낸다(같은 열쇠의 접촉이 판정을 물려받는다). 흘려보내는 접촉은 풀지 않고
  닿은 것도 아니며(훅이 없다) 몸을 깨우지 않는다. (3) **레이어**: `Collider2D::layer`·`mask` 는 `PhysicsLayerMask`(메모리와 파일은 옛 정수 그대로)다.
  `.jproject` 의 `PhysicsLayers`(비트 i 의 이름, 가운데 빈 칸은 `""`)와 `PhysicsIgnoredLayerPairs`(`- 0 3`)가 이름과 충돌 표이고, 둘 다 비면
  적지 않는다. 두 도형은 마스크가 맞고, 한쪽 비트 i 와 다른 쪽 비트 j 가운데 떼어 두지 않은 쌍이 하나라도 있을 때 만난다. 에디터와 게임
  호스트가 표를 프레임워크에 넘긴다. 인스펙터는 레이어 이름으로 고르고, 프로젝트 설정의 물리 절이 이름 32 칸과 삼각형 충돌 표를 편다.
  (4) **조인트**: 새 컴포넌트 `DistanceJoint2D`(단단함·밧줄 `maxDistanceOnly`·용수철 `frequency`/`dampingRatio`, `autoDistance`)와
  `HingeJoint2D`(한계·모터, `autoConnectedAnchor`). 상대(`connectedObject`)가 비면 상대 앵커는 월드의 점이다. 커널은 서브스텝 안에서 조인트를
  접촉보다 먼저 풀고 위치를 먼저 맞추며, 축 고정(D-227)을 지킨다. 조인트로 이은 몸은 한 섬이고, `collideConnected` 가 거짓이면 두 몸의
  도형은 서로 부딪히지 않는다. 경첩의 각도·한계·모터는 "이 오브젝트가 상대에 대해" 의 반시계 양수 도(°)이고, 한계는 처음 이어질 때의
  상대 각을 0 으로 잰다. 몸을 지우면 그 조인트도 사라지고, 성질이 바뀌면 제자리에서 바뀐다. (5) **오브젝트 참조 필드**: `GameObjectHandle` 이
  리플렉션 잎사귀(`JBro.GameObjectHandle`)다. 캔버스 파일에는 오브젝트의 파일 안 번호로 적고(오브젝트 번호는 실행마다 다르다), 읽을 때는
  오브젝트를 모두 만든 뒤 컴포넌트를 읽어 뒤의 오브젝트도 가리킬 수 있다. 되돌리기·클립보드·스냅숏의 글자는 이번 실행의 번호(`@123`)다.
  그 문맥은 호스트와 스크립트 DLL 이 함께 보는 `InstanceRegistry` 에 선다. 지운 오브젝트를 되돌리면 옛 번호로 다시 만들어 그것을 가리키던
  참조가 이어지고, 붙여넣은 나무 안을 가리키던 참조는 붙여넣은 사본으로 옮긴다(나무 밖은 그대로). 인스펙터는 캔버스의 오브젝트 목록에서 고르거나
  하이어라키의 줄을 끌어 놓는다. 캔버스 뷰는 조인트의 앵커와 상대 앵커를 선과 원으로 그린다.
- **D-232. 게임 빌드는 참조를 따라 모은 에셋을 한 패키지 `.jpak` 로 굽고, 패키지로 여는 프로젝트는 에셋 폴더 대신 그 패키지에서 바이트를 받는다.**
  (2026-09-26~27, [package-plan.md](./package-plan.md). 사용자 확인: 포함 집합은 참조를 따라간다, 만드는 곳은 엔진 모듈 + 에디터 메뉴, 그림은 푼 픽셀·폰트는
  (처음에 D-227 로 적었으나 main 에 물리의 D-227~D-231 이 먼저 들어와 D-232 로 옮겼다. 커밋 `8d676e7`~`d0d4d9e` 의 메시지·주석의 옛 번호는 이것이다.)
  원본 + 아틀라스, 보호는 "원본을 보호하기 위함 - 된다면 상관없다") Updates: D-112(패키지 읽기도 플랫폼 스트림), D-200(5 단계의 "`.jpak` 에 미리 뜬 아틀라스"),
  D-223(물리 워커 수는 빌드 때 정한다).
  (1) 형식: 64 바이트 머리 → 16 바이트 정렬 블롭 → 끝의 색인. 한 에셋에 블롭이 여럿(`Record`·`Meta`·`Source`·`CookedTexture`·`FontAtlas`)이고 색인은
  (id, kind) 차례다. 해시는 평문의 64 비트 FNV-1a, 난독화는 파일 안의 자리로 정해지는 열쇠 흐름(splitmix64)이라 창 스트림이 어디서든 읽는다. 키는 빌드마다
  `Uuid::Generate` 로 뽑는다. **완전한 보호는 아니다** - 키가 게임과 함께 가므로 일반 도구로 열리지 않게 할 뿐이다(사용자가 이 한계로 받아들였다).
  (2) 모듈: 새 Tier E `JBroPackage`(쓰기·읽기·`PackageAssetSource`·쿡·참조 따라가기). `JBroAsset` 에 `IAssetSource` 를 두어 에셋 시스템이 바이트의 출처를 모르게 했다.
  (3) 엔진: `.jproject` 의 `AssetPackage` 가 있으면 스캔 대신 패키지 색인으로 레지스트리를 채우고, 디스크 스트리밍 오디오는 `jpak:<아이디>` 로 패키지의 창
  스트림을 연다. 패키지를 열지 못하면 프로젝트를 열지 않는다. (4) 게임 빌드(`JBroHost::BuildGame`, 에디터 파일 메뉴 "게임 빌드"): 시작·빌드 캔버스·프로젝트 폰트·
  모든 문자열 표에서 메타와 캔버스 원문의 32 자리 아이디를 따라가고(이름 아이디 = 빌트인은 건너뛴다), `<OutputDirectory>/<ProductName>/` 에 게임 호스트 사본·
  스크립트 DLL·프로젝트 사본(`AssetPackage`, 에셋 폴더 기준 캔버스 경로, 물리 워커 수)·`Content/game.jpak` 을 낸다. 게임 호스트는 인자 없이 띄우면 옆의
  `.jproject` 를 연다. (5) 미리 뜬 아틀라스: `GlyphAtlas::Bake`/`Restore`(알파 한 채널·칸 표·선반 자리)와 표지(원본 해시·벌·크기·퍼짐). 빌드가 미리 뜨기가
  켜진 폰트마다 떠 싸고, `TextLibrary` 는 표지가 맞으면 태스크 없이 되살린다(퇴출 뒤 다시 채울 때도). (6) 함께 고친 것: 프로젝트 파일의 빈 값이 `Key: ` 로 적혀
  기본값이 되살던 결함 - `""` 로 적는다. 기각: 파일마다 따로 두기(패키지 없이 원본 폴더를 복사 - 원본 보호가 안 된다), 캔버스의 컴포넌트 필드를 리플렉션으로
  걷기(새 에셋 필드마다 따라 고쳐야 한다 - 글자의 아이디를 읽는다), 고정 키(기존 엔진 - 도구 하나로 풀렸다).
- **D-231. 오디오 11 단계: 싸게 울리기 - 클립의 동시 수와 쿨다운, 들리지 않는 시작 거르기, 임포트 때 믹서의 레이트와 모노로 풀기.**
  (2026-09-27, [audio-plan.md](./audio-plan.md) §3-11, 사용자가 고른 "1~3") Updates: D-197·D-198 의 "임포트 옵션은 파일의 속성만".
  정한 것: (1) **동시 수·쿨다운은 에셋(`Audio.ImportOptions` 의 `maxInstances`·`cooldown`)에 둔다.** 같은 소리가 여럿 울릴 때의 규칙이라
  한 클립을 나눠 쓰는 여러 컴포넌트는 말할 수 없다 - 트림(D-205)과 같은 자리다. 믹서에는 `AudioClipDesc::maxInstances`·`cooldownSeconds`
  로 건너간다. (2) 동시 수가 찼으면 새 재생보다 우선순위가 높지 않은 인스턴스 가운데 가장 오래된 것을 20 ms 에 줄여 끄고 새것을 튼다
  (연타는 새 소리가 들려야 한다). 줄여 끄는 중인 것은 세지 않는다. 바꿀 것이 없으면 새것을 버린다. (3) 쿨다운의 시계는 믹서가 섞은
  시간(`ma_engine` 의 PCM 프레임)이다 - 들리는 것과 같은 시계이고 시험에서 결정적이다. 장치가 멈춘 동안에는 시계도 멈춘다.
  (4) **들리지 않는 시작 거르기**: 공간화한 한 번짜리 소리(루프 아님, 감쇠 `None` 아님)가 시작 자리에서 음량 × 트림 × 거리 감쇠 <
  -60 dB 면 보이스를 잡지 않는다. 감쇠는 miniaudio 의 `ma_attenuation_*` 를 그대로 따른다 - **역·지수 감쇠는 최대 거리 밖에서도 최대
  거리의 값**이라(기본 1..50 m 의 역감쇠는 1/50) "최대 거리 밖이면 버린다" 로 짜면 들리던 소리가 사라진다. 원뿔은 더 줄일 뿐이라 보지 않는다.
  버스 음량·음소거는 보지 않는다(풀리면 들려야 할 한 번짜리를 미리 버리지 않는다). 걸러진 재생은 아무것도 훔치지 않고 쿨다운을
  시작하지 않는다. 루프는 가까이 올 수 있으므로 거르지 않는다 - 그것은 가상 보이스의 일이다(열림). (5) **임포트의 레이트와 모노**:
  오디오 시스템이 `AssetSystem::SetAudioDecodeSampleRate` 로 믹서의 레이트를 걸고, `Decompressed` 는 그 레이트로 푼다(선형 리샘플,
  저역 통과 필터 차수 최대 - 한 번만 푸는 자리다). 닫으면 0(파일 그대로)으로 되돌린다. 이미 로드된 자료는 바꾸지 않는다. `Streaming`·
  `StreamFromDisk` 는 파일의 레이트로 둔다 - 재생 때 풀면서 리샘플하는 것은 믹서가 하는 것과 비용이 같다. `mono` 는 세 방식 모두 채널
  평균이다: 미리 푸는 것은 디코더가, 압축한 채 두는 것은 보이스의 디코더가 클립의 채널(1)로 열고, 디스크 스트리밍은 스트리머가 연
  디코더에 `AudioFileDecoder::SetMono` 를 건다(클립의 채널 1 이 그 신호다). (6) 통계 창은 건너뛴 재생(`voicesCulled`·`voicesThrottled`·
  `voicesReplaced`)을 경고가 아닌 안내로 보인다. 실측: 믹서와 같은 레이트의 PCM 보이스 32 개 4 초가 228 ms, 44.1 kHz 는 385 ms(1.7 배,
  디버그 빌드) - 리샘플이 보이스 비용의 가장 큰 몫이다. 기각: 모노를 공간화 소스에서 자동으로(클립은 누가 공간화할지 모른다),
  압축·스트리밍 클립의 레이트 맞추기(위 (5)), 거르기에 버스 음량 넣기(위 (4)).

- **D-230. 에디터 설정은 `설정` 메뉴 아래 따로 선 창이고, 단축키는 조합 칸을 누른 뒤 누른 키로 바꾸며 검색으로 거른다.** (2026-09-27) Updates: D-228.
  (D-229 는 물리가 먼저 잡아 건너뛴다.) 사용자가 정했다: 설정 메뉴 아래 "에디터 설정" 을 따로 두고, 단축키 칸을 누르면 편집 화면이 나오고, 검색을 지원한다.
  - **자리**: `EditorSettingsPanel`(안정된 이름 `EditorSettings`), 처음에는 닫혀 있고 `설정` → `에디터 설정` 으로 연다. 왼쪽이 항목 목록(지금은 `단축키` 하나 -
    환경설정의 다른 항목이 서면 여기에 더한다), 오른쪽이 그 화면이다. 프로젝트 설정과 나눈 까닭: 이것은 이 사람의 에디터에 대한 것이라 사용자별 파일(D-228)에 남는다.
  - **단축키 화면**: 무리별로 줄마다 이름·첫째·둘째 조합 단추·기본값 단추·겹침 표시. 조합 단추를 누르면 `키를 누르세요` 가 되고 다음에 누른 키(조합키 포함)가
    그 조합이 된다. 조합키 없는 Esc 는 취소, `비우기` 는 그 자리를 비운다. **잡는 동안 관리자를 멈춘다**(`SetSuspended`) - 새 조합으로 누른 Ctrl+S 가 저장하면
    안 된다. 창을 닫으면 잡기가 풀린다. `모두 기본값으로` 는 확인 팝업을 거친다. 겹침은 `!` 로 표시하고 상대 이름을 툴팁으로(`Clash` 는 오류 색, `Shadows` 는 경고 색).
  - **검색**: `MatchesSearch` - 번역된 이름·무리 이름·저장 이름·지금 두 조합의 글자. 영문만 대소문자를 접는다. 걸린 줄이 없는 무리는 제목도 그리지 않는다.
  - **실측에서 나온 것**: (1) 조합 단추 폭을 고정했더니 좁은 도크(510 px)에서 기본값 단추가 창 밖으로 밀렸다 - 이름 칸과 조합 칸이 창 폭을 따라 줄어든다.
    (2) 검색 칸에 음수 폭을 주었더니 1 픽셀이 되었다 - `SearchBox` 는 음수를 "남은 폭 빼기" 로 읽지 않는다. (3) 테스트의 훑기 도우미가 지난 프레임의 hover 로
    물러나(`GetHoveredID`) 두 번째 클릭이 빗나갔다 - 훑기 전에 마우스를 치운다. (4) 줄을 표(`FormLayout`)로 두면 단추 Id 가 표에 묶여 이름으로 가리킬 수 없어
    이름 칸을 고정 폭으로 두고 단추를 잇는다(`창 → 저장 이름 → ###slot0`).
  - 검증: 관리자 단위 테스트 2 개(검색·멈춤)와 실제 에디터 테스트 1 개(잡기·잡는 동안 저장 안 됨·Esc·두 번째 잡기·창을 닫으면 풀림·기본값·모두 기본값으로의
    그만두기와 확인·검색이 줄을 줄임). 뮤테이션 `tools/mutations-settings1.txt` 15 개가 모두 겨눈 검사에서 잡혔다(첫 판 3 개 생존 → 테스트 보강).
    전체 솔루션 빌드 통과. 전체 테스트는 컴파일러 명령줄 테스트 하나에서 실패했는데 그때 다른 세션 셋(task·physics·text)의 `JBroTests.exe` 가 함께 돌고 있었고,
    그 묶음만 세 번 돌려 모두 통과했다(D-228 에 적은 동시 실행 간섭과 같은 모양).

- **D-229. 체인 콜라이더는 이웃 꼭짓점(유령)을 아는 두 점 선분들이고, 몸은 섬 단위로 잠든다.**
  (2026-09-27, physics-plan §4 의 9-2. 사용자 확인: "추천순 제안한거 전부" - 기존 엔진에 없던 것) Updates: D-199.
  (1) `Collider2D` 에 `ColliderShape2D::Chain` 과 `loop` 를 둔다. 점은 폴리곤과 같은 `points` 이고, 비었으면 `size.x` 폭의 평평한 선이다. 커널은
  `World::CreateChainShape`·`SetChainGeometry` 로 선분마다 앞·뒤 이웃 점을 가진 `ChainSegment` 를 만든다. 체인끼리는 부딪히지 않는다. 체인은
  양면이고, 상대가 선분의 어느 쪽인지는 상대의 중심으로 정한다. (2) **이음매의 유령 충돌**: 이웃이 평평하거나 오목한 꼭짓점의 모서리 법선은 선분의
  면 법선으로 바꾸고(다각형은 입사면을 선분 범위로 자르고, 원은 중심이 범위 밖이면 버린다), 볼록한 꼭짓점은 한 선분만 맡는다 - 이웃도 볼록하게 보면
  그 꼭짓점을 끝(p2)으로 가진 선분이, 이웃이 오목하게 보면(상대가 다른 쪽에 있다) 볼록하게 보는 선분이 맡는다. 맡은 선분은 상대의 법선을 그대로
  받는다(판자 면이 모서리에 기대면 면보다 기운 그 면 법선이 맞다). 내 면과 이웃의 바깥 법선을 모두 등지면 면으로 민다. 이웃이 없는 끝은 진짜 모서리다.
  (3) **수면**: 느린 몸(선속도 0.05 m/s, 각속도 2°/s 아래)이 0.5 초 이어지면, 정적이지 않은 몸끼리 닿은 섬 전체가 함께 잠든다(섬에서 가장 짧은 시간이
  기준). 잠든 몸은 적분·풀기에서 빠진다. 깨우는 것: 힘·충격량·속도·위치·성질 바꾸기, 깬 몸이 닿기(풀기 전에 깨운다), 새로 생기거나 사라진 접촉,
  중력 바꾸기. `WorldSettings::enableSleep`·`timeToSleep`·허용치와 `BodyDef::canSleep`, `Rigidbody2D::canSleep`·`WakeUp`·`IsSleeping` 이 있다.
  (4) 에디터의 폴리곤 포인트 편집이 체인도 편집한다. 열린 체인은 닫는 변을 그리지 않고 점 둘까지 지울 수 있다.
- **D-228. 에디터 단축키는 관리자 하나가 이름으로 들고, 전역과 패널 범위로 나뉘며, 포커스를 가진 패널이 먼저 돌고 같은 조합의 전역을 막는다.** (2026-09-27)
  (D-227 은 `physics2d-more` 브랜치가 먼저 잡아 건너뛴다.) Updates: D-132.
  사용자가 정했다: 에디터별로 단축키를 등록하고, 도움말과 전체 키매핑 설정이 한 표에서 나오고, 전역과 포커스 단축키가 겹치면 막을지 볼 수 있어야 한다.
  포커스 단위는 **패널 창 하나**(도킹된 창과 그 안의 팝업 포함), 겹치면 **포커스가 이기고 전역을 막는다**, 저장은 **사용자별**. 설정 화면은 사용자가
  에디터를 켜고 안내한다.
  - **나눔**: `EditorShortcutManager`(에디터 모듈)가 이름 → 조합 매핑·범위·사용자 조합을 든다. 할 일은 `IEditorShortcutHandler`(가상 함수,
    `CanExecute`·`WhyBlocked`·`Execute`). 기존 아홉(`EditorShortcut` 열거)은 `EditorShortcuts::RegisterBuiltins` 가 `editor.*` 이름으로 올리고 메뉴는
    그대로 열거로 가리킨다(`Describe(editor, id)` 가 지금 조합을 준다). 게임 입력(`InputService`)과 별개다.
  - **규칙**: 이름은 저장 키라 바꾸지 않는다. 등록은 빈 이름·겹친 이름·할 일 없음을 거절한다. 조합키는 정확히 견준다(Ctrl·Shift·Alt, Super 가 눌려
    있으면 아무것도 아니다). 범위마다 한 프레임에 하나. 패널 것이 **실행되면** 같은 조합의 전역 것은 그 프레임에 돌지 않는다(`blocksGlobal`, 끌 수 있다) -
    지금 못 하는 패널 것은 막지 않고 전역에게 넘긴다. 타자 중에는 `whileTyping`(저장만), 게임이 키를 받는 동안에는 `duringGame`(재생 제어만)만 돈다.
    포커스는 지난 프레임에 그린 패널의 `IsFocused` 이고 패널을 그리기 전에 처리한다. 매 프레임 글자를 복사하거나 견주지 않는다(눌린 조합이 있을 때만).
  - **사용자 조합**: 이름으로 든다. 기본값으로 돌아오면 지운다. 등록이 풀려도 남는다(외부 에디터가 다시 붙으면 그대로). 글자는 `Ctrl+Shift+Z` 모양이고
    키 이름은 ImGui 의 것(Space → `Space`), 모르는 키가 섞인 줄은 통째로 버린다. 겹침은 `Clash`(같은 범위)와 `Shadows`(막는 패널 것이 전역을 가림)로
    나눠 목록을 준다 - 서로 다른 두 패널은 부딪히지 않는다.
  - **파일**: `%LOCALAPPDATA%/JBroEngine/Editor/EditorPreferences.yaml`. 바뀐 틱이 끝날 때(프레임 밖) 쓴다. 에디터 호스트만 켠다 - 테스트가 사람의
    설정을 읽거나 덮으면 안 된다. **읽지 못한 파일(YAML 이 아니거나 모양이 틀림)은 덮어쓰지 않는다** - `Shortcuts: [...` 는 YAML 로는 한 줄 글자로
    읽혀서 처음에 덮어썼다(테스트가 잡았다).
  - **옮긴 것**: 캔버스 뷰의 W/E/R 은 기즈모 위젯이 `ImGui::IsKeyPressed` 로 읽던 것을 `canvas_view.gizmo_*` 패널 범위 등록으로 옮겼다. **달라진 점**:
    전에는 포커스가 없어도 마우스를 올리면 먹었는데 이제는 포커스가 있어야 먹는다. 패널은 `OnDestroy` 에서 등록을 푼다.
  - **실측에서 나온 것**: (1) 관리자 헤더가 `imgui.h` 를 끌어와 에디터 호스트 빌드가 깨졌다 - `EditorApplication.h` 는 이름만 알고 `OwnerPtr` 로 든다.
    (2) UI 를 껐다 켤 때 새 캔버스 뷰가 옛 패널 주소에 서서, 등록을 풀지 않는 변이가 "키가 닿는다" 검사에서 살아남았다 - 등록 핸들 자체를 잰다.
    (3) 기존 아홉에는 "타자 중 Ctrl+Z 는 씬을 되돌리지 않는다"·"타자 중에도 Ctrl+S 는 저장" 테스트가 없었다 - 채웠다.
  - 검증: `EditorShortcutTests.cpp` 13 개(등록 거절·재매핑과 되돌리기·등록 풀림 뒤 남음·저장 왕복·못 읽는 줄·글자 왕복·겹침 종류·전역과 조합키·포커스
    우선과 막기·막지 않음·못 하는 패널 것의 넘김·타자와 게임 입력·키 잡기), `EditorApplicationTests.cpp` 3 개(설정 저장·다시 읽기·깨진 파일 보존·
    경로 없으면 안 씀 / 포커스에 따른 W·E·R·바꾼 키·UI 재시작 / 타자 중의 Ctrl+Z·Ctrl+S). 뮤테이션 `tools/mutations-shortcut1.txt` 40 개가 모두 겨눈
    검사에서 잡혔다(첫 판 6 개 생존 → 테스트 보강). 전체 솔루션 빌드 통과. **전체 테스트는 세 번 돌려 세 번 다 다른 에디터 마우스 테스트 하나씩에서
    실패했다**(기즈모 끌기·스프라이트 뷰어) - 그때마다 다른 세션의 `JBroTests.exe`(텍스트 워크트리)가 같은 `%TEMP%` 탐침 폴더를 쓰며 돌고 있었고,
    실패한 둘은 따로 세 번씩 돌려 모두 통과했다. 동시 실행 간섭으로 보았지만 조용할 때 전체를 한 번 더 도는 것이 남았다.

- **D-227. `Rigidbody2D` 에 힘·충격량·토크 API, 축 고정, 각 감쇠를 두고, 몸의 성질은 제자리에서 바꾼다.**
  (2026-09-27, physics-plan §4 의 9-1. 사용자 확인: "추천순 제안한거 전부" - 기존 엔진 `Rigidbody2D` 의 `Force`·`Torque`·`FreezePositionX/Y`·
  `AngularDamping` 이식) Updates: D-199.
  (1) `AddForce`·`AddForceAtPosition`·`AddTorque`·`AddImpulse`·`AddImpulseAtPosition`·`AddAngularImpulse` 은 컴포넌트 안의 한 스텝짜리 기록
  (`PendingForces2D`, 저장하지 않고 인스펙터에 없다)에 쌓고, 물리가 고정 스텝마다 `TakePendingForces` 로 가져간다. 힘·토크는 그 스텝 한 번 동안,
  충격량은 그 스텝이 시작할 때 먹는다. 위치를 준 것은 월드 원점에 대한 모멘트로 모아 두었다가 그 스텝의 질량 중심으로 토크를 푼다 - 컴포넌트는
  질량 중심을 모른다. 월드 좌표다. Dynamic 이 아니면 버린다. (2) `freezePositionX/Y`: 커널은 축마다의 역질량을 두고 중력·힘·접촉 임펄스·위치
  보정·유효 질량이 모두 그것을 쓴다 - 고정한 축으로는 무엇으로도 움직이지 않는다. `fixedRotation` 은 그대로다. (3) `angularDamping` 을 커널에
  넘긴다. (4) 질량·중력 배율·감쇠·고정이 바뀌면 `World::SetBodyProperties` 로 제자리에서 바꾼다 - 전에는 바디를 다시 만들어 닿아 있던 쌍이 끝나고
  다시 시작했다. 종류(Static·Kinematic·Dynamic)가 바뀔 때만 다시 만든다.
- **D-226. 게임 로컬라이징은 로케일마다 문자열 표 에셋(`.jstrings`)이고, 텍스트의 `textKey` 가 표의 글자를 보이며, 조회는 새 Tier S 모듈 `JBroLocalizationTypes` 를 거친다.**
  (2026-09-26, text-plan §5 의 8 단계. 사용자 확인: "로케일마다 파일", "textKey 필드, 없으면 키를 보임", "공용 LocalizationService", "프로젝트 로케일 설정 + 미리보기 전환")
  Updates: D-200 (5 단계의 "남긴 것"), D-218(세이브 모듈의 모양을 따른다), D-224.
  (1) 에셋: `.jstrings` 는 `StringTable` 이다. 본문은 최상위 맵의 `키: 값`(스칼라만, 맵 값은 건너뛴다)이고 **로케일은 `.jmeta` 의 `StringTable` 블록**
  (`StringTableOptions::locale`)이다 - 폰트 패밀리의 칸과 같은 까닭으로 에셋 옵션을 고치는 기존 길을 쓴다. (2) 모듈: `JBroLocalizationTypes`(Tier S) 에
  `System::ILocalization`(로케일 읽기·바꾸기, 키 조회는 포인터·길이로 호스트 메모리를 돌려준다, 판번호)·`Service::LocalizationService`(`SetLocale`·`GetLocale`·
  `GetText`·`TryGetText`·`GetRevision`)·두 컨텍스트와 D-37 블록이 있다. 세이브(D-218)와 같은 모양이다. 구현 `GameLocalization` 은 `JBroHost` 이고 엔진이 소유하며
  두 차원이 같은 것을 쓴다. (3) 호스트는 **모든 로케일의 표를 든다**. 로케일 바꾸기는 판번호만 올리고 에셋을 싣지 않는다 - 스크립트가 프레임 안에서
  바꿔도 로드가 프레임 경로에 들지 않는다. 표를 모으는 것은 레지스트리의 판번호가 바뀐 프레임뿐이고(틱 첫머리의 `Refresh`), 들고 있는 표가 재로드되면
  판번호가 오른다. 같은 로케일의 표가 여럿이면 레지스트리 차례로 먼저 찾는 것이 이긴다. (4) 컴포넌트: `Text2D`·`Text3D` 에 `textKey`(TextId) 를 더했다
  (22·19 필드). 비어 있지 않으면 `text` 대신 지금 로케일 → 폴백 로케일 → **키 그대로**다. `TextBlock` 은 키가 있을 때만 로컬라이징 판번호를 다시 레이아웃
  조건에 넣는다 - 키 없는 텍스트는 로케일이 바뀌어도 다시 레이아웃하지 않는다. 스크립트는 `TextServiceBase::SetTextKey` 로 키를 바꾼다. (5) 프로젝트:
  `.jproject` 의 `Locales`·`DefaultLocale`·`FallbackLocale`. 비어 있으면 적지 않고, 설정 창에서 이름을 적지 않은 줄은 저장할 때 빠진다. 프로젝트를 열면
  로케일이 `DefaultLocale`(비면 첫 언어, 그것도 비면 폴백)이다. 설정 저장은 폴백만 곧바로 걸고 지금 로케일은 그대로 둔다. (6) 에디터: 설정 창의 "게임 언어"
  갈래, 캔버스 뷰 도구 줄의 미리 볼 언어 고르기(게임 언어가 있을 때만), 에셋 브라우저의 "새 문자열 표"(기본 언어를 메타에 적는다), 인스펙터의 "문자열 표"
  블록(로케일 칸). `textKey` 칸은 한 줄이다. 재생을 멈추면 게임이 바꾼 로케일을 재생 전으로 되돌린다. 기각: 한 파일에 모든 로케일(표 하나를 여럿이 고치면
  합치기가 어렵다), 컴포넌트가 키를 들지 않고 스크립트가 글자를 넣기(로케일을 바꿀 때마다 모든 텍스트를 스크립트가 다시 써야 한다), 빠진 키를 빈 글자로
  (무엇이 빠졌는지 화면에서 알 수 없다), 지금 로케일의 표만 싣기(프레임 안의 `SetLocale` 이 로드를 부른다).
- **D-225. 폰트 패밀리는 새 에셋 타입 `FontFamily` 이고, 텍스트의 `fontId` 가 폰트 대신 가리킬 수 있으며, 리치 텍스트의 `<b>`·`<i>` 가 face 를 고른다.**
  (2026-09-26, text-plan §5 의 7 단계. 사용자 확인: "패밀리 에셋 + `<b>`·`<i>`", 없는 면은 Regular) Updates: D-200 (6), D-221, D-222.
  (1) `.jfontfamily` 파일이 `FontFamily` 로 등록된다. **네 칸(Regular·Bold·Italic·BoldItalic)은 본문이 아니라 `.jmeta` 의 `FontFamily.ImportOptions`
  블록**(`FontFamilyOptions`, 칸마다 Font 아이디)이다 - 에셋 옵션을 고치는 기존 길(인스펙터 블록·`SetAssetMetaCommand`·제자리 재로드)을 그대로 쓴다.
  본문은 표지 한 줄이다. (2) 패밀리를 로드하면 칸마다 Font 를 참조 수로 잡는다(스프라이트가 텍스처를 잡는 것과 같다). 빈 칸과 Font 가 아닌 아이디
  (자기 자신·다른 패밀리)는 빈 핸들이다. 제자리 재로드는 새 칸을 싣고 옛 칸을 놓으며, `CollectUnused` 는 패밀리를 먼저 내려 그것이 놓은 폰트가
  같은 걸음에 따라 내려간다. (3) 커널: `<b>`·`<i>` 가 글자에 스타일 비트를 달고, `LayoutOptions` 가 굵게·기울임·굵은 기울임 face 번호를 받는다. 굵은
  기울임이 없으면 굵게, 기울임 순이고, 스타일 face 가 없거나 그 face 에 글자가 없으면 보통 고르기다 - **가짜 굵게·기울임은 없다**. (4) `TextBlock`:
  `font` 가 패밀리면 처음 찬 칸(대개 Regular)이 기본 face 이고 나머지 칸이 스타일 face 다. 칸이 바뀌면 다시 레이아웃한다. 프로젝트 폰트 목록(폴백)은
  여전히 Font 만이다. (5) 에디터: 에셋 브라우저의 "새 폰트 패밀리", 인스펙터의 네 칸 블록. 칸 필드(`regularFontId` 따위)는 이름의 마지막 낱말로
  Font 만 고르고, 텍스트의 `fontId` 는 Font 와 FontFamily 를 다 보인다. 기각: 칸을 파일 본문(YAML)에 두기(본문을 고치는 새 커맨드·재로드 길이
  하나 더 생긴다), 컴포넌트에 `boldFontId`·`italicFontId` 필드(텍스트마다 같은 폰트를 다시 고른다), 가짜 스타일(사용자가 고르지 않았다).
- **D-224. 텍스트 스크립트 서비스는 차원 무관 몸통(`TextServiceBase`)과 호스트 인터페이스(`ITextSystem`)를 공유하고, 3D 도 2D 와 같은 서비스·시스템 컨텍스트를 받는다.**
  (2026-09-26. 사용자 확인: "2D 환경에 맞춰서 작업. Text 공용 서비스와 2D·3D 서비스를 잘 구분해서 상속할 수 있게, 공통 부분은 재사용") Updates: D-36, D-43, D-200 (1), D-222.
  (1) `System::ITextSystem`(JBroRuntime, Tier S): `TextId` 로 글자를 쓰고 읽는 호스트 인터페이스다. 호스트 구현은 `TextSystemBase`(JBroTextRendering)
  하나이고 `Text2DSystem`·`Text3DSystem` 이 물려받는다. 서비스가 호스트 코드를 부르는 까닭은 그대로다 - 스크립트 DLL 이 저장소 문자열을 자기
  할당기로 잡지 않는다(D-51). (2) `Service::TextServiceBase<TComponent, TDerived>`(JBroRuntime 헤더): `SetText`·`GetTextLength`·`CopyText` 몸통이다.
  **가상 함수가 없다** - 서비스는 POD 서비스 컨텍스트 안에 값으로 DLL 경계를 넘는다. 차원별 서비스(`Text2DService`·`Text3DService`)는 이것을 물려받고
  제 시스템 컨텍스트의 슬롯을 찾는 `GetTextSystem()` 하나만 준다. (3) `IText2DSystem` 은 없어졌고 `Framework2DSystemContext::Text2D` 는 `ITextSystem*`
  이다(판번호 3 → 4). (4) 3D: `Framework3DServiceContext`(`Text3DService`)·`Framework3DSystemContext`(`ITextSystem* Text3D`), 블록 타입 아이디와
  찾기 함수가 2D 와 같은 모양이다(판번호 1). `JBroFramework3D` 는 이것들을 들려고 다시 정적 라이브러리다. `Framework3D` 가 묶고 블록을 내며,
  3D 프렐류드가 `Text3D` 와 서비스 컨텍스트를 보인다. 기각: 헤더만의 서비스가 `TextStore` 를 곧장 쓰기(2D 와 모양이 갈리고 D-51 의 할당기 경계를 넘는다),
  서비스에 가상 함수(서비스 컨텍스트가 POD 가 아니게 된다).
- **D-223. 2D 물리는 좁은 판정을 물리 전용 워커로 나눌 수 있고, 워커 수는 빌드 설정 `Build.PhysicsThreads`(기본 Auto)가 정한다.**
  (2026-09-26, physics-plan §3.7·§4 의 8. 사용자 확인: "스레드 사용 가능 환경에서만"·"빌드 설정, 기본 Auto, 기준은 정해서 빌드 시 할당"·"추천 값 사용
  버튼"·"기본은 메인 단일 스레드", 그리고 선택지에서 "물리 전용 워커를 따로 둠"·"설정 + 버튼 둘 다"·"좁은 판정만") Updates: D-209, D-199.
  (1) 워커는 **물리 전용**이다. 커널 `JBroPhysics2D` 의 `WorkerPool` 이 시작할 때 `std::thread` 를 세우고(상한 16, 이름 `JBro Physics Worker N`),
  도는 동안 할당하지 않으며 부르는 스레드(메인)도 일을 나눠 맡는다. D-209("스레드는 `TaskManager` 로만")의 예외다 - `TaskManager` 는 제출마다
  `OwnerPtr<TaskGroup>`·`OwnerPtr<Task>` 를 만들고 결과가 다음 프레임의 `Update` 에서 와서, 서브스텝 안에서 나눴다 합치는 일에 쓰면 프레임마다
  할당하고 같은 스텝에 합칠 수 없다. 스레드가 없는 빌드(`__EMSCRIPTEN__`)는 워커를 세우지 않는다. (2) 나누는 것은 **좁은 판정뿐**이다: 메인이
  브로드페이즈 쌍을 걸러 후보를 만들고, 후보마다 매니폴드를 워커가 제 칸에 쓰고, 메인이 후보 순서대로 접촉을 모은다. 결과는 워커 수와 관계없이
  비트까지 같다. 후보가 64 개 미만이면 나누지 않는다. 솔버·되쓰기·훅 발송·질의는 메인에 남는다 - 훅과 질의가 넘기는 `GameObjectHandle`·
  `SafePtr` 는 메인 스레드 전용이다(D-54). (3) 설정은 `.jproject` 의 `Build.PhysicsThreads: Auto | Single | <워커 수>`(0 은 Single)다. 기본 Auto 는
  파일에 새로 적지 않는다. 게임 호스트는 프로젝트를 연 뒤 한 번 풀어(`ResolvePhysicsWorkerCount`) `Framework2D::SetPhysicsWorkerCount` 에 넘기고,
  에디터는 열 때와 설정을 저장할 때 같은 일을 한다 - 재생도 게임과 같은 수로 돈다. 커널에는 다음 고정 스텝에 먹인다. (4) Auto 의 기준: 빌드
  캔버스(비었으면 시작 캔버스)를 따로 세운 캔버스에 읽어 켜진 `Collider2D` 를 센다(폴리곤은 포인트 수 - 2). 1024 조각 미만이면 0(메인 한 스레드),
  1024 에 1 과 1024 마다 하나, 상한은 코어 수 - 1 과 4 다(`RecommendWorkerCount`). 실측(physics-plan §4 의 8)에서 1000 조각 아래는 잡음보다 나은
  것이 없었고, 2000 상자에서 약 20% 빨랐으며, 워커 2~4 에서 멈췄다. (5) 프로젝트 설정의 Build 절에 `PhysicsThreads`(자동·단일 스레드·워커 수 지정)와
  "추천 값 사용" 단추를 둔다. 단추는 같은 계산을 지금 돌려 Single 이나 워커 수로 **고정**한다. (6) 물리 시스템은 캔버스의 시스템 목록에 있지만
  캔버스는 Framework2D 수명에 하나라, 다른 캔버스 파일을 열어도(비우고 다시 읽기) 시스템과 워커는 내려가지 않는다(2026-09-26 확인).
  `[열림]` 솔버 병렬(접촉 그래프 색칠) - 좁은 판정만으로는 이득이 작다. 웹 빌드의 실제 확인.
- **D-222. 3D 텍스트는 렌더러의 월드 텍스트 경로(4x4 배치, 메시 뒤 깊이 테스트)로 그리고, 텍스트 렌더링의 공용 부분은 새 Tier E 모듈 `JBroTextRendering` 이 든다.**
  (2026-09-26, text-plan §5 의 6 단계. 사용자 확인: "월드 텍스트 경로"·"facing 필드로 고른다"·"새 모듈로 옮긴다") Updates: D-200, D-215, D-216.
  (1) `JBroTextRendering` 은 `TextLibrary`(`JBroFramework2DSystem` 에서 옮김)·`GlyphMesh`(`BuildGlyphQuads`·`GlyphPixelSize`·`SdfOutlineEdge`)·
  `TextBlock`(폰트 모으기·다시 레이아웃 판단·레이아웃·쿼드, 입력은 컴포넌트를 모르는 `TextBlockSettings`)을 든다. Core·Text·AssetTypes·Asset·
  RHI·Graphics·Task·Platform·Runtime(`TextStore`)에 기대고 캔버스·컴포넌트·프레임워크를 모른다 - 모듈 안에서 캔버스 헤더를 넣으면 C1083 이고,
  스크립트 타깃에서도 C1083 이다(티어 탐침 `TextRendering`). 2D·3D 텍스트 시스템이 같은 코드로 레이아웃한다. (2) 텍스트 배치 enum
  (`TextOverflow`·`TextWrapMode`·`TextAlignX`·`TextAlignY`)은 차원과 무관하므로 JBroCore 의 `TextOptions.h` 에 한 번 둔다. 반사 이름은 그대로라
  저장한 캔버스가 읽힌다. (3) 렌더러: `WorldTextSubmit`(행 우선 4x4 월드, 텍스처·UV·틴트·거리장 외곽선), 88 B 인스턴스, `BuiltinWorldText.hlsl`
  하나가 인스턴스마다 스프라이트/거리장을 고른다. 뷰의 메시 **뒤**에 깊이 테스트 켬·쓰기 끔·알파·양면으로 그린다(메시에 가려지고 글자끼리는
  가리지 않는다). 월드 텍스트만 있는 뷰도 깊이를 단다. 상한은 `RendererConfig::maxWorldTextSubmissions`(16384, 0 이면 끔). 스프라이트 84 B 패킷과
  2D 경로는 그대로다. (4) `Component::Text3D`(18 필드): `Text2D` 의 레이아웃 필드에 `facing { Transform, Billboard }` 를 더했고, 상자는
  `boxWidth`·`boxHeight`, 기본 정렬은 가운데·가운데다. `autoSize`·`pixelSnap`·`renderOrder` 는 두지 않았다 - 원근에서 화면 픽셀 맞춤은 뜻이 없고,
  순서는 거리로 정해진다(자동 크기는 필요해지면 더한다). (5) `Text3DSystem`(410)은 제 `TextLibrary` 를 들고 글자마다 오브젝트 로컬 사각형(유닛)을
  렌더 월드에 낸다. **빌보드 회전과 뒤→앞 정렬은 뷰마다 브리지가 한다** - 게임 뷰와 편집 뷰의 카메라가 다르다. 정렬 키는 오브젝트 위치까지의
  거리이고, 같은 텍스트의 글자는 낸 순서다. (6) 스크립트는 서비스 없이 `TextStore` 로 글자를 바꾼다(스크립트 DLL 에 호스트 저장소가 묶였다, D-216 (7)).
  기각: 화면 공간 이름표(가려지지 않고 뷰 상한을 쓴다), 기존 스프라이트 경로에 깊이만 켜기(2D 아핀이라 판을 기울일 수 없다), 3D 시스템이 2D 시스템에
  기대기(ProjectRule 의 프레임워크 상호 의존 금지), `TextLibrary` 를 `JBroText` 로(커널이 렌더러를 알게 된다), 3D 가 따로 복사본 두기(같은 캐시
  코드가 두 벌이 된다).
- **D-221. 리치 텍스트는 커널이 태그 둘(`<color>`·`<size>`)을 읽고, 텍스트마다 `richText` 로 켠다.**
  (2026-09-26, text-plan §5 의 6 단계. 사용자 확인: 범위 "색·크기", `<` 는 `<<`) Updates: D-200 (6).
  (1) `<color=#RRGGBB>`·`<color=#RRGGBBAA>` ... `</color>`, `<size=픽셀>` ... `</size>`, `<<` 는 `<` 한 글자다. 모르는 태그·틀린 태그·짝 없는 닫는
  태그·여덟 겹을 넘는 태그는 **글자 그대로 보인다** - 조용히 삼키면 오타가 보이지 않는다. (2) 읽는 것은 커널(`TextLayout`, `LayoutOptions::richText`)
  이라 2D·3D 가 같은 결과다. 글리프마다 크기와 색을 든다. 전진 폭·커닝·결합 표시 앵커는 그 글자의 크기이고, 줄 높이와 기준선은 그 줄에서 가장 큰
  글자의 크기다. (3) 태그 색은 RGB 와 알파를 정하고 컴포넌트 `color` 의 알파를 곱한다(텍스트 전체를 흐리게 하는 연출이 그대로 된다). (4) `<size>` 는
  글자 픽셀이고 자동 크기에서 같은 비로 줄며(`LayoutOptions::markupScale`), 비트맵 폰트는 정수로 반올림한다(`wholePixelMarkup`). (5) SDF 외곽선 문턱은
  글자마다다(크기가 섞이면 거리장 픽셀 / 글자 픽셀이 다르다). 기각: 굵게·기울임(패밀리가 없고 사용자가 색·크기만 골랐다), 태그를 삼키는 관대한
  읽기(위 (1)).
- **D-220. 컴포넌트별 우클릭 항목은 에디터가 소유한 등록형 표에 타입으로 걸고, 인스턴스마다 `ComponentAddress` 로 부르며, 오브젝트 메뉴와 인스펙터 머리 메뉴가 같은 표를 쓴다.** (2026-09-26)
  사용자가 정했다(에디터 공용 기반 8 번). 처음 제안(85a7d33·4749b0c)은 `FindFieldExtra` 모양의 표를 타입 단위로 한 번 부르는 것이었고, devil 검토에서 세 곳이 깨졌다:
  - **같은 타입을 둘 붙일 수 있다**(`InspectorPanel` 슬롯). 타입 단위로 한 번 부르면 둘째 인스턴스에 훅이 닿지 않는다. 예로 든 항목("포인트 편집")이 모두
    인스턴스 하나를 두고 하는 일이고, 캔버스 뷰 폴리곤 편집은 이미 "여럿이면 첫째" 한계를 겪었다. → 인스턴스마다 부르고 `ComponentAddress` 를 넘긴다.
  - **인스턴스 메뉴가 이미 있다**(인스펙터 컴포넌트 머리의 옮기기·복사·붙여넣기·떼기). 오브젝트 메뉴에만 훅을 넣으면 "이 컴포넌트에 대한 일" 이 두 메뉴로 갈린다.
    → 두 자리가 같은 표를 쓴다. 오브젝트 메뉴는 인스턴스마다 타입 이름 하위 메뉴(같은 타입이 둘 이상이면 둘째부터 `(2)`), 인스펙터는 하위 메뉴 없이 늘어놓는다.
  - **`FindFieldExtra` 는 정적 배열이고 키 하나에 함수 하나다.** 외부 에디터가 실행 중에 등록할 수 없고 두 등록자가 같은 타입에 걸면 하나가 사라진다.
    → `EditorApplication` 이 소유하는 등록형 표, 한 타입에 여럿을 등록 순서로 쌓고, 등록자 표지 `owner` 로 뗀다.
  나머지 확정: 단일 선택일 때만 오브젝트 메뉴에 훅 줄을 세운다. 훅은 `bool` 을 돌려주고 거짓이면 대상이 없을 수 있다(`DrawObjectMenu` 계약). Action(2 번) 연결은
  2 번 뒤. 보이는 모양(타입 이름 하위 메뉴, 훅이 있는 타입만 줄)은 4749b0c 에서 사용자가 정한 것을 그대로 둔다. 단계와 완료 조건은 남은 일 8 번에 있다.
  - **구현**(2026-09-26, 브랜치 `compmenu`, 1~4 단계):
    - 표: `ComponentMenuTable` 을 `EditorApplication` 이 **패널보다 먼저** 멤버로 둔다 - 패널이 소멸자·`OnDestroy` 에서 제 항목을 떼므로 표가 늦게 사라져야 한다.
      그리는 동안의 등록·떼기는 거절하고 로그를 남긴다(깊이로 세어 훅 안의 메뉴도 막는다). 같은 (타입, 함수, 등록자) 는 두 번 받지 않는다.
    - **설계에서 바뀐 것 둘.** (1) 훅 줄은 "공통 항목 뒤" 가 아니라 **공통 항목과 `삭제` 사이**에 선다. 지우기는 되돌릴 수 있어도 무거운 손짓이라 맨 끝에
      남긴다(기존 엔진 `LayerTool.cpp` 도 삭제가 끝이었다). (2) 앞 구분선은 표의 `DrawItems(context, separatorFirst)` 가 **항목을 하나라도 그릴 때만** 긋는다.
      처음에는 인스펙터가 구분선을 긋고 표를 불렀는데, `Has` 검사를 빼는 뮤테이션이 살아남았다 - 항목 없는 타입에 빈 구분선 하나가 생길 뿐이라 아무도 재지
      않았다. 구분선을 표로 옮기자 인스펙터의 `Has` 는 주소를 만들기 전에 거르는 것일 뿐이 되어, 그 변이는 **동치**다.
    - 훅의 반환 계약을 좁혔다: 값만 바꾼 훅은 참, **슬롯이나 계층을 바꾼 훅은 거짓**(부르는 쪽이 도는 슬롯 배열이 그 자리에서 바뀐다).
    - 첫 사용처: `CanvasViewPanel` 이 `OnCreate` 에서 자신을 `user`·등록자로 `Collider2D` 에 "포인트 편집"(`canvas_view.edit_points`) 을 걸고 `OnDestroy` 에서 뗀다.
      누르면 콜라이더 편집을 켜고 그 주소를 `m_pointTarget` 에 둔다. `FindPolygonTarget` 이 그것을 먼저 쓰고, 고른 오브젝트가 바뀌거나 그 콜라이더가
      꺼지거나 폴리곤이 아니게 되거나 도구 막대로 끄면 잊는다(되살아나도 다시 붙지 않는다). 폴리곤이 아니면 회색이고 까닭(`shape 가 Polygon 이어야 합니다`)이 뜬다.
    - 검증: `Tests/ComponentMenuTableTests.cpp` 7 개(렌더러 없는 ImGui 창에서 구분선은 훅이 불릴 때의 커서 높이로 잰다), 실제 `EditorApplication`(숨긴 창) 테스트
      3 개 - `TestComponentHooksAreSubmenusPerInstance`(메뉴를 팝업으로 여는 시험 패널과 계층 우클릭), `TestComponentHooksAppearInTheInspectorHeaderMenu`,
      `TestEditPointsFromTheMenuEditsThatCollider`(어느 콜라이더가 편집되는지는 그 꼭짓점 자리의 `##vertex_1` 가리킴으로 잰다). 뮤테이션
      `tools/mutations-compmenu1~4.txt` 50 개 중 49 개가 각자 겨눈 검사에서 잡혔고 하나는 위의 동치다. 첫 판 생존 9 개(등록 순서 유지·그리는 중 표지·
      인스펙터 `Has`·고른 콜라이더를 잊는 네 경우·패널이 사라질 때 떼기)는 모두 "안 잰 것" 이었고 테스트를 채웠다. 전체 솔루션 빌드와 전체 테스트 통과.
    - 실측에서 나온 함정: 하위 메뉴 창의 이름은 `Collider2D (2)###Menu_00` 처럼 줄 이름 뒤에 깊이가 붙는다(`##Menu_` 로 찾으면 못 찾는다). 숨긴 창에는 포커스가
      없어 Esc 가 닿지 않으므로 메뉴는 항목을 눌러 닫는다. 콜라이더 절은 길어서 둘째 머리가 인스펙터 아래로 밀리므로 첫째를 접고 찾는다.

- **D-219. 알림은 관리자 하나가 큐로 들고, 다섯까지 우측 하단에 쌓아 띄우며, 끌어서 밀면 사라지고 누르면 할 일을 부른다.** (2026-09-26)
  (D-218 은 `input` 브랜치가 먼저 잡아 건너뛴다.) 사용자가 정한 모양: VSCode·언리얼·디스코드처럼 알림 하나가 상자 하나로 애니메이션과 함께
  나오고, 누르면 콜백을 부르고, 올려 둔 채 옆으로 밀면 사라지고, 새 것이 오면 앞의 것들이 위로 올라가 쌓인다. 큐처럼 쌓이고 빠진다.
  나머지는 사용자가 "ㄱㄱ" 로 맡겨 권장값으로 정했다.
  - **나눔**: `EditorNotifications` 는 그리지 않는다(시간·애니메이션·끌기 판단만, ImGui 없이 잰다). `Widget::NotificationStack` 이 그 값을 읽어
    그리고 손짓을 돌려준다. 할 일(`NotificationAction::OnClick(EditorApplication&)`)은 위젯 계층이 에디터를 모르므로 `EditorApplication` 이
    `Activate` 로 부른다. 할 일은 팝업과 같이 `std::function` 이 아니라 가상 함수다.
  - **값**: 한 번에 `MaxVisible` 5 개, 나머지는 온 차례대로 기다린다. 사라지는 중인 것은 자리를 비운 것으로 쳐 다음 것이 곧바로 들어온다.
    표시 시간은 정보·성공 5 초, 경고·오류 10 초, `durationSeconds` 0 은 닫을 때까지. 올려 두거나 끄는 동안은 시간이 멈춘다. 들고 나는 데
    0.18 초. 상자 폭의 35% 넘게 끌어 놓으면 그쪽으로 밀려 나가고 못 미치면 제자리로 돌아온다. 같은 `id` 가 살아 있으면 새로 쌓지 않고
    글자를 바꾸고 시간을 다시 세고 횟수(`x2`)를 올린다. 알림은 같은 말을 로그에도 남긴다(`writeLog`, 기본 참). 제목이 비면 받지 않는다.
    글자는 이미 번역된 글자를 받는다(`MessagePopup` 과 같다).
  - **그리기**: 가장 새 것이 바닥, 쌓인 자리는 부드럽게 따라간다. 상자마다 창 하나이고 매 프레임 `BringWindowToDisplayFront` 로 모든 창 위에 선다 -
    도크의 창을 누르면 그 창이 앞으로 오기 때문이다. 왼쪽에 무게 색 띠(`Widget::SeverityColor`), 올려 두면 오른쪽 위에 닫기 표시, 할 일이 있으면
    손 모양 커서. 모달 팝업이 떠 있는 동안은 보이지만 누를 수 없다(ImGui 모달이 막는다).
  - **실측에서 나온 것**: (1) 닫기 표시를 누르는 동안 사라져 눌리지 않았다 - 올려 둔 것을 본문 단추로 쟀는데, 눌린 닫기 표시가 활성을 가져가면
    본문이 올려진 것이 아니게 된다. 상자 창 단위(`IsWindowHovered`)로 바꿨다. (2) 아래 상자가 사라질 때 위 상자가 거의 끝에 가서 한꺼번에
    내려왔다 - 높이 몫을 투명도 곡선(EaseOut)으로 줄여 절반이 지나도 88% 가 남았다. 높이 몫(`NotificationView::space`)은 곧게 줄인다.
    (3) 기다리던 것을 닫을 때 곧바로 빼는 갈래는 다음 `Update` 에서 빠지는 것과 화면에 차이가 없어 지웠다(뮤테이션에서 살아남은 동치).
  - 검증: `Tests/EditorNotificationTests.cpp` 19 개 - 더미 판단 11 개(큐·빈 제목·들어오기·시간·멈춤·밀기와 되돌아오기·합치기·할 일·기다리던 것
    닫기·로그·쌓인 자리 따라가기), 렌더러 없는 ImGui 에서 위젯 7 개(우측 하단에 쌓임과 올라감·사라질 때 위의 것이 미리 내려옴·다른 창 위·누르면
    핸들·밖에서 떼면 안 누름·옆으로 끌어 밀기·닫기 표시), 실제 `EditorApplication`(숨긴 창)에서 우측 하단·맨 앞에 뜨고 창 메시지로 누르면 그
    에디터로 할 일이 불리는 것 1 개. 뮤테이션 `tools/mutations-notify1.txt` 34 개가 모두 각자 겨눈 검사에서 잡혔다(첫 판 34 개 중 5 개 생존 →
    테스트 둘 고침·둘 채움·하나 동치로 지움, 새 변이 하나 더함). 빈 제목 변이는 단언이 아니라 널 글자에서 죽는다. 전체 솔루션 빌드와 전체 테스트 통과.
  - **아직 부르는 곳이 없다.** 실제 에디터 실행 파일에서 사람이 볼 수 있는 알림은 첫 사용처(4 번 로딩의 실패·취소)가 서야 생긴다.

- **D-218. 입력 7 단계의 셋: 액션 세트는 뜻만 고르는 비트이고, 선입력은 스크립트의 값 타입이며, 리바인딩은 프로젝트 표 위에 얹는
  덮어쓰기이고 저장은 세이브 저장소 뒤다.** (2026-09-27, input-plan §4 의 7, 사용자 확인 "정해달라한거 권고제안해봐" 에 대한 권고에 "ㄱㄱ")
  Updates: D-214. 정한 것: (1) **액션 세트.** 액션마다 세트 하나(`Set:`, 없으면 `Default`)이고 켜짐은 액션 표의 `uint32` 비트다. 꺼진 세트의
  액션은 0 이고 장치를 소비하지 않는다 - 막는 것은 레이어 체인뿐이다. 처음에는 `Default` 만 켜져 있고, 에디터는 재생을 멈출 때 되돌린다.
  세트는 32 개까지이고 넘친 세트의 액션은 버린다. 기각: 전환 스택(push/pop) - 레이어 체인이 이미 우선순위 스택이라, 스택이 둘이면 입력이
  어느 쪽 때문에 사라졌는지 둘을 다 봐야 한다. 세트가 장치를 막기 - 막는 일이 두 군데가 된다.
  (2) **선입력.** `InputBuffer` 는 마지막 신호 뒤의 초 하나를 드는 값 타입이고, 스크립트가 제 뷰에서 읽은 값을 넣는다. 기각: 엔진이 액션마다
  과거를 들기 - 위에서 막거나 소비한 누름이 버퍼에서 되살아난다. 이벤트 시각·리플레이는 열어 둔다(input-plan §4 의 7).
  (3) **리바인딩.** 입력 시스템이 프로젝트 표와 살아 있는 표를 둘 다 들고, 게임이 바꾼 것은 살아 있는 표에만 간다. 바꾼 것은 이름으로 적은
  글자(YAML 맵)로 나가고 들어오며, 글자는 호스트가 만든다(견줄 표와 고칠 표가 둘 다 호스트에 있다). 입력은 세이브에 기대지 않는다 - 게임이 글자를 세이브에 둔다.
  기각: 키 번호로 적기(열거자를 옮기면 사용자 설정이 다른 키가 된다), 입력 모듈이 세이브를 부르기(두 Tier S 모듈이 서로 얽힌다), 축의 포착
  (뷰가 한 프레임뿐이라 "넘은 순간" 이 없다).
  (4) **세이브 저장소**(사용자 "다 해", [save-plan.md](./save-plan.md)). 새 Tier S 모듈 `JBroSaveTypes`(`ISaveStorage`·`SaveService`·컨텍스트)와
  호스트 구현 `SaveStorage`. 뿌리는 `<앱 데이터>/<제품명>/Saves`, 에디터의 재생은 `EditorSaves` 다. 기존 엔진에서 고친 것: 옆 파일에 쓰고 바꿔
  넣기(제자리 덮어쓰기는 꺼지면 세이브를 잃었다), 인자는 POD 이고 게임 DLL 이 제 버퍼를 키우기(호스트가 DLL 의 `std::vector` 를 키웠다),
  예약 장치 이름·끝의 점과 공백의 거절, 셸에 묻는 앱 데이터 폴더, 폴더는 처음 쓸 때 만들기. 기각: 입력 모듈 안의 설정 저장(세이브는 게임 전체의
  것이다), 저장소를 `JBroRuntime` 에 두기(Runtime 이 파일을 알게 된다), 에디터와 게임의 같은 폴더(재생이 실제 세이브를 덮는다).

- **D-217. 에디터 로딩은 알림(1 번) 다음에 세우고, 첫 사용처는 프로젝트 열기의 에셋 로드, 이름은 로컬라이징 키, 현황은 로딩 바 아래 목록이다.** (2026-09-27) Updates: D-208·D-212.
  사용자가 정했다(에디터 공용 기반 4 번). `JBroTask`(D-212)가 섰으므로 남은 것은 에디터 쪽이다. 실패·취소 알림이 1 번에 기대므로 1 번이 먼저다.
  프로젝트를 열 때의 에셋 로드를 첫 사용처로 옮기고, D-212 가 열어 둔 닫기 규칙(닫기 전에 묶음을 취소하고 기다림)을 그때 정한다. 그리기는
  `TaskManager` 에 두지 않고 에디터 위젯 `Widget::TaskProgress` 하나가 바·원 모양과 아래 태스크 목록을 고른다(권장안 - 사용자가 추천을 물었다).

- **D-216. 텍스트 5 단계: 미리 채우기·부분 업로드·퇴출·자동 크기는 텍스트 라이브러리 안에서 닫고, 워커 일은 `JBroTask` 로, 새 GPU 계약은 `WriteTextureRegion` 하나다.**
  (2026-09-26, text-plan §5 의 5 단계와 §7. 새 계약 둘 - `WriteTextureRegion` 과 `JBroFramework2DSystem` → `JBroTask` - 은 같은 날 사용자가 그대로 두기로 확인했다) Updates: D-200 (2)·(6), D-211, D-215. 정한 것:
  (1) 아틀라스 페이지는 더러운 사각형만 올린다. `IRHIDevice::WriteTextureRegion(texture, mip, x, y, w, h, data, rowPitch)` 이고 기본 구현은 `false` 다 -
  부르는 쪽이 페이지 전체로 되돌아가므로 구현하지 않은 백엔드도 맞게 그린다. 세 백엔드가 구현한다. 새 글자 하나의 프레임이 1.7 / 0.65 / 1.4 ms 에서
  0.54 / 0.01 / 0.43 ms 가 됐다(D3D12 / D3D11 / Vulkan). (2) R8 포맷은 두지 않는다. RGBA8 `(255,255,255,a)` 칸은 스프라이트 셰이더를 그대로 쓰고,
  R8 은 셰이더 갈래가 하나 더 필요하며 D3D11 에는 채널 스위즐이 없다. (3) 퇴출은 **아틀라스 통째**다. 페이지 상한(기본 8, **미리 채운 페이지 위에** 센다)을 넘으면 프레임 첫머리에서
  비우고 화면의 텍스트가 다시 뜨며, 비운 뒤 60 프레임 안에 다시 넘으면 상한을 두 배로 늘린다. 워커가 미리 채우는 중에는 비우지 않는다. 원본 Noto Sans KR 의
  기본 SDF 벌이 9 장이라 한도를 미리 채운 것까지 세면 폰트를 열자마자 비웠다(text-plan §7). (4) 미리 채우기는 폰트 임포트 옵션이다
  (`prewarm { None, Ascii, Ksx1001 }`·`prewarmSize`). 호스트의 `TaskManager` 가 `FrameworkContext.tasks` 로 오고 `JBroFramework2DSystem` 이 `JBroTask` 에
  기댄다. 워커는 128 글리프 묶음을 뜨기만 하고 아틀라스에 넣는 것은 메인 스레드 `OnFinished` 다(D-212). 아틀라스 세대·폰트 데이터 세대가 바뀐 묶음은
  버리고, 폰트를 다시 열거나 부수기 전에 남은 묶음을 기다린다. (5) 자동 크기는 `Text2D.autoSize`·`minFontSize`·`maxFontSize` 이고 상자에 들어가는 가장
  큰 크기를 이진 탐색한다(비트맵 정수, SDF 0.25 px). (6) 글리프는 스프라이트 제출 상한을 나눠 쓴다. 텍스트용 예약을 따로 두지 않고, 넘친 글리프를 세어
  넘치는 동안 한 번 경고한다. (7) 스크립트 DLL 로드 컨텍스트가 호스트의 `TextStore` 를 든다(`ScriptModuleLoadContextAbiVersion` 5, 72 바이트) - DLL 의
  코덱이 DLL 의 빈 저장소를 보지 않는다. (8) 셰이핑은 HarfBuzz 로 가지 않고 커널이 GPOS 를 직접 읽는다: 쌍 조정(확장 조회·XAdvance 밖의 값 형식 포함,
  stb 는 조용히 0 이었다)과 mark-to-base. GSUB(합자·옛한글 자모 조합)가 필요해지면 D-200 (2) 대로 커널 안을 바꾼다. (9) 레이아웃은 탭 멈춤
  자리(기본 폰트 공백 × `tabSize`, 기본 4)와 줄 머리·꼬리 금칙을 지킨다. 금칙은 끊을 다른 자리가 있을 때만 지켜진다. 남긴 것(리치 텍스트·패밀리,
  게임 로컬라이징 키, 화면 공간 UI 텍스트, 3D 텍스트, `.jpak` 아틀라스)은 text-plan §5 의 5 단계에 이유가 있다 - 모두 없는 계층이나 사용자 결정이
  먼저다. 기각: R8 칸(위 (2)), 글리프 단위 LRU(칸을 다시 쓰려면 조각 모음이 필요하다), 텍스트 전용 제출 예약(상한이 둘이 되어 어느 쪽이 모자란지
  사용자가 알 수 없다), 이번에 HarfBuzz 도입(시험한 폰트는 GPOS 두 형식으로 자리가 맞고, 들이면 의존성과 빌드가 는다).

- **D-215. SDF 텍스트는 스프라이트와 같은 구간 목록 안에서 제 파이프라인과 제 인스턴스 버퍼로 그린다.**
  (2026-09-26, text-plan §5 의 4 단계. 처음 D-214 로 적었다가 입력 브랜치가 먼저 가져간 번호라 옮겼다 - 커밋 `663fa45` 의 메시지는 옛 번호다) Updates: D-200 (4), D-114. §4.5 의 `[열림]`(인스턴스를 한 벌로 키울지 둘로 나눌지)을 둘로 나눠 닫았다.
  (1) `SpriteSubmit::shading { Sprite, SdfText }` 이고, SDF 구간은 `BuiltinSdfText.hlsl` 파이프라인(깊이 쌍둥이 포함)과 52 바이트 `GpuTextInstance`
  (스프라이트 40 바이트 + 외곽선 색 4 + 문턱 8) 버퍼로 그린다. 인스턴스는 제출 번호와 같은 칸에 쓰고 쓴 번호 구간만 올린다 - 순서는 그대로이고 구간이
  바뀔 때만 파이프라인·인스턴스 버퍼·상수를 다시 묶는다. 한 벌로 키우면 텍스트가 없는 장면도 스프라이트 업로드가 2.4 → 3.1 MB 가 된다. (2) 제출
  패킷의 SDF 필드는 인스턴스와 같은 정규화 정수다(외곽선 색 바이트 넷, 문턱 16 비트). float 로 두면 패킷이 80 → 100 바이트가 되어 스프라이트
  6 만 개의 제출이 0.1~0.2 ms 늘었다(A/B 실측). 84 바이트를 `static_assert` 로 묶는다. (3) 외곽선 폭은 **글자 픽셀**이고 CPU 가 퍼짐 - 1 칸에서
  자른 뒤 셰이더도 문턱을 안티에일리어싱 띠 아래로 내리지 않는다(기존 엔진의 네모 칠하기, text-plan §1.2 의 7 번). (4) 채우기와 외곽선은 한 번에
  합성한다(반투명 글자가 제 외곽선 위에서 진해지지 않는다). (5) 같은 소스의 아이템은 정렬 뒤에도 낸 순서다(정렬의 마지막 비교). 기각: 인스턴스
  한 벌로 키우기(위 (1)), 정렬 키 예약 비트에 글자 순번(같은 층의 두 텍스트가 번갈아 정렬되어 구간이 끊긴다), 외곽선 폭을 화면 픽셀로(카메라에 따라
  비가 바뀐다).

- **D-214. 게임 입력은 플랫폼 이벤트(D-62)를 프레임마다 접어 만든 상태이고, 레이어 체인이 반환값 `Block` 과 장치 단위 `Consume` 으로 아래를 막으며,
  `OnUpdate` 폴링은 체인이 막고 남은 것만 본다.** (2026-09-25, [input-plan.md](./input-plan.md) §5, 사용자 확인 "1 권고대로, 2 허용, 3·4·5 ㅇㅇ")
  기존 엔진 입력의 뼈대(프레임당 한 번의 디스패치, 문자열 레이어와 프로젝트 순서, `InputHandler<"UI", 10>` 믹스인, 포커스 게이트)를 잇고
  결함(계획서 §1.3: `GetAsyncKeyState` 폴링이 한 프레임 안의 눌렀다 떼기를 잃음, 전부 아니면 없음인 막기, 엔진 단계의 `GetDeviceContext()`
  뒷문, 액션의 `strcmp` 조회, 흩어진 날 포인터 등록·해제)을 고친다. 정한 것: (1) 새 Tier S 모듈 `JBroInputTypes`(키 이름·장치 상태·`InputView`·
  `InputHandler`·`Service::InputService`)와 Tier E 모듈 `JBroInput`(`System::InputSystem`). `Key`·`MouseButton`·`KeyModifiers` 는 `JBroPlatform` 에서
  **`JBroCore`(`<JBro/Core/InputKeys.h>`)로** 옮기고 플랫폼은 include 만 한다 - 계획서는 `JBroInputTypes` 로 옮긴다고 적었으나, 그러면 플랫폼 헤더를
  보는 14 개 프로젝트가 모두 새 include 경로를 받아야 한다. 키 이름은 차원과 무관한 값 타입이라 `JBroCore` 에 한 번 두는 규칙(§4)에도 맞는다(1 단계에서 고침). `EngineInstance` 가 `InputSystem` 을 소유하고 컨텍스트 블록은 네트워크처럼 호스트가 낸다(D-122 와 같은 모양).
  (2) 키·버튼마다 지금 눌림과 이번 프레임의 눌림 수·뗌 수를 둔다 - 한 프레임 안에 눌렀다 떼면 `IsPressed`·`IsReleased` 가 둘 다 참이다.
  자동 반복은 눌림이 아니고, `FocusLost` 는 눌린 것을 모두 뗀 것으로 접는다. (3) `OnInput(InputView&)` 이 `InputResult::Block` 을 돌려주면 아래
  핸들러와 폴링이 모두 막힌다. `InputView::Consume(InputDevice)` 는 그 장치만 아래에 빈 장치로 보인다. 키 단위 소비는 뒤로 미룬다.
  (4) `Service::InputService` 는 체인이 다 돈 뒤 남은 것을 준다 - 핸들러 없이 폴링만으로 쓸 수 있고, UI 가 막으면 폴링도 막힌다.
  (5) 핸들러는 따로 등록하지 않는다. `ScriptTypeInfo`(DLL 스크립트)와 컴포넌트 버킷(정적으로 붙인 스크립트)이 `if constexpr` 로 만든 썽크·레이어·
  순서를 들고, `ScriptSystem::Rebuild` 가 실행 순서 목록과 함께 체인을 세운다. 체인 순서는 (레이어 순위, `Order` 내림차순, 실행 순서)다.
  (6) 디스패치는 시작 훅을 받은 활성 스크립트만, 그 프레임의 `OnUpdate` 보다 먼저다. **부르는 자리는 `Framework2D::Update` 의 고정 스텝
  앞이다** - `ScriptSystem::OnUpdate` 안에 두면 그보다 먼저 도는 `OnFixedUpdate` 의 폴링에 블로킹이 걸리지 않는다(`Framework2D.cpp` 에서
  `RunFixedSteps` 가 시스템 갱신보다 앞선다). 그 대가로 그 프레임에 막 생긴 스크립트는 다음 프레임부터 입력을 받는다(기존 엔진과 같다).
  기각: 폴링 금지(모든 스크립트가 핸들러를 상속해야 한다), `GameScriptBase` 의 가상 `OnInput`(모든 스크립트를 매 프레임 부른다),
  `GetAsyncKeyState` 폴링(D-62 가 이미 기각), 진동 타이머의 워커와 `shared_ptr`(메인 스레드의 만료 시각이면 된다).
  (7) 에디터(4 단계에서 정함): 게임은 재생 중이고 멈추지 않았으며 **지난 프레임에** 게임 뷰가 포커스를 가졌을 때만 에디터 창의 입력을 받는다
  (기존 `SetViewportActive` 와 같은 게이트). 게임 뷰를 떠나는 프레임에는 `FocusLost` 하나를 건네 눌린 키를 뗀다. 게임이 키를 받는 동안
  에디터 단축키는 재생 제어(F5·F6)만 돈다 - 기존 엔진은 둘 다 받게 두어 재생 중 게임의 Delete 가 선택한 오브젝트를 지웠다.
  포커스를 옮긴 그 클릭은 게임에 가지 않는다(이번 프레임의 입력은 패널을 그리기 전에 UI 에 들어간다).
  (8) 액션·게임패드(5·6 단계에서 정함): 키·버튼·패드 이름 표는 `JBroCore` 에 두고 `.jproject` 는 기존 엔진의 키와 옛 키 이름을 받아 새 이름으로
  적는다. 액션 표는 액션 64·바인딩 8 의 고정 POD 이고 넘치는 것은 파일에만 남는다(한 번 경고). 설정 화면은 편집본 방식(D-137)이다.
  게임패드는 플랫폼이 날 상태만 주고 데드존·누름·재확인 간격·진동 만료는 입력 시스템이 한다. 진동은 메인 스레드의 시간으로 끈다.
  (처음 D-201 로 적었으나 main 의 오디오·물리·태스크 결정과 두 번 겹쳐 D-210 을 거쳐 D-214 로 옮겼다. 브랜치 `input` 의 커밋 메시지에는 D-201·D-210 으로 남아 있다.)

- **D-213. 프로젝트의 폰트는 `.jproject` 의 `Fonts` 한 목록이다 - 첫 폰트가 `fontId` 가 빈 텍스트를 그리고, 목록 전체가 폴백이다.**
  (2026-09-26, text-plan §5 의 3 단계. 처음 D-212 로 적었다가 main 의 태스크 결정과 겹쳐 옮겼다 - 커밋 `a14eb7c` 의 메시지는 옛 번호다) Updates: D-200 (6). D-200 (6) 은 "폴백은 프로젝트의 순서 있는 폰트 목록 하나" 까지 정했다. 정한 것:
  (1) 키는 새 이름 `Fonts`(폰트 에셋 아이디의 시퀀스)다. 기존 엔진의 `Runtime.DefaultFontFamilyGuid`·`FallbackFontFamilies` 는 **패밀리**를 가리키는데
  D-200 (6) 이 패밀리를 뺐으므로, 같은 이름에 다른 뜻을 싣지 않는다(ProjectRule 의 "기존 엔진에 없던 키" 에 더했다). 기본 폰트와 폴백 목록을 따로 두지
  않는다 - 기본 폰트는 거의 늘 폴백의 첫째이기도 해서 둘이 어긋날 자리만 생긴다. (2) `fontId` 를 적었는데 그 폰트가 없거나 깨졌으면 **기본 폰트로
  대신 그리지 않는다** - 고른 폰트가 깨졌다는 것이 보여야 한다(인스펙터 경고). (3) 에셋 시스템은 아이디와 판번호만 든다(`SetProjectFonts`, 프로젝트
  텍스처 필터와 같은 자리, D-117). 로드와 핸들은 텍스트 라이브러리가 들고 판번호가 바뀔 때만 다시 로드한다 - 폰트를 쓰지 않는 게임이 폰트를 읽지
  않고, 설정 창에서 저장하면 다시 열지 않고 다음 프레임에 바뀐다. (4) 한 텍스트는 face 를 여덟까지 모으고, 글리프는 그것을 고른 face 의 아틀라스에
  들어 그 폰트의 페이지로 그린다. 블록의 PPU 와 필터는 기본 폰트의 것이다. (5) 설정 창의 빈 줄(고르지 않은 폰트)은 파일에 적지 않고, 파일의 항목이
  아이디가 아니면 거절한다. 함께 고친 것: `ReflectedValueToText` 가 버퍼 크기로 `required` 를 세는 코덱의 글자 끝에 NUL 을 남겨, 에디터 커맨드로
  되돌린 `TextId` 가 따옴표째 들어갔다 - 끝의 NUL 하나를 뗀다. 기각: 기본 폰트와 폴백 목록을 두 키로(위), 에셋 시스템이 핸들까지 들기(폰트를 쓰지 않는
  게임도 로드한다), 깨진 `fontId` 를 기본 폰트로 대신 그리기(위 (2)).
- **D-212. `JBroTask` 1 단계: 태스크는 가상 함수로 받고, 묶음은 통째로 제출하며, 엔진이 관리자를 들고 틱 첫머리에서 콜백을 부른다.** (2026-09-26) Updates: D-209. (처음에 D-211 로 적었으나 텍스트가 먼저 가져가 옮겼다.)
  D-209 의 "정할 것" 과 구현하며 갈린 것을 사용자와 정했다(2026-09-26, 넷 다 권장안).
  - **본문과 마무리는 가상 함수다.** `Task` 를 파생해 `Run()`(워커)과 `OnFinished(const TaskResult&)`(메인)를 구현한다. 기존 엔진의
    `std::function` 본문·`EndCallback` 은 람다가 캡처한 `SafePtr` 가 워커에서 소멸하는 사고를 타입으로 막지 못한다. 에디터가 `EditorPopup` 에서
    `std::function` 을 가상 함수로 바꾼 것과 같은 판단이다. 묶음도 `TaskGroup::OnFinished()` 를 가상으로 둔다.
  - **묶음은 다 채운 뒤 `TaskManager::Submit(OwnerPtr<TaskGroup>)` 로 통째로 넘긴다.** 제출하는 순간 태스크 수가 굳으므로 기존 엔진의
    "큐에 넣는 도중 완료 콜백이 일찍 불린다" 가 구조로 생기지 않는다. 제출한 묶음에는 더할 수 없다. 콜백은 `Submit` 안에서 불리지 않는다
    (빈 묶음도 다음 `Update` 에서 끝난다). 순서 묶음은 제출 때 태스크마다 다음 태스크를 raw 포인터로 이어 두고, 앞 태스크를 끝낸 **워커가**
    다음을 큐에 넣는다 - 메인이 이으면 태스크마다 한 프레임씩 늦는다.
  - **결과의 상태는 `TaskState` 를 그대로 쓴다**(`Completed`·`Failed`·`Canceled`). 4 번 항목에 적은 `Succeeded` 를 따로 두면 같은 뜻의 열거형이
    둘이 된다. `TaskResult` 는 상태·`numSubTasks`·성공 수·실패 수와 실패 사유 목록(`TaskFailure` = 하위 작업 번호 + 사유)이다.
  - **하위 작업 수 규칙**: `Run` 이 알리지 않고 돌아온 하위 작업은 성공으로 센다(하위 작업 하나짜리 태스크가 따로 알리지 않아도 `1/1`).
    취소 표시를 보고 멈췄으면 세지 않고 `Canceled` 다. 알린 수가 `numSubTasks` 를 넘으면 세지 않는다. 던진 예외는 다음 하위 작업의 실패 사유가 된다.
    `numSubTasks` 0 은 할 일 없는 태스크이고 `0/0` 으로 끝난다.
  - **소유와 드레인**: `EngineInstance` 가 프로세스 수명으로 들고(`GetTaskManager`, 설정은 `EngineConfig::tasks`), `Tick` 첫머리에서 `Update` 를
    부른다. 내릴 때는 프로젝트보다 **먼저** 내린다 - 남은 콜백이 프로젝트의 것을 만질 수 있다.
  - **워커 없는 경로**(웹은 늘, `useWorkers = false` 도): `Update` 가 `mainThreadBudgetMs`(기본 4ms) 동안 태스크를 차례로 돌리고, 넘겨도 하나는 돌린다.
  - **워커 이름**: `_WIN32` 에서만 `SetThreadDescription` 으로 `JBro Task Worker N`. Windows 헤더는 소스 안에만 둔다.
  - **`Initialize` 는 워커가 모두 대기에 들어간 뒤 돌아온다.** 처음에는 곧바로 돌아왔는데, 스레드가 시작하며 CRT 가 하는 할당이 첫 틱에 섞여
    "normal host path must not allocate"(`RendererContractTests`, 프로세스 전체 할당 훅)가 실패했다. 시작 대기 하나로 풀렸다.
  - **재진입**: 콜백 안에서 `Submit`·`RequestCancel` 은 되고 `Update`·`Wait`·`Shutdown` 은 아무 일도 하지 않는다(`Wait` 는 거짓). 끝난 묶음은
    현황표용으로 `keptFinishedGroups`(기본 16)개까지 남고 오래된 것부터 지운다 - `FindGroup` 의 포인터는 다음 `Update` 전까지만 쓴다.
  - **열어 둔 것**: 프로젝트를 닫아도 태스크는 멈추지 않는다. 프로젝트 수명의 대상을 쓰는 태스크는 등록한 쪽이 닫기 전에 취소하고 `Wait` 한다 -
    첫 사용처(에디터 로딩)를 세울 때 닫기에서 묶음을 거둘지 정한다. 콜백이 던지면 그 뒤의 콜백 목록이 다음 드레인에서 다시 불릴 수 있다(방어하지 않음).
  - 검증: `TaskManagerTests.cpp` 16 개 함수(병렬 4 워커 장벽·순서 겹침 없음과 순서·`0/40` 에서 한 칸씩·실패 2 개와 사유·메인 스레드 콜백·워커 0 개에서
    같은 결과·예산·취소·예외·종료 대기와 드레인·제출 규칙·정리·워커 이름·콜백 안의 제출·엔진 틱과 종료). 음성: 스크립트 타깃 `TierProbe` 의
    `/p:JBroTierProbe=Task` 가 C1083, `JBroTask` 경로에서 `JBro/Runtime/GameObjectHandle.h` 가 C1083. 뮤테이션은 `tools/mutations-task1.txt` 27 개가 모두 잡혔다
    (콜백 안의 `Wait` 허용은 무한 대기로 잡힌다). 28 번째였던 "제출한 묶음을 다시 제출" 은 죽일 수 없어 검사째 지웠다 - `Submit` 이 `OwnerPtr` 를
    넘겨받아 호출자에게는 빈 포인터만 남으므로 같은 묶음을 다시 넘길 길이 없다. 묶음의 `Running`·`Pending` 표시는 첫 판에 재지 않아 보강했다.

- **D-211. 텍스트 저장소는 캔버스마다가 아니라 프로세스에 하나이고(`JBroRuntime` 의 `TextStore`), `TextId` 는 코덱으로 값처럼 행동한다.**
  (2026-09-25, text-plan §5 의 2 단계. 처음 D-203, 다음 D-206·D-210 으로 적었다가 세 번 다 main 의 오디오 결정과 겹쳐 D-211 로 옮겼다 - 커밋 `7d686a8`·`d1ee18e`·`8a42e35` 의 메시지는 옛 번호다) Updates: D-200 (1) 의 "캔버스마다 하나인 `TextStore` 를 Framework2DSystem 이 든다". 구현에서 두 사실이
  그 자리를 막았다: (1) 리플렉션 코덱(`ValueCodec`)은 값의 주소만 받고 문맥을 받지 않는다 - 캔버스 파일·스냅숏·복사·되돌리기가 모두 이 코덱을
  지나므로 저장소는 전역으로 닿아야 한다. (2) `Canvas::~Canvas` 는 **시스템을 먼저 내리고** 오브젝트를 나중에 부순다 - 시스템이 든 저장소는
  `OnDetached` 때 이미 없다. 그래서 `NameTable`·`ScriptRegistry` 와 같은 `Local`/`Get`/`Bind` 모양의 프로세스 저장소를 Tier S `JBroRuntime` 에 두었다
  (차원 무관 - 3D 텍스트도 같은 것을 쓴다). D-51 은 그대로다: 스크립트는 저장소에 직접 쓰지 않고 `IText2DSystem`(호스트 코드)을 거친다.
  정한 것: (a) `TextId{index, generation}` 의 코덱은 파일·인스펙터에 글자로 적고, `FromText`·`Assign` 은 **받는 쪽의 칸에 글자를 쓴다**(칸이
  없으면 새 칸) - 복사된 컴포넌트가 한 칸을 나눠 갖지 않는다. C++ 복사로 같은 칸을 가리키게 된 둘 사이의 `Assign` 은 받는 쪽에 새 칸을 준다.
  칸은 `Text2D::OnDetached` 에서 돌려준다. (b) 캔버스 파일의 YAML 은 값을 이스케이프하지 않고 여러 줄을 읽지 않으며, 따옴표를 벗긴 **뒤에**
  `[]`·`{}` 를 빈 컨테이너로 읽는다. 그래서 코덱이 `\` `\n` `\r` `\t` `"` 와 첫 글자의 `[`·`{` 를 이스케이프하고, 앞뒤 공백·작은따옴표로
  시작·이스케이프가 든 값은 큰따옴표로 감싼다. 코어 YAML 은 고치지 않았다(모든 파일에 번진다). 인스펙터 한 줄 칸에서는 `\n` 이 줄바꿈이다.
  (c) 판번호(`GetRevision`)가 변경 감지다. 기각: Framework2DSystem 의 캔버스별 저장소(위 두 사실), 컴포넌트마다 고정 버퍼(길이 제한, D-200 에서
  이미 기각), 코어 YAML 에 따옴표·이스케이프 더하기(영향 범위).

- **D-209. 태스크 관리자는 엔진과 에디터가 함께 쓰는 Tier E 커널 모듈 `JBroTask` 다.** (2026-09-26) Updates: D-208.
  사용자가 정했다. 새 엔진에는 태스크 관리자가 없고 스레드를 쓰는 자리마다 `std::thread` 를 따로 든다. 에디터 로딩(D-208)·게임의 비동기 로드·
  미리 읽기 워커가 모두 같은 워커 풀을 부르므로, 에디터 안에 로딩 관리자를 따로 세우지 않고 엔진 쪽 모듈 하나로 둔다 - 기존 엔진도
  `CTaskManager` 하나를 에디터와 엔진이 함께 썼다. 이름은 기존 `Core/Task` 에서 접두사만 뗀다. Tier E 인 까닭은 워커가 `SafePtr` 를 못 만지는
  계약을 스크립트 작성자에게 넘기지 않기 위해서다. 웹은 워커 없이 메인 스레드에서 차례로 돈다. 오디오 스트리머와 파일 감시 스레드는 옮기지 않는다.
  D-208 의 "로딩 관리자" 는 이 `TaskManager` 이고, 에디터는 그 위에서 현황표 그리기와 알림 연결만 맡는다.

- **D-208. 에디터의 로딩은 비동기다 - 로딩 관리자가 워커 스레드를 소유하고, 로드 태스크를 등록받아 현황표로 보인다.** (2026-09-26)
  사용자가 정했다. 툴마다 로딩을 따로 만들면 연출도 멈춤도 제각각이 된다. 패널·툴·외부 에디터는 로드 태스크를 등록만 하고,
  관리자가 워커에서 돌린 뒤 메인 스레드에서 마무리한다(워커는 POD 만, `SafePtr`·풀은 메인, D-54). 사용자는 등록된 태스크를 목록으로
  늘어놓은 현황표에서 이름·상태·진행률을 본다. 워커 수·취소·실패 알림·현황표 자리는 남은 일(공용 "에디터 공용 기반" 4·10·13 번)에서 정한다.
  같은 날 사용자가 더 정했다: 워커는 여러 개다. 진행률은 등록 때 받는 `numSubTasks`(기본 1)와 워커가 올리는 원자 `succeededSubTasks` 로 센다 -
  등록하는 쪽이 개수를 미리 안다. 태스크는 결과(상태 + 상세 실패 사유)를 내고 콜백이 메인 스레드에서 받는다. 묶음 안의 순서는 순서대로·병렬 중
  고른다(기존 엔진 `Core/Task` 에는 이 설정이 없었다). 현황표는 관리자가 아는 `TaskGroup` 을 공용 그리기 하나로 보인다.
  이어서 확정: 실패·취소는 우측 하단 알림과 로그로 알리고 성공은 태스크가 원할 때만 알린다. 순서는 묶음 단위만 두고 태스크 사이 의존은 개발자가
  묶음을 나눠 조정한다. 이름은 기존 엔진 `Core/Task` 를 접두사만 떼어 잇는다(`TaskManager`·`TaskGroup`·`Task`·`TaskState`).

- **D-207. 2D 프로젝트의 스크립트는 모두 `GameScript2D` 에서 파생하고, 그것을 등록할 때 컴파일 시간에 검사한다.**
  (2026-09-25, [physics-plan.md](./physics-plan.md) §6, 사용자 확인) Updates: D-199 (5). 물리 시스템이 충돌·트리거 훅을 부르려면
  오브젝트에 붙은 스크립트가 `GameScript2D` 인지 알아야 한다. `Canvas` 는 차원을 몰라 스크립트를 `GameScriptBase*` 로만 모으고,
  프레임 경로에는 `dynamic_cast` 를 두지 않는다(§9). 사용자 지적대로 2D 프로젝트는 원래 2D 스크립트만 쓰므로, 빈 곳은 규칙이
  아니라 **그 규칙을 코드가 막지 않는 것**이었다 - 실제로 테스트용 스크립트 DLL(`Probe.cpp`)이 2D 문맥에서 `GameScriptBase` 를
  바로 파생하고 있었다. 정한 것: (1) 2D 스크립트 모듈의 등록은 `RegisterScriptType2D<T>`(`GameScript.h`)로만 하고, 그것이
  `static_assert(std::is_base_of_v<GameScript2D, T>)` 로 거절한다 - 음성 검사로 C2338 을 확인했다. 사용자 스크립트가 호스트에
  들어오는 길은 모듈의 등록 하나뿐이다(`Canvas` 는 Tier E 라 스크립트가 직접 붙일 수 없다). (2) 물리는 스크립트를
  `static_cast<GameScript2D*>` 로 부른다 - 표시 필드도 RTTI 도 쓰지 않고 `GameScriptBase` 의 모양은 그대로다.
  (3) D-199 (5) 의 `OnTriggerEnter`·`OnTriggerExit` 를 더해 `GameScript2D` 의 가상 함수 표가 바뀌었으므로
  `Framework2DServiceContextAbiVersion` 을 2 로 올렸다(D-28, 옛 2D 스크립트 DLL 은 로드가 거절된다). 트리거 훅도 `Collision2D` 를
  받고 point·normal 은 0 이다 - 구조체 모양은 바뀌지 않는다. (4) 3D 스크립트는 지금처럼 `GameScriptBase` 에서 파생한다 -
  3D 캔버스에서는 2D 물리가 돌지 않는다. 기각: `GameScriptBase` 에 차원 표시 4 바이트(모양과 ABI 가 함께 바뀐다),
  `ScriptTypeInfo` 에 훅 정보(Canvas·등록표·정적 부착 길을 모두 거친다), 재구축 때의 `dynamic_cast`(DLL 경계를 넘는 RTTI).
  (처음 D-203, 다음 D-206 으로 적었으나 두 번 다 같은 날 오디오 결정과 겹쳐 D-207 로 옮겼다.)

- **D-204. 구현을 마친 남은 일은 지우지 않고 취소선으로 긋고, 언제·어디서 고쳤는지 붙인다.** (2026-09-26)
  사용자가 요청했다. 항목을 지우면 무엇을 했는지와 어디를 보면 되는지가 함께 사라진다. `[완료]` 태그만 붙이던 관례를 대신한다 -
  이미 `[완료]` 로 남은 항목은 손대지 않고, 이후에 끝나는 항목부터 적용한다. 형식은 `~~항목~~ → 완료 날짜 · 커밋 · 파일(함수)` 이다.
  `todo.md`·`todo-2d.md`·`todo-3d.md` 와 계획서의 체크리스트에 똑같이 쓴다. ProjectRule §1 에 같은 규칙을 적었다.

- **D-210. 오디오 10 단계: 버스 사슬에 EQ·디스토션·코러스·피치 시프트·컴프레서를 더하고, 출력의 잘라 내기를 리미터로 바꾼다.**
  (2026-09-26, [audio-plan.md](./audio-plan.md) §3-10, 사용자 요청 "남은 이펙터도 추가해 완전히") Updates: D-202(네 칸 고정 사슬).
  정한 것: (1) 사슬의 차례는 고역 차단 → 저역 차단 → **3 대역 EQ**(낮은 선반·가운데 봉우리 Q 1·높은 선반, RBJ) → **디스토션**(tanh,
  가득 찬 소리는 가득 찬 채로 두게 tanh(이득)으로 나눈다) → **코러스**(12 ms + 깊이만큼 흔들리는 지연, 오른쪽은 1/4 주기 늦춤) →
  **피치 시프트**(50 ms 창 두 탭·삼각 창, 빠르기는 그대로) → 메아리 → 잔향 → 원음 양 → **컴프레서**(채널 최대의 어택·릴리스
  추종, 넘친 만큼 × (1 - 1/비율)) → 사용자 처리기 → 음량·더킹. (2) 칸마다 기본값이면 건너뛴다 - 이득 0 dB·세기 0·섞는 양 0·
  반음 0·비율 1. 값은 원자 변수, 계수는 오디오 스레드가 바뀐 것을 보고 짓고, 코러스·피치의 지연선은 처음 켤 때 메인 스레드가
  잡는다(D-202 와 같다). (3) **출력 리미터**(기본 켬, 천장 0.98): 프레임의 가장 큰 채널이 천장을 넘으면 그 순간 줄이고 0.1 초에
  걸쳐 1 로 되돌린다. 넘지 않으면 고리를 건너뛴다. 그 뒤의 1 에서 자르기는 안전판으로 남는다. `Stats::lastPeak` 는 리미터 앞의
  값이라 넘친 것이 미터에 보인다. `AudioMixer::SetOutputLimiter`. (4) `.jproject` 의 새 키(`EqLowHz`·`EqLowGain`·`EqMidHz`·`EqMidGain`·
  `EqHighHz`·`EqHighGain`·`Distortion`·`DistortionMix`·`ChorusMix`·`ChorusRate`·`ChorusDepth`·`PitchShift`·`CompRatio`·`CompThreshold`·
  `CompAttack`·`CompRelease`·`CompMakeup`)는 기본값과 다를 때만 적힌다. 프로젝트 설정의 "이펙트" 는 사슬의 차례로 늘어놓는다.
  컴프레서가 줄인 양은 `GetBusGainReduction` 이다. 기각: 앞을 내다보는(lookahead) 리미터(지연이 는다 - 게임의 효과음은 늦으면
  안 된다), 보이스마다의 이 칸들(D-202 와 같은 까닭).

- **D-206. 오디오 9 단계: 다시 꽂힌 장치로 되돌아가기, 버스 사용자 처리기, 웹 자동 재생의 실측, 실제 스피커 시험은 켤 때만.**
  (2026-09-26, [audio-plan.md](./audio-plan.md) §3-9) Updates: D-203(9)·(11), D-202 `[열림]` 사용자 이펙트.
  정한 것: (1) **장치 알림**: `IPlatform::TakeAudioDevicesChanged`(기본 거짓). Windows 는 `IMMNotificationClient` 를 **제 스레드의
  멀티스레드 아파트**에서 등록한다 - 메인 스레드의 COM 방식(파일 대화상자의 STA)과 섞이지 않는다. 알림은 원자 표지 하나다.
  호스트는 고른 장치가 없어 기본으로 떨어져 있을 때만 이 표지를 보고, 서면 고른 장치를 다시 연다(옛 장치를 멈춘 뒤 새 것을 켠다).
  목록을 매 프레임 읽지 않는다. (2) **버스 사용자 처리기**: `AudioMixer::SetBusProcessor(버스, 콜백, user)` - 사슬의 끝(잔향 뒤,
  음량 앞)에서 오디오 스레드가 부른다. 떼기(또는 바꾸기)는 오디오 스레드가 그 처리기를 부르는 중이면 그 한 번이 끝날 때까지
  기다린다(`inProcessor` 를 먼저 세우고 읽는 순서, seq_cst). 그래서 **돌아온 뒤에는 옛 처리기가 불리지 않고** 그 코드를 곧 내려도 된다.
  **스크립트 DLL 에는 열지 않는다**: 핫 리로드가 DLL 을 내리는 동안 오디오 스레드가 부를 수 있고, 스크립트 코드가 오디오 스레드의
  규칙(할당·잠금 금지)을 지킨다고 믿을 수 없다 - 엔진·호스트 코드의 확장점이다. (3) **웹 자동 재생 실측**: 엔진의
  `MiniaudioAudioOutput` 을 Emscripten(emsdk, `C:\emsdk`)으로 빌드해 브라우저에서 열었다. 자동 재생을 허락하는 브라우저는
  `unlocked` 알림 없이 곧바로 당겼고, 알림만 기다리던 `IsWaitingForUserGesture` 가 소리가 나는 동안에도 참으로 남았다(96,256
  프레임을 당긴 뒤에도 참). 고친 것: 장치가 한 번이라도 당기면 거짓이다. 막는 브라우저는 입력 전에 당기지 않으므로 그때는 참이다.
  누름 한 번에 `unlocked` 가 와서 거짓이 되는 것도 보았다. (4) **실제 스피커를 여는 시험은 `JBRO_AUDIO_DEVICE_TEST=1` 일 때만
  돈다**: 무음이어도 장치를 여닫는 순간 "딱" 소리가 나고, 여러 세션이 시험을 거듭 돌리는 기계에서 사용자가 불편을 말했다.
  장치 쪽을 고친 뒤에 켜고 돌린다. (5) **막는 브라우저**: 입력 전의 `AudioContext` 를 멈춘 채 시작시키고 입력 전의 `resume()` 을
  거절하는 페이지(Chrome 정책의 모양)로 무음 실측했다 - 입력 전 3 초 동안 당긴 프레임 0·"기다림" 참, 누름 한 번에 풀려 당기기 시작.
  (6) **오디오의 웹 컴파일**: 오디오 파일 전부(`JBroAudio`·`JBroAudioTypes`·`AudioDecoder`·`Audio2DSystem`·`Audio3DSystem`)가
  Emscripten 으로 컴파일된다. 막던 둘을 고쳤다 - 둘 다 64 비트 MSVC 의 결과는 바뀌지 않는다: (a) 스크립트 DLL 경계 구조체의 크기
  단언(`PropertyInfo.h`·`ScriptModule.h`)은 64 비트에서 잰 값이라 `sizeof(void*) != 8 ||` 를 앞에 붙였다 - 웹(wasm32)은 포인터가
  4 바이트이고 DLL 경계가 없다. (b) `JBRO_FIELD` 의 이름 뽑기가 MSVC 의 `__FUNCSIG__` 만 알았다 - clang 은 `__PRETTY_FUNCTION__`
  (`... [MemberPointer = &T::name]`)의 마지막 `]` 앞에서 자른다. `[열림]` 웹 호스트 전체(렌더러의 웹 백엔드·`WebPlatform` 의 창과 입력)는
  오디오가 아니라 엔진의 웹 이식이다.

- **D-205. 오디오 8 단계: 버스 음량은 이펙트 노드 끝의 램프다 - 페이드·클릭 없는 음소거·더킹. 클립마다 트림.**
  (2026-09-26, [audio-plan.md](./audio-plan.md) §3-8) Updates: D-197 §5 기존 백로그, D-202(음량은 사슬 앞의 그룹 음량이었다).
  까닭: 그룹 음량(`ma_sound_group_set_volume`)은 곧바로 바뀌어 음량·음소거·솔로를 바꾸는 순간 딸깍 소리가 났고, 페이드를 걸
  자리가 없었다. 정한 것: (1) 버스 음량·음소거·솔로의 결과는 버스 이펙트 노드의 **끝**에서 샘플마다 곧게 옮겨 가는 이득이다
  (기본 10 ms). 그래서 음량은 이펙트 뒤에 걸린다 - 음소거하면 메아리·잔향의 꼬리도 멎고, 센드는 음량 뒤의 소리다. 그룹 음량은 1 로 둔다.
  (2) `SetBusVolume(버스, 음량, 페이드 초)`, 스크립트 `AudioService::FadeBusVolume`. (3) **더킹**: 버스가 다른 버스(트리거) 노드의
  지난 블록 봉우리를 읽어 0.01 을 넘으면 `DuckAmount` 만큼 20 ms 에 줄고 `DuckRelease` 초에 돌아온다. 버스 노드는 믹서의 고정
  배열에 있어 트리거 버스를 내려도 읽는 메모리는 산다. `.jproject` 의 `DuckBy:`·`DuckAmount:`·`DuckRelease:`(기본 0.3 은 적지 않음).
  (4) **트림**: `Audio.ImportOptions.gain`(0..4)이 보이스 음량에 곱해진다 - 녹음 크기는 에셋에서, 연출은 컴포넌트에서.
  기각: 스냅숏 에셋(버스 몇 개의 `FadeBusVolume` 이면 된다), `PlayOneShot` 이 핸들을 돌려주기(D-197 - 멈출 소리는 `AudioSource`
  로 둔다), 재생 마커 콜백(스크립트가 `GetTime` 을 본다), 자동 라우드니스 정규화(LUFS 를 재어 바꾸면 파일마다 결과가 달라진다 - 트림을 손으로 둔다).

- **D-203. 오디오 7 단계: 버스 중첩·센드·솔로·미터, 보이스 필터, 디스크 스트리밍, 장치 고르기와 되살리기, 포커스 정책.**
  (2026-09-26, [audio-plan.md](./audio-plan.md) §3-7) Updates: D-197(§2.2 "디스크 스트리밍은 `[열림]`", §2.4 "버스는 Master 아래 한 층"),
  D-202(`[열림]` 보이스 단위 이펙트 → 필터 두 칸). 정한 것:
  (1) **버스 부모**: 목록에서 앞에 있는 버스만 부모가 된다(파일의 차례가 곧 만드는 차례다). 그룹 → 이펙트 → 부모 그룹. `Parent:`.
  (2) **센드**: 버스 이펙트 노드의 둘째 출력(음량·이펙트 뒤)이다. 양은 miniaudio 출력 버스 음량(원자)이다. 부모·센드를 따라
  보내는 버스에 되돌아 닿는 센드는 거절한다(그래프가 돌면 오디오 스레드가 멈춘다). `Send:`·`SendLevel:`. 받는 버스는 새 칸
  `Dry`(원음 양, 기본 1)를 0 으로 두면 젖은 소리만 낸다 - 공용 잔향 버스.
  (3) **솔로**: 저장하지 않는 믹싱 상태다. 솔로 버스·그 자식·그것들이 센드로 보내는 버스·그 모두의 조상만 들리고, 버스의 음량·
  음소거 값은 바뀌지 않는다. 버스를 다시 세워도 이름으로 되살린다. 에디터 통계 창의 버스마다 칸이다.
  (4) **미터·스펙트럼**: 버스 이펙트 노드가 블록마다 최대 절댓값을 원자로 남긴다. `Render` 가 최근 4096 샘플(채널 평균)을 링에
  쓰고 메인 스레드가 2048 점 FFT(한 창)로 30 Hz~나이퀴스트를 로그 간격 칸으로 나눈다(-72..0 dB → 0..1). 통계 창에 선다.
  (5) **보이스 필터**: 보이스마다 초기화 때 만든 필터 노드(저역·고역 통과)를 켤 때만 소리 → 필터 → 버스로 잇는다 - 끈 보이스는
  비용이 없다. `AudioSource.lowPass`·`highPass`(재생 중에 바뀐다). 기각: 보이스마다 메아리·잔향(DSP 가 보이스 수만큼, D-202 와 같다).
  (6) **출력 이득**: `SetOutputGain(g, 초)` 가 장치로 가기 직전에 곧게 옮겨 간다(클릭 없음). 포커스 정책이 쓴다.
  (7) **디스크 스트리밍**: `AudioImportMode::StreamFromDisk`. 에셋은 경로와 헤더의 형식만 든다. 믹서의 스트리머 스레드 하나가
  자리(기본 8)마다 링(기본 1 초)을 채우고 오디오 스레드는 링만 읽는다 - 원자 계수기 둘의 한 명씩 큐다. 위치 옮기기는 "여기부터
  새 소리" 번호(에폭)로, 되풀이는 스트리머가 파일을 처음으로 돌려서 한다. 파일은 `IPlatform::OpenFileStream`(UTF-8, 공유 읽기)
  으로만 열고 miniaudio VFS 로 디코더에 넘긴다 - D-112 의 "파일은 플랫폼이 연다" 를 지킨다. 링은 그 자리를 처음 쓸 때 메인
  스레드가 한 번 잡는다. 기각: miniaudio resource manager(잡 스레드·자체 할당을 들여온다, `MA_NO_RESOURCE_MANAGER`), 오디오
  스레드에서 파일 읽기. 웹은 파일 스트림이 없으므로 `Streaming` 을 쓴다.
  (8) **장치 고르기**: `IPlatform::EnumerateAudioOutputs`·`AudioOutputDesc::deviceName`. 없는 이름이면 플랫폼은 열지 않고 호스트가
  기본 장치로 연다(고른 이름은 남긴다). 장치를 바꿔도 믹서는 그대로이고 믹서의 형식으로 다시 연다 - miniaudio 가 바꾼다.
  `.jproject` 의 `AudioOutputDevice`(editorLocale 과 같은 까닭으로 프로젝트에 둔다), 스크립트 `AudioService::SetOutputDevice`.
  (9) **핫 언플러그**: 우리가 멈추지 않았는데 온 miniaudio `stopped` 알림이 `IAudioOutput::IsLost` 다. 호스트가 다음 프레임에
  닫고 다시 연다(고른 장치 → 기본), 못 열면 2 초마다 다시 시도한다. 기본 장치는 WASAPI 가 스스로 따라가고(`rerouted`) 이름만 새로 읽는다.
  (10) **포커스 정책**: `AudioMuteWhenUnfocused`(기본 거짓). 호스트가 창의 FocusLost/Gained 사건을 오디오 시스템에 알리고 0.2 초에
  걸쳐 줄이고 되돌린다. 스크립트 `SetMuteWhenUnfocused`. 오디오 시스템을 내리면 출력 이득을 1 로 돌린다(믹서는 프로세스 수명).
  (11) **웹 자동 재생**: miniaudio 의 Web Audio 백엔드가 첫 `touchend`·`click`·`keydown` 에서 스스로 푼다(원문 `miniaudio.unlock`).
  엔진은 `IsWaitingForUserGesture`(스크립트 서비스까지)로 알린다 - 게임은 "눌러서 시작" 을 띄운다. 웹 빌드가 스텁이라 실측하지 못했다.
  `[열림]` 고른 장치가 다시 꽂히면 되돌아가기, 웹 실측, 사용자 이펙트 노드.

- **D-202. 오디오 이펙트는 이펙트 에셋(`.jfx`)이 아니라 버스마다 고정된 사슬이다 - 저역 차단·고역 차단·메아리·잔향.**
  (2026-09-25, [audio-plan.md](./audio-plan.md) §3-6) Updates: D-197 계획서 §3-6("`.jfx` 이펙트 에셋과 보이스·버스 이펙트 체인").
  까닭: 게임이 실제로 쓰는 것은 "일시 정지 화면에서 배경음을 먹먹하게", "동굴의 잔향", "무전기 소리" 이고 전부 **버스 단위**다.
  `.jfx` 에셋은 새 에셋 타입·로더·임포트 화면·보이스마다의 노드 사슬을 부르고, 보이스마다 이펙트를 두면 보이스 수만큼 DSP 가
  곱해진다(기존 엔진 단계 6 이 "보이스별 중복 DSP 를 줄인다" 를 남은 일로 적은 자리). 정한 것: (1) 버스(Master 포함)마다 miniaudio
  사용자 노드 하나(`BusEffectNode`)가 그룹과 부모 사이에 선다. 차례는 고역 차단 → 저역 차단 → 메아리 → 잔향이고, 각 칸은 0 이면
  건너뛴다. (2) 값은 원자 변수이고 오디오 스레드가 처리 앞에 읽는다. 필터 계수는 오디오 스레드가 목표가 바뀐 것을 보고 다시
  짓는다(RBJ 2 차, miniaudio 필터의 `reinit` 은 스레드 안전하지 않다). (3) 메아리(최대 2 초)·잔향(Freeverb 짜임, 기존 엔진과 같다)
  버퍼는 그 칸을 **처음 켤 때 메인 스레드가 한 번** 잡아 원자 포인터로 넘긴다 - 그 뒤로는 켜고 끄고 고쳐도 할당이 없다.
  (4) 노드는 입력이 없어도 돈다(`MA_NODE_FLAG_CONTINUOUS_PROCESSING | ALLOW_NULL_INPUT`) - 소리가 멎은 뒤에도 꼬리가 운다.
  (5) `.jproject` 버스 항목에 `LowPass:`·`HighPass:`·`EchoDelay:`·`EchoFeedback:`·`EchoMix:`·`ReverbRoom:`·`ReverbDamping:`·
  `ReverbMix:` 를 **기본값과 다른 것만** 적는다 - 이펙트를 쓰지 않는 파일은 바이트 하나 바뀌지 않는다. (6) 스크립트는
  `AudioService::SetBusEffects`·`GetBusEffects`·`SetBusLowPass`, 에디터는 프로젝트 설정의 버스마다 접는 "이펙트" 마디다.
  기각: `.jfx` 에셋(위의 까닭), 보이스마다 사슬(DSP 가 보이스 수만큼), miniaudio 의 `ma_lpf_node` 등 내장 노드(파라미터를 바꾸는
  `reinit` 이 스레드 안전하지 않고 메아리·잔향을 따로 이어야 한다). `[열림]` 보이스 단위 이펙트, 센드/리턴 버스, 사용자 이펙트.

- **D-201. 오디오의 2~5 단계가 섰다 - 장치는 플랫폼이 주고, 에셋은 자료를 풀기 전에 알리고, 소스는 차원 무관한 상태 기계 하나를
  두 차원 시스템이 위치만 채워 부르며, 버스는 이름으로 적힌다.** (2026-09-25, [audio-plan.md](./audio-plan.md) §3-2~5)
  Updates: D-197·D-198(구현 세부). 정한 것: (1) `IPlatform::CreateAudioOutput` → `IAudioOutput`(miniaudio `ma_device`). `EngineConfig`
  는 믹서(`audioEnabled`, 기본 참)와 장치(`audioDeviceEnabled`, 게임 호스트·에디터만 참)를 따로 켠다 - 테스트는 장치 없이 믹서를
  당긴다. 내릴 때 장치 정지가 먼저다. (2) `AudioData` 는 CPU 자료이고 믹서가 빌린다. 그래서 `AssetSystem` 은 오디오 자료를 풀거나
  바꾸기 **직전에** `AudioReleaseCallback` 을 부르고, `System::AudioSystem` 이 그 클립의 보이스를 멈추고 등록을 내린다. 재로드는
  새 자료를 다 읽은 뒤에만 알린다. (3) 소스의 상태 기계(`playOnStart` 1 회·끄고 켜면 재무장·클립 교체·끝남과 클립 없음 구분·스크립트
  정지)는 `System::AudioSystem::UpdateSource` 한 곳이고, `Audio2DSystem`·`Audio3DSystem` 은 리스너와 위치만 채운다. 리스너가 없으면
  게임 카메라 자리에서 듣는다. (4) **2D 의 가까운 소리가 한쪽 귀로 꺾이지 않게** 소스를 리스너 앞 `panDistance` 깊이에 두고 거리
  감쇠를 같은 깊이만큼 넓힌다 - miniaudio 의 pan 은 원자가 아니라 재생 중에 쓸 수 없어서 공간화의 각도로 푼다. (5) 버스는
  `AudioBusName { NameId }` 이다. 메모리는 정수이고 파일·인스펙터는 이름 글자다(코덱). 스크립트가 글자로 주면 해시만 계산한다.
  (6) `.jproject` `AudioBuses` 는 기존 키 그대로이고, 부동소수는 **가장 짧게 왕복하는 글자**로 적는다(`%.9g` 는 `0.8` 을 바꾼다 -
  D-189 위반). 새 프로젝트는 `Music`·`SFX` 로 시작하고 버스 블록은 파일 끝에 붙는다(첫 줄은 `Version`). (7) 에디터: 인스펙터의
  `clipId` 는 오디오 에셋 목록(별명 `clip` → Audio), `bus` 는 프로젝트 버스 목록(없는 이름은 회색으로 남기고 Master 로 운다고
  알림), 오디오 에셋은 형식·길이·파형(누르면 그 자리부터)·재생/정지·반복 재생·임포트 옵션을 보인다. 다른 것을 고르면 미리 듣기가
  멈춘다. 프로젝트 설정에 오디오 갈래(버스 이름·음량·추가·삭제)가 섰다.
  기각: 2D 에서 pan 을 직접 쓰기(재생 중 경쟁), 버스를 번호로 적기(목록 순서를 바꾸면 모든 캔버스가 다른 버스로 간다), 버스를
  `String` 필드로(§10.4).

- **D-200. 2D 텍스트는 캔버스를 모르는 커널 `JBroText` 가 레이아웃하고, 글자마다 스프라이트 인스턴스로 그리며, 글자는 컴포넌트 밖 `TextStore` 에 둔다.**
  (2026-09-25, [text-plan.md](./text-plan.md) §6, 사용자 확인 "전부 권고대로 해") 기존 엔진 `Text2D` 를 이어받되 그쪽의 결함(계획서 §1.2:
  HarfBuzz 를 글자 묶음마다 불러 커닝·합자가 한 번도 적용되지 않음, 글자 단위 줄바꿈, 텍스트가 바뀔 때마다 GPU 버퍼 생성, 매 프레임
  문자열 전체 해시, 컴포넌트 주소 캐시 키, 렌더 시스템의 경계 되쓰기, 화면 픽셀 외곽선 폭과 SDF 퍼짐 초과 시 사각형)을 고친다.
  정한 것: (1) 컴포넌트는 `TextId`(번호 + 세대)만 들고 UTF-8 은 캔버스마다 하나인 호스트 소유 `TextStore` 가 든다 - D-51(컴포넌트에
  `String` 금지)에 예외를 두지 않는다. 스크립트는 `Text2DService::SetText(ref, const char*, length)` 로 바꾸고, 저장소 세대가 변경 감지다.
  (2) 1 판의 폰트 라이브러리는 stb_truetype(`ThirdParty/stb/stb_truetype.h`, ImGui 의 `imstb_` 사본은 쓰지 않는다). 커널 표면은 라이브러리와
  무관하게 닫는다. (3) 새로 두는 것: Tier E 커널 모듈 `JBroText`(face·커닝·줄바꿈·레이아웃·CPU 아틀라스, `JBroCore` 만 본다), 컴포넌트
  `Text2D`, 서비스 `Text2DService`, 에셋 타입 `Font`, `TextStore`. `Text2DSystem`(Framework2DSystem)은 어댑터이고 경계는 `InstanceId` 키 캐시가
  들며 컴포넌트에 되쓰지 않는다. (4) 글자 하나가 `SpriteRenderItem` 하나다. 1 판은 `Bitmap`(RGBA8 `(255,255,255,커버리지)`)이라 지금 스프라이트
  셰이더로 그려지고 렌더러를 고치지 않는다. `Sdf` 와 외곽선(폭은 글자 픽셀, 퍼짐으로 자름)은 4 단계. 렌더 패스 그래프는 선행 조건이 아니다.
  (5) `wrapMode` 기본은 `Word`(한글도 어절), `Character` 를 고를 수 있다. (6) 폰트 패밀리·`FontStyle`·패밀리 안 폴백은 1 판에서 뺀다 -
  `Font` 에셋 하나 = face 하나, 폴백은 프로젝트의 순서 있는 폰트 목록 하나. 기각: FreeType + HarfBuzz 로 시작(범위가 한글·라틴이고 기존도
  HarfBuzz 의 값어치를 쓰지 못했다), 텍스트마다 메시(인스턴싱 렌더러에서 GPU 할당만 는다), 텍스트 전용 제출 목록(같은 레이어 안에서
  스프라이트와 섞어 정렬할 수 없다), 컴포넌트 안 고정 버퍼(길이 제한).

- **D-199. 2D 물리는 캔버스를 모르는 커널 모듈 `JBroPhysics2D` 에 두고, 오목 폴리곤은 볼록 조각을 자식 도형으로 다룬다.**
  (2026-09-25, [physics-plan.md](./physics-plan.md) §5, 사용자 확인) 기존 엔진 물리를 이어받되 그쪽의 오목 폴리곤 결함 여섯(계획서
  §1.2: 도형 중심으로 법선 뒤집기, 통짜 오목 도형으로 접촉점 클리핑, 중심 기준의 면 바깥 판정, 절댓값 넓이의 관성, 회전 중심과
  적분 중심의 어긋남, 조각 결과를 하나로 줄이기)을 고친다. 정한 것: (1) 새 Tier E 모듈 `JBroPhysics2D` - 월드·바디·도형·브로드페이즈·
  좁은 판정·솔버·질의·기하. `JBroCore` 와 `JBroFramework2D` 의 `Math2D.h` 만 보고 컴포넌트·`Canvas` 는 모른다. `Physics2DSystem` 은
  어댑터가 된다. (2) `Collider2D` 에 `points`(`Array<Vector2>`)를 더한다. 도형별 컴포넌트로 나누지 않는다. 조각 같은 파생 자료는
  컴포넌트가 아니라 커널이 든다. (3) 오목 도형은 정리·검증(자기 교차 거절) 뒤 귀 자르기 + 병합으로 볼록 조각(8 점 이하)을 만들고,
  조각 하나가 자식 도형이다. 법선은 조각의 면에서만 나오고 도형 중심으로 뒤집지 않는다. (4) 마찰·반발·레이어·마스크는 넷 다
  `Collider2D` 필드다. (5) 스크립트 훅은 `OnTriggerEnter/Exit` 를 더하고 Stay 는 두지 않는다 - 훅은 차후 더 늘린다.
  (6) 질의 확장(`RaycastAll`·`OverlapPoint`·`OverlapCircle`·`CircleCast`·`BoxCast`·레이어 마스크)은 **후순위지만 구현한다**
  (4 단계 뒤의 별도 단계). 기각: `JBroFramework2DSystem` 안에 두기(커널을 캔버스 없이 잴 수 없다), 통짜 오목 판정 고쳐 쓰기.

- **D-198. 오디오 믹서는 `ma_engine` 을 `AudioMixer` 안에 두고, 믹서 API 는 메인 스레드에서 miniaudio 를 바로 부른다.**
  (2026-09-25, [audio-plan.md](./audio-plan.md) §1.5) Updates: D-197 (1)·(3). D-197 을 devil 로 세 번 검증한 결과다(사용자 요청).
  D-197 이 "직접 믹서" 의 근거로 든 넷 중 셋이 miniaudio 원문(v0.11.25)에서 틀린 것으로 드러났다: `ma_engine` 도 `noDevice` +
  `ma_engine_read_pcm_frames` 로 오프라인 테스트가 되고, `ma_node_attach_output_bus` 는 재생 중에도 스레드 안전해서 버스를 바꿀 수
  있으며(기존 엔진 주석 "못 바꾼다" 를 확인 없이 옮겼다), 기존 UAF 의 원인은 `ma_engine` 이 아니라 호출자에게 `OwnerPtr` 를 넘긴 래퍼
  설계였다. 직접 짜면 페이드·예약 재생·도플러·원뿔을 다시 만들어야 한다. 그리고 `ma_node_uninit` 은 오디오 스레드가 그 노드를 다
  읽을 때까지 기다린 뒤 돌아오고(7.2 절), 볼륨·피치·위치·방향·속도는 원자 변수다. 정한 것: (1) `ma_engine`(noDevice, 리소스 매니저
  끔)은 `AudioMixer` 의 private 이고 miniaudio 헤더는 `JBroAudio` 의 `.cpp` 만 본다 - D-60 의 "감싼 두 번째 표면" 이 아니라 RHI 와 같은
  엔진 경계다. 핸들·보이스 풀·`IPlatform` 출력(콜백이 `ma_engine_read_pcm_frames`)은 D-197 그대로다. (2) 명령·상태 링과 퇴역 큐는
  두지 않는다. 믹서 API 는 메인 스레드 전용이고 miniaudio 를 바로 부른다. 클립은 그 클립의 보이스를 `ma_sound_uninit` 한 뒤 바로 푼다.
  (3) **재생 중에는 원자 값만 쓴다.** 거리·감쇠·rolloff·원뿔·도플러 계수는 평범한 `float` 라 보이스가 멈춰 있을 때(`Play` 의
  `ma_sound_start` 전)만 쓰고, 믹서 API 가 `Set*` 과 `AudioPlayDesc` 로 나눠 타입으로 막는다. (4) `ma_sound_init_ex`·디코더의 할당은
  믹서의 고정 할당기로 받는다 - 넘치면 `Play` 가 실패한다. (5) 같은 검증의 2·3 회차: 3D 에서만 뜻이 있는 소스 필드(원뿔)는 공용
  `AudioSource` 에 넣지 않고, 임포트 옵션은 "`Mode` 하나" 가 아니라 "파일의 속성만"(정규화 게인·루프 지점은 에셋 몫)으로 적는다.
  기각: 직접 믹서 유지(근거가 무너졌고 기능을 다시 만든다).

- **D-197. 오디오는 믹서를 직접 쓰고 miniaudio 는 부품만 가져다 쓴다. 보이스·버스는 번호로만 나가고, 스레드 사이에는 POD 명령만
  오간다. 소스는 차원 무관 `AudioSource`, 리스너는 차원별이다.** (2026-09-25, [audio-plan.md](./audio-plan.md))
  **(1)·(3) 은 D-198 이 고쳤다** - 믹서는 내부 `ma_engine` 이고 명령 링은 없다.
  지금 엔진에는 오디오가 없다(`AssetType::Audio` 와 확장자 매핑만 있다). 기존 엔진은 `ma_engine` 래퍼 `IAudioDevice` 가
  `OwnerPtr<IAudioPlayer/Bus/Effect>` 를 호출자에게 넘기는 구조였고, 그 때문에 종료 크래시·자식 UAF(단계 1·2 에서 "디바이스가
  자식을 추적" 으로 고침), Freeverb 파라미터 경쟁(미해결), 재생 중 버스 변경 불가, 미리 듣기용 두 번째 장치를 겪었다. 소리가 난
  경로는 파일 경로 + 전체 디코드 하나뿐이었다(계획서 §1). 정한 것: (1) 믹싱은 우리 `AudioMixer` 가 한다. `ma_engine`·노드 그래프·
  리소스 매니저는 쓰지 않고 `ma_device`·`ma_decoder`·`ma_linear_resampler`·`ma_spatializer`·필터만 쓴다. 그래서 장치 없이
  `Render` 를 당겨 **결정적인 오프라인 테스트**가 된다. (2) 보이스·버스·클립은 믹서가 소유하는 고정 풀이고 밖에는 index+generation
  핸들만 나간다 - 호출자가 쥐는 오디오 객체가 없으므로 수명 추적이 필요 없다. (3) 메인 → 오디오 명령 링, 오디오 → 메인 상태 링(SPSC,
  POD). 오디오 스레드는 할당·잠금·파일 I/O·엔진 객체 접근을 하지 않고, 클립 메모리는 오디오 스레드가 놓았다고 알린 뒤 메인이 푼다.
  (4) 출력 장치는 `IPlatform::CreateAudioOutput` 이 준다(D-122 의 소켓과 같은 규약, 기본 null). 장치는 프로세스에 하나이고 에디터
  미리 듣기는 같은 믹서의 전용 버스다. (5) 재생 컴포넌트는 차원 무관 `Component::AudioSource` 로 새 Tier S 모듈(`JBroAudioTypes`,
  `Service::AudioService` 도 여기)에 한 번 두고, 리스너는 `Component::AudioListener2D`(뒤에 3D)로 각 Framework 에 둔다. 위치는 각 차원의
  시스템(`Audio2DSystem`)이 자기 Transform 에서 채운다. 버스는 `.jproject` `AudioBuses`(기존 키)이고 컴포넌트는 `NameId` 로 가리킨다.
  (6) 스트리밍은 압축 바이트를 메모리에 두고 재생하며 디코드한다 - 파일은 `IPlatform` 으로만 연다(§2). (7) 스크립트는 값 서비스만
  보고 D-37 확장 블록으로 받는다 - 기존 `Script.Audio`(장치 직접 노출)는 §5 위반이었다.
  기각: `ma_engine` 래핑(기존 방식 - 위 문제를 다시 다뤄야 한다), 소스를 차원별로 둘로(`AudioSource2D`/`3D` - 자료에 차원 의미가 없다),
  공용 소스를 `JBroRuntime` 에(런타임 뼈대에 기능 도메인이 섞인다). 같은 날 정한 것: (8) 오디오 에셋의 임포트 옵션은 디코드 방식 `Mode` 하나다. 볼륨·루프·거리·버스 같은 재생 파라미터는
  컴포넌트에만 둔다 - 기존 엔진은 둘 다에 같은 이름을 두어 우선순위를 끝내 정하지 못했다. (9) 모듈 이름은 `JBroAssetTypes`·`JBroAsset`
  관례대로 `JBroAudioTypes`(Tier S)·`JBroAudio`(Tier E)이고 어댑터 모듈은 따로 두지 않는다. (10) 보이스 상한 기본값은 64(기존과 같다).
  (11) 기존 캔버스·메타의 오디오 자료는 이식하지 않는다 - 이 엔진으로 만든 오디오 콘텐츠가 없다.
  **아직 코드는 없다.** 단계는 계획서 §3(믹서 뼈대와 오프라인 렌더 → 출력과 에셋 → 2D 컴포넌트와 시스템 → 스크립트 서비스 → 에디터 →
  이펙트와 3D).

- **D-196. 에셋 브라우저가 이름·종류·수정한 날짜로 늘어놓고, 목록 보기에 열이 선다.** (2026-09-25)
  기존 에디터의 소스 이름을 대조표와 기계적으로 견주다 `AssetBrowserUtils::FileTimeToTimeT` 가
  걸렸다. 쓰임을 따라가니 기존 브라우저에는 **정렬 기준 칸**(이름·종류·수정한 날짜)이 있었고,
  목록 보기는 **머리줄이 고정된 네 열 표**(이름·종류·수정한 날짜·GUID)였다. 우리는 경로순 하나뿐이고
  한 줄에 `이름  종류` 만 찍었다 - 방금 고친 파일을 찾으려면 목록을 훑어야 했다.
  - 정렬 칸은 `Widget::EnumCombo` 다(도구줄의 보기 단추 옆). 라벨은 붙이지 않고 마우스를 올리면
    `정렬 기준` 이라고 말한다(§11.2). 날짜순은 **최근 것이 위**이고, 셋 다 마지막에 이름으로
    갈라 같은 종류·같은 시각끼리 차례가 흔들리지 않는다. 폴더는 늘 이름순으로 먼저 온다.
  - **줄은 그대로 둔다.** 표로 바꾸면 줄의 아이디가 바뀌어 끌어 놓기·범위 선택과 그것을 재는
    테스트가 전부 흔들린다. 대신 줄 안에 열을 맞춰 그리고, 머리줄이 같은 자리를 쓴다
    (`ListColumns` 한 곳). 이름이 길면 종류 칸 앞에서 잘린다.
  - 날짜는 `IPlatform::GetFileWriteTime`(새 읽기 전용 질의, `FileExists` 옆)으로 읽고, 날짜와
    아이디의 글자는 **레지스트리가 바뀔 때만 한 번** 짓는다 - 매 프레임 글자를 짓지 않는다(§7,
    기존도 `ModifiedTimeText` 를 캐시했다).
  회귀 테스트는 **마우스로만** 고른다 - 콤보를 눌러 열고 줄을 눌러 고른다(키보드 테스트가 흔들렸다).
  이름순 `abcm`, 날짜순 `bamc`, 종류순 `mabc` 로 셋이 모두 다른 차례가 되게 파일과 수정 시각을 짰다.
  열은 **픽셀로** 잰다: 줄의 날짜 자리와 아이디 자리에 줄 배경과 다른 픽셀이 있어야 한다.
  처음 재는 방식이 둘 다 틀렸다 - `findRow` 가 돌려주는 y 는 줄의 윗가장자리라 위아래로 잰 띠가
  글자를 비껴갔고, 절대 밝기 문턱은 흐린 글자를 26 픽셀밖에 못 잡았다. 1024 폭 창에서는 아이디
  열이 칸 끝에 몇 글자만 걸려 빠져도 알 수 없었으므로 이 테스트만 1600 폭으로 띄운다.

- **D-195. 규칙을 지키는지 보는 검사가 목록이 아니라 훑기로 본다.** (2026-09-24)
  D-190 이 고친 구멍 - "감시 테스트가 `Source/Panel` 만 읽어 위젯 계층 규칙이 조용히 안 지켜졌다" -
  은 **고친 방식 때문에 다시 열려 있었다.** 폴더 둘과 파일 다섯을 손으로 적어 넣었으므로,
  그 뒤에 생긴 소스는 아무도 보지 않는다. 실제로 `Source/Command` 13 개와 `Source/Gizmo` 2 개를
  포함해 **26 개가 검사 밖**이었다. 목록이 낡는 것은 시간 문제이지 사고가 아니다.
  - 이제 `Modules/JBroEditor/Source` 아래를 훑고 `Widget` 만 뺀다(그 폴더가 곧 규칙이 거치라고
    말하는 층이다). 43 개를 읽고, 규칙이 깨졌던 두 파일(`EditorActions`·`EditorApplication`)은
    이름이 바뀌어 빠지지 않도록 따로 확인한다.
  - 음성 테스트: `Source/Command/LayerCommands.cpp` 에 `ImGui::Button(` 한 줄을 넣으면
    **옛 검사는 통과하고 새 검사는 그 파일 이름과 함께 실패한다.** 둘 다 실제로 돌려 확인했다.
  - 로컬라이징도 같은 병이었다. `TestTheShippedLocalesAgree` 는 "전부 세려면 목록이 둘이 된다"
    며 키 상수 **넷만** 짚어 보고 있었다. 헤더를 읽으면 목록은 하나뿐이다 -
    `TestEveryKeyIsDeclaredTranslatedAndUsed` 가 ① 선언한 키가 두 로케일에 다 있는지
    ② 로케일 파일의 키가 헤더에 선언되어 있는지 ③ 선언한 상수를 코드가 어딘가에서 부르는지를
    본다. 갈래 이름(`component_category.*`)만 예외다 - `EditorNames` 가 그 자리에서 짓는다.
    셋 각각을 어겨 보아 셋 다 잡히는 것을 확인했다.
  - 그 검사가 곧바로 잡은 것: `hierarchy.empty` 는 **아무도 부르지 않는 키**였다(레이어마다
    `hierarchy.layer_empty` 를 내므로 자리가 없다). 키와 번역 둘을 지웠다. 242 개가 남는다.
  - **두 번째 컴파일러로 헤더를 훑어 하나 더 나왔다.** `JBro/Types/SafePtr.h` 가 `std::forward`
    를 쓰면서 `<utility>` 를 넣지 않는다. MSVC 는 `<type_traits>` 가 딸려 들여 주어 174 개
    자기포함 검사가 전부 통과했지만, 헤더가 혼자 서지 못하는 것은 사실이고 검사는 그것을
    못 본다. 넣었다. 그 하나로 자기포함 검사 173 개 중 143 개가 g++ 로도 서고, 남은 30 개의
    실패 원인은 **전부 `Reflection/Field.h` 의 `__FUNCSIG__` 하나**다(고치기 전에는 173 개가
    전부 실패했다). 모듈 소스는 104/165 가 선다 - 나머지는 Windows·D3D·Vulkan 헤더다 -
    **두 번째 컴파일러가 실제로 값을 한다**는 실측이다. `Field.h` 에 비-MSVC 갈래를 두는
    일은 하지 않았다(리플렉션 코어를 이 자리에서 건드릴 일이 아니다). 열림으로 남긴다.
  - D-194 가 `Profiler::Push`·`Pop` 을 손으로 짝지었다. `ProfileScope` 가 바로 그 이유로 있는데
    쓰지 않았다 - 시스템이 던지면 `Pop` 을 건너뛰고 그 프레임부터 겹이 0 으로 돌아오지 않는다
    (`SystemScheduler::Initialize` 는 이미 시스템이 던지는 것을 전제로 쓰여 있다). 바꿨다.
  - `Localization.cpp` 가 파일 내용과 로케일 비교에 날 `std::string` 을 쓰고 있었다(§7).
    `String` 과 `std::strcmp` 로 바꿔 에디터 모듈에 날 `std::string` 이 남지 않는다.
  - **검증의 한계를 적어 둔다.** 이 작업은 Linux 컨테이너에서 했다 - MSVC 도 `dotnet` 도 없어
    `JBroEngine.slnx` 빌드와 `JBroTests` 를 **돌리지 못했다.** 대신 g++ 로 자기포함 훑기와
    고친 소스 둘의 구문 검사를 돌렸고, 새 검사 둘은 실제 트리를 상대로 따로 돌려 통과·음성
    둘 다 확인했다. **Windows 에서 빌드와 테스트를 한 번 돌려야 이 항목이 끝난다.**
  - **Windows 에서 마저 확인했다**(2026-09-25). `JBroEngine.slnx` 전체가 경고 없이 서고
    `JBroTests` 가 통과한다. 음성 검사 셋을 **MSVC 로 지은 `JBroTests`** 로 다시 돌렸다 - 소스를
    글자로 읽는 검사라 위반을 심고 실행 파일만 돌린 뒤 되돌렸다: `LayerCommands.cpp` 에
    `ImGui::Button(` 을 넣으면 그 파일 이름과 함께 실패하고, 선언만 하고 번역하지 않은 키와
    로케일에만 있는 키도 각각 실패한다. 되돌린 트리는 통과한다. 이 항목은 끝났다.
  - `[열림]` **키보드로 치는 테스트 둘이 가끔 실패한다.** 같은 확인에서 전체 테스트를 여섯 번
    돌려 둘이 실패했다: `E must switch to rotation…`(기즈모 단축키)와 `typing in the name field
    renames the object`(인스펙터 이름 칸). 둘 다 `PostMessage` 로 키를 보내고 틱 한 번 뒤에 결과를
    본다. 이름 칸 테스트는 **칸이 입력을 받는 상태가 된 것을 먼저 확인하게** 했다 - 전에는 실패가
    "이름이 안 바뀌었다" 로만 보였다. 그 확인은 통과한 채로 한 번 더 실패했으므로, 칸은 준비됐는데
    글자가 사라진 것이다.
    가설 둘을 세웠다. ① ImGui 는 **앱이 포커스를 잃는 프레임에 쌓인 글자와 눌린 키를 버린다**
    (`ClearInputKeys` 가 `InputQueueCharacters` 를 비운다) - 그런데 테스트 창은 숨겨져 있어 OS
    포커스가 오가지 않아야 하고 ImGui 뷰포트도 꺼져 있다. ② 플랫폼이 키 이벤트의 수정 키를
    `GetKeyState` 로 **실제 키보드 상태**에서 읽는다 - 그 순간 이 컴퓨터에서 누가 Ctrl 을
    누르고 있으면 `E` 는 `Ctrl+E` 가 되고 ImGui 는 Ctrl 이 눌린 글자를 넣지 않는다.
    **둘 다 증거가 없다.** 가르는 값(ImGui 프레임 수의 증가량, 칸의 실제 글자, 활성 아이디,
    포커스 창, `AppFocusLost`)을 **실패할 때만 찍도록** 두 테스트에 넣었고, 넣은 뒤로 여덟 번
    돌려 한 번도 재현되지 않았다. 다음에 실패하면 `[flake]` 줄이 원인을 가린다 - 그때 고친다.
    그때까지 뮤테이션 결과에서 **이 두 테스트의 메시지로 "잡혔다" 는 것은 믿지 않는다.**

- **D-194. 프로파일러가 시스템마다 나뉜다.** (2026-09-24)
  기존 CPU 프로파일러는 컴포넌트 풀(시스템)마다 순회 시간을 내고, 고른 풀의 상세를 보여 주었다.
  우리는 `Systems` 한 덩어리였다 - 느려졌을 때 숫자는 올라가는데 **어느 시스템 때문인지는
  아무것도 말해 주지 않았다.** 창은 있고 쓸모가 없었다.
  - 스케줄러가 시스템을 들일 때 `typeid(T).name()` 을 함께 든다. 그 포인터는 타입의 자료를
    가리켜 프로그램이 도는 동안 바뀌지 않으므로, **이름을 복사하지 않고 주소로 묶는**
    프로파일러의 요구를 그대로 만족한다 - 매 프레임 글자를 짓지 않는다(§7).
    `GameSystem` 인터페이스에 이름을 더하지 않았다: 프로파일링 때문에 공개 계약을 넓히지 않는다.
  - `Update` 와 `FixedUpdate` 둘 다 감싼다. 같은 이름 아래 합쳐지는 것은 기존도 같았고
    (풀의 총 순회시간), 한 프레임에 몇 번 돌았는지는 **부른 횟수** 칸이 말한다.
  - **줄이는 일은 스케줄러가 한 번에 한다.** 처음에는 창이 `EditorNames::DisplayTypeName`
    으로 줄였는데, 그 한 줄을 재는 것이 없어 뮤테이션이 살아남았다. 이름은 어차피 같은 글자
    **안쪽**을 가리키면 되므로(`class JBro::Camera2DSystem` 의 마지막 마디), 들일 때 한 번
    잘라 두면 주소는 그대로 안정하고 창은 받은 것을 그냥 적는다 - 자를 자리도 하나다.

- **D-193. 인스펙터의 에셋 칸에서 그 에셋을 에셋 브라우저로 찾아간다.** (2026-09-24)
  기존 `ImReferenceField` 에 `OnActivate` 가 있었고, 에셋 칸이 그것으로 "이 에셋 어디 있어" 를
  했다 - 브라우저가 그 폴더로 옮겨 가 그 줄을 골랐다. 우리에게는 그 길이 없었다.
  `RevealAsset` 은 이름이 비슷하지만 **탐색기를 여는 다른 일**이라, 에디터 안에서 찾는 데는
  도움이 되지 않는다.
  - **우클릭이다.** 기존은 더블클릭이었는데 우리 칸은 검색 드롭다운이라 첫 누름에 팝업이
    열리고 두 번째 누름이 그 위에 떨어진다 - 같은 일을 이 위젯이 허락하는 손짓으로 한다.
  - 브라우저는 경로 글자가 아니라 **아이디로** 찾는다(기존과 같다). 구분자 표기가 어긋나도
    안전하다. 닫혀 있으면 그리지 않으므로 여는 것은 에디터 쪽이 한다.

- **D-192. 엔진이 모르는 파일을 두 번 누르면 OS 가 연다.** (2026-09-24)
  기존 브라우저의 기본 열기 처리기는 `File::OpenFile` 을 불렀다. 우리는 그림과 캔버스만 알고
  나머지는 **아무 일도 하지 않았다** - 두 번 눌렀는데 반응이 없으면 고장으로 보인다.
  `IPlatform::OpenPathWithShell` 을 `RevealInFileBrowser` 옆에 둔다(성격이 같다). 열 프로그램이
  없으면 탐색기로 그 자리를 보여 준다.

- **D-191. 에셋 파일을 지우고 이름을 바꾼 것도 되돌아온다. 저장 여부는 문서마다 따로 센다.** (2026-09-24)
  기존 엔진에는 `EditorFileCommands` 셋(`CCreateFolderCommand`·`CRenamePathCommand`·
  `CDeletePathCommand`)이 있었다. 지운 것을 임시 휴지통으로 옮겨 두었다가 되돌리기로
  되살리고, 커맨드가 스택에서 밀려날 때 그 자리를 치웠다. **우리는 곧장 지웠다** -
  잘못 지운 파일은 그것으로 끝이었고, 우리 규칙(§11 "되살릴 값을 먼저 뜨지 못했으면
  지우지도 떼지도 않는다")도 지켜지지 않고 있었다.
  - `CreateAssetFolderCommand` · `MoveAssetCommand` · `DeleteAssetCommand` 가 섰다.
    옮기기와 이름 바꾸기는 같은 일이라 커맨드도 하나다(기존도 그랬다). `.jmeta` 는 늘 함께
    간다 - 두고 오면 되살릴 때 아이디가 달라지고 그 에셋을 가리키던 참조가 전부 풀린다.
  - **휴지통은 프로젝트 안 숨김 폴더(`.jbrotrash`)다**(사용자 확인). 같은 볼륨이라 옮기기가
    즉시 끝나고 중간에 실패할 자리가 없다 - 기존처럼 시스템 임시 폴더에 두면 프로젝트가
    다른 드라이브일 때 지우기가 통째 복사가 되고 큰 폴더에서 도중에 실패할 수 있다.
    에셋 폴더 **밖**이라 스캔과 파일 감시가 보지 않는다. 프로젝트를 열고 닫을 때 치운다.
  - **캔버스를 더럽히지 않는다.** 되돌리기는 같은 Ctrl+Z 하나지만, 저장 여부는 문서마다
    따로 센다(`EditorCommandManager::AssetDatabase`). 기존도 `documentKey` 로 같은 나눔이었고
    에셋 브라우저가 `"__AssetDatabase"` 를 넘겼다. 파일 이름을 바꿨다고 캔버스가
    "저장 안 됨" 이 되면, 저장할 것이 없는데도 저장을 누르게 된다.
    문서를 가리지 않는 판번호(`GetRevision`)는 그대로 둔다 - 에셋 참조를 다시 잇는
    자리(`BindCanvasAssets`)가 그것을 본다.
    처음에는 기존처럼 **문서마다 판번호를 두는 표**를 만들었는데, `IsDirty(문서)` 를 부르는
    자리가 하나도 없어 뮤테이션이 살아남았다 - 에셋 파일 작업은 실행하는 순간 디스크에
    적히므로 "적지 않은 것" 이 남지 않는다. 저장할 문서는 캔버스뿐이라, 표를 캔버스 판번호
    하나로 줄였다. 저장할 문서가 둘이 되면 그때 표로 되돌린다.
  - **여럿을 지우면 되돌리기도 하나다**(§11). 에셋 브라우저의 여러 개 지우기가
    `CompoundCommand` 로 묶인다 - 다섯 개를 지운 뒤 Ctrl+Z 를 다섯 번 누르게 하지 않는다.
  회귀 테스트: 지우고 되돌려 파일과 `.jmeta` 가 **같은 아이디로** 돌아오는지, 다시하기와
  되돌리기를 거듭해도 같은지, 이름 바꾸기와 폴더 만들기가 되돌아오는지, 그리고 그동안
  **캔버스가 한 번도 "저장 안 됨" 이 되지 않는지**를 잰다. 휴지통이 에셋 폴더 밖인지도 본다.

- **D-190. 되돌릴 수 없는 단추는 붉게 선다. 메뉴도 위젯 계층을 거친다.** (2026-09-24)
  기존 위젯 집합에 `ImActionButton` 이 있었다. 무게(`Severity`)에 따라 단추가 물들어,
  지우기는 붉게·저장과 만들기는 푸르게 섰다. 우리 에셋 브라우저의 `삭제` 는 바로 옆
  `취소` 와 **똑같이 생겼다** - 되돌릴 수 없는 일 앞에서 손이 먼저 움직인다.
  - `Widget::ActionButton` 이 섰다. `Info` 는 테마 그대로다 - 모든 단추가 물들면 무게가
    뜻을 잃는다. 잠금과 그 까닭(`disabledReason`)은 메뉴 항목과 같은 수를 쓴다.
    쓰는 자리: 에셋 지우기(붉게)·이름 바꾸기와 새 폴더의 확인(푸르게)·프로젝트 설정의
    저장(푸르게)과 되돌리기(주의)·새 프로젝트 만들기(푸르게)·저장하지 않고 열기(붉게).
  - **여기서 더 큰 것이 나왔다.** 메뉴 막대 둘(`DrawRootMenuBar`·`DrawMainMenuBar`)과 공용
    메뉴(`EditorActions`), 그리고 팝업 둘이 `ImGui::` 를 곧장 부르고 있었다. 규칙(§11.1)은
    진작 있었지만 **감시 테스트가 `Source/Panel` 만 읽어서** 그 밖에서는 조용히 지켜지지
    않았다. 그 대가가 눈에 보이는 자리에 있었다: 그 메뉴 항목들은 D-181 이 `Widget::MenuItem`
    에 붙인 "왜 잠겼는지" 툴팁을 받지 못했다.
  - `Widget::BeginMenuBar`·`EndMenuBar`·`BeginMenu`·`EndMenu` 가 섰고, 창 목록의 켜고 끄는
    항목은 이미 있던 `Widget::MenuToggle` 로 갔다. 배치(`Separator`·`SameLine`)는 위젯이
    아니므로 그대로 둔다 - 글자도 상태도 잠금도 없는 것을 계층에 올릴 까닭이 없다.
  - 감시 테스트가 패널·도구·팝업·`EditorActions`·`EditorApplication` 을 모두 읽는다.
    **모달을 돌리는 기계만 예외다**: `EditorApplication` 이 팝업 하나를 열고 닫는 그 자리가
    곧 `Widget::BeginModal` 이 서 있는 층이라 자기 자신을 거치라고 할 수 없다.
  - `ConfirmPopup` 은 **단추의 차례가 곧 무게**다: 첫째가 하기, 둘째가 저장하지 않고 버리기,
    셋째가 그만두기. 그 차례를 따르지 않는 창은 이 클래스를 그대로 쓰지 않는다.
  회귀 테스트: 단추가 방금 칠한 정점 색을 읽어 `Info` 는 테마 색을 쓰고 `Error`·`Success` 는
  쓰지 않는지 재고, 같은 자리를 같은 손짓으로 두 번 눌러 잠갔을 때만 답이 없는지 잰다.
  감시 테스트는 파일 열넷 이상을 읽는다. 뮤테이션 다섯(칠하지 않기·잠그지 않기·공용 메뉴를
  ImGui 로 되돌리기·메뉴 막대를 ImGui 로 되돌리기·지우기 단추의 무게 빼기)이 잡힌다.

- **D-189. 에셋 감시가 건너뛸 이름을 설정 화면에서 고친다. 저장이 파일을 불리지 않는다.** (2026-09-24)
  기존 엔진의 위젯 집합(`ImItem/*`)을 항목 단위로 대조하다 `ImNameListEdit` 이 우리에게 없는 것을 봤다.
  기존 프로젝트 설정의 **에셋 감시** 칸이 그것으로 무시 패턴을 고쳤는데, 우리는 `assetIgnorePatterns` 를
  읽고 쓰기만 할 뿐 **고칠 길이 없었다** - 손으로 `.jproject` 를 열어야 했고, 열어 고쳐도 저장하면
  사라졌다. 프로젝트 파일 작성기가 **시퀀스를 아예 지나쳤기** 때문이다(값이 여러 줄이라 한 줄
  바꿔치기로 다룰 수 없었다).
  - `Widget::NameListEdit` · `SplitLines` · `JoinLines` 가 섰다. **한 줄이 한 이름**이라 더하기는 줄을
    쓰는 것이고 빼기는 줄을 지우는 것이다 - `+` / `-` 단추가 따로 없다. **버퍼는 부르는 쪽이 든다**:
    여러 줄 칸은 편집하는 동안 버퍼가 프레임을 넘어 살아 있어야 하고, 매 프레임 목록에서 새로 지으면
    커서와 선택이 풀린다. 빈 줄과 줄 끝 `\r` 은 이름이 되지 못한다 - 그 글자가 섞인 패턴은
    어떤 파일 이름과도 맞지 않는다.
    칸 자체는 **`TextField` 의 여러 줄 형태**다. 처음에는 `String` 과 문자 버퍼 사이를 옮겨 담는
    코드를 여기 한 벌 더 썼는데, 그 때문에 "아무도 치지 않았으면 값을 그대로 둔다" 는 줄이
    잴 수 없는 것이 되어 뮤테이션에서 살아남았다 - `TextField` 가 이미 같은 다리와 같은 시험을
    들고 있었다. 한 일을 두 곳에 두면 그중 하나는 시험 밖에 선다.
  - `WriteProjectFileText` 가 `AssetIgnorePatterns` 머리줄을 만나면 시퀀스를 새로 적고 원문의 항목
    줄들을 건너뛴다. 비어 있으면 `[]` 로 적고, 원문에 없고 값도 비었으면 아예 적지 않는다 -
    손대지 않은 파일이 저장만으로 길어지지 않게 한다.
  - **여기서 더 큰 것이 나왔다.** 실제 에디터로 확인하다 프로브 프로젝트 파일에 `ProductName:` ·
    `StartupCanvas:` · `LastOpenedCanvasPath:` 가 겹쳐 있는 것을 봤다. 원인 둘:
    **(1)** 값이 빈 아는 키(`ProductName: `)를 `hasValue` 로 걸러 "적지 않은 키" 로 세는 바람에,
    뒤에 같은 키를 하나 더 붙였다. **(2)** 파일 끝 `\n` 다음 자리를 빈 줄 하나로 세어
    저장할 때마다 빈 줄이 하나씩 쌓였다. 저장을 거듭할수록 프로젝트 파일이 벌어지고 있었다.
  - **불어나기를 멈추는 것만으로는 부족했다.** 이미 겹친 파일은 그대로 남고, 읽을 때는 마지막 줄이
    앞의 줄을 조용히 덮는다 - 값이 다르면 무엇이 맞는지 파일만 보고 알 수 없다. 매핑에 같은 키가
    두 번 있을 수 없으므로, 이미 적은 키를 다시 만나면 **그 줄을 지운다**(`MarkWritten`). 저장 한 번에
    낡은 파일이 고쳐진다. 모르는 키와 주석은 그대로 지나간다.
  회귀 테스트: 무시 패턴 시퀀스를 고쳐 쓰고 빈 목록은 `[]` 로 적는지, 같은 내용을 거듭 적었을 때
  **바이트 하나 달라지지 않는지**(프로젝트 파일 단위와 에디터 저장 단위 둘 다), 버퍼와 목록이
  빈 줄·`\r`·줄바꿈 없는 마지막 줄을 어떻게 다루는지를 잰다. 뮤테이션 일곱(빈 줄 세기 되돌리기·
  `hasValue` 되돌리기·시퀀스 다시 지나치기·`\r` 남기기·빈 줄을 이름으로 세기·목록 비우지 않기·
  줄바꿈 없이 잇기)이 전부 잡힌다.
  실제 에디터에서 프로젝트 설정의 `AssetIgnorePatterns` 칸에 `*.tmp` 를 넣고 저장하면
  `.jproject` 에 시퀀스로 적힌다.

- **D-188. 창을 닫는 것만으로도 보던 자리가 남는다. 저장은 늘 세션까지 적는다.** (2026-09-24)
  기존 엔진의 단축키 표를 우리 것과 항목 단위로 대조하다 나왔다. 아홉 개가 이름만 다르고 그대로인데,
  `Ctrl+S` 가 하는 일이 달랐다: 기존은 `EditorSessionPersistence::Save` 로 **캔버스를 적고 이어서 프로젝트를**
  적었고, 우리는 캔버스만 적었다. 거기서 더 큰 것이 나왔다 - **세션을 적는 길이 `프로젝트 저장` 과
  `CloseProject` 뿐인데, 창을 닫는 길은 그 둘을 지나지 않았다.** 카메라를 옮기고 `Ctrl+S` 로 저장한 뒤
  창을 닫으면 보던 자리와 보던 캔버스가 사라졌다. D-146 이 세션을 만든 뜻이 그 자리에서 깨져 있었다.
  - `Shutdown` 이 `CloseProject` 를 먼저 부른다. 그쪽이 **재생을 멈추고 세션을 적는 일을 이미 한 벌로**
    들고 있다 - 종료 경로에 같은 순서를 다시 쓰면 둘 중 하나만 고쳐질 자리가 생긴다.
  - 캔버스 저장이 늘 세션까지 적는다(기존과 같다). 파일로 열지 않은 프로젝트에는 적을 자리가 없으므로
    `SaveEditorSession` 이 그 경우를 건너뛴다.
  회귀 테스트: 저장을 **한 번도 하지 않고** 카메라만 옮긴 뒤 `Shutdown` 하고, 프로젝트 파일에서
  `CanvasViewCameraSize` 가 그 값으로 적혀 있는지 읽는다. 뮤테이션 둘(종료 경로에서 빼기·저장에서 빼기)이 잡힌다.

- **D-187. `primary` 를 켠 카메라가 없으면 첫 활성 카메라로 그린다.** (2026-09-24)
  실제 에디터에서 오브젝트를 만들고 `Camera2D` 를 붙인 뒤 재생을 눌렀는데 **게임 뷰가 "카메라가 없습니다" 였다.**
  카메라는 분명히 거기 있었고, `primary` 만 꺼져 있었다. 그 체크박스를 켜야 한다는 것을 화면의 어디에서도 알 수 없다.
  - `Camera2DSystem` 이 두 갈래로 고른다: **`primary` 를 켠 첫 활성 카메라**가 먼저고, 하나도 없으면 **첫 활성
    카메라**다. 기존 엔진도 지정이 없으면 첫 활성 카메라로 떨어졌다(`inspector.viewport.camera_auto`,
    `카메라 미지정 + 활성 카메라 %d개 — 폴백이 그중 첫 번째를 임의로 고릅니다`).
  - **`primary` 는 차례를 이긴다.** 지정한 카메라가 뒤에 있다고 해서 앞의 지정하지 않은 것으로 그리면
    지정이라는 것이 아무 뜻도 갖지 못한다. 대체로 고를 때는 **첫 번째만** 든다 - 뒤의 것으로 덮으면 순회 순서가
    바뀔 때마다 다른 카메라로 그려져 같은 캔버스가 실행할 때마다 다르게 보인다.
  - 게임 뷰가 **애매할 때 말한다**(기존 캔버스 인스펙터의 `camera_ambiguous` 경고 자리다): 지정한 것이 없는데
    활성 카메라가 둘 이상이면 `primary 카메라가 없어 첫 번째 활성 카메라로 그립니다` 를 노란 글씨로 덧붙인다.
    하나뿐일 때는 말하지 않는다 - 애매한 것이 없는데 경고를 띄우면 경고를 읽지 않게 된다.
  회귀 테스트: 지정이 없어도 그린다, 컴포넌트를 꺼야 그제야 안 그린다(에디터 쪽), 지정한 것이 뒤에 있어도 이긴다,
  지정이 없으면 늘 첫 번째다(프레임워크 쪽). **바뀐 계약을 담고 있던 기존 검사 셋을 함께 고쳤다** -
  `비-primary 는 건너뛴다`, `유일한 카메라를 끄면 그림이 사라진다`, 그리고 프레임을 새로 열지 않아 앞 프레임의
  카메라가 남던 자리. 뮤테이션 셋(대체 제거·마지막 것으로 덮기·지정 무시)이 잡힌다.

- **D-186. 캔버스에 배경색이 생겼다. 계층의 맨 위에 캔버스 줄이 선다.** (2026-09-24)
  기존 엔진의 인스펙터 함수 목록을 훑다 `DrawCanvasInspector` 가 나왔다. 그쪽은 캔버스마다 **배경색**을 가지고
  인스펙터에서 고쳤는데, 우리 캔버스 뷰는 고정된 어두운 회색으로 지워졌고 그 값을 고칠 길이 없었다.
  **사용자 확인을 받고 넣었다**(캔버스 파일 형식이 바뀌는 일이다).
  - `Canvas` 가 `Color backgroundColor` 를 든다. **렌더러가 아니라 캔버스가 드는** 이유는 배경이 그 씬이
    어떻게 보여야 하는가의 일부이기 때문이다 - 렌더러에 두면 캔버스를 바꿀 때마다 밖에서 다시 넣어 줘야 하고,
    그 자리를 빠뜨리면 앞 씬의 색이 남는다. `Canvas::Clear` 가 기본값으로 되돌리는 것도 같은 까닭이다.
  - `.jcanvas` 에 `BackgroundColor` 로 네 줄이 적힌다. **없어도 열린다** - 이 키가 생기기 전의 파일은
    기본값으로 열리고, 그것이 그때 화면에 나오던 색이다.
  - **캔버스 뷰가 이 색으로 지운다. 게임 뷰는 그대로 카메라의 `clearColor` 다.** 기존 엔진은 배경을 캔버스에만
    두었지만 우리 `Camera2D` 에는 이미 제 `clearColor` 가 있다(그쪽에는 없다). 게임에서 실제로 보일 색을 정하는
    것은 카메라이고, 캔버스의 색은 **편집하는 바탕**이다. 둘을 하나로 묶으면 카메라마다 다른 배경을 쓰는 길이 막힌다.
  - 고르는 자리는 **계층 맨 위의 캔버스 줄**이다(기존 계층도 캔버스 줄을 맨 위에 두었다). 고르기는 오브젝트·에셋과
    **셋이 배타**다 - 인스펙터는 하나만 보인다(D-120 과 같은 규칙).
  - 편집은 `SetCanvasBackgroundCommand` 다. 색 고르개를 끄는 동안 프레임마다 값이 바뀌므로 **같은 캔버스의
    잇단 편집은 합친다** - 그러지 않으면 끌기 한 번을 되돌리는 데 수십 번이 든다.
  회귀 테스트: 셋의 배타, 계층의 캔버스 줄을 누르면 골라짐, 커맨드 한 번이 되돌리기 한 칸, 합쳤을 때 되살릴 값이
  처음 것으로 남음, 파일 왕복(`BackgroundColor` 가 적히고 읽힌다), `Clear` 가 기본값으로 되돌림.
  캔버스 파일 형식 검사(`CanvasFileTests`)에 새 키를 적어 두었다 - 형식이 조용히 바뀌지 않게.
  **끌기 병합 자체는 테스트가 아니라 실제 에디터에서 확인했다** - 병합은 마우스를 누르고 있는 동안만 일어나고
  (매니저가 끌기 경계를 스스로 잰다), 그 조건을 테스트에서 만들지 못했다.
  기존 엔진과 남은 차이: **뷰포트 목록**(`inspector.canvas.viewports`)은 해당 없음이다 - 뷰포트라는 개념이 없다.

- **D-185. 스프라이트 뷰어에 확대·피벗 표시·가리킨 칸이 생겼다.** (2026-09-24)
  기존 엔진의 `sprite_viewer.*` 문구를 우리 것과 하나씩 맞춰 보다 셋이 빠진 것을 찾았다. 셋 다 **시트를 들여다보는**
  손잡이다 - 자르는 옵션을 고치는 창인데 정작 지금 무엇을 보고 있는지 알 길이 좁았다.
  - **확대**와 **창에 맞추기**: 배율이 `min(칸/그림, 32배)` 로 고정이라 큰 시트를 들여다볼 수도, 작은 것을 더 키울
    수도 없었다. 슬라이더를 두고 바닥을 `0.05`(기존과 같은 값)로 잡았다. 사람이 고르지 않았으면 `0` 이고 그때만
    칸에 맞춘다 - 지금 값을 기억해 두면 창을 늘렸을 때 다시 어긋난다.
  - **피벗 표시**: 시트의 칸마다, 그리고 미리보기에 십자를 찍는다. 피벗은 칸마다 다를 수 있어 시트 쪽에도 그린다.
    그림이 어느 점을 기준으로 놓이는지는 눈으로 봐야 안다 - `pivotX`·`pivotY` 숫자만으로는 알 수 없다.
  - **가리킴**: 마우스가 가리킨 칸의 번호와 `(x, y) 너비 x 높이` 를 시트 아래에 적고, 그 칸의 테두리를 다른 색으로
    그린다. 자르는 옵션을 고칠 때 지금 칸이 몇 픽셀인지가 유일하게 알고 싶은 값인데 그림만 봐서는 셀 수 없다.
    누를 칸을 찾는 셈도 이 하나로 합쳤다 - 가리킨 칸과 눌린 칸을 따로 세면 둘이 어긋날 자리가 생긴다.
  회귀 테스트: 세 손잡이가 시트 칸에 서 있고, 피벗을 켜면 화면 픽셀이 달라진다. 뮤테이션 다섯(십자 안 그리기·
  슬라이더 없애기·맞추기 단추 없애기·토글 없애기·고른 배율 무시)이 잡힌다.
  기존 엔진과 남은 차이: `스프라이트 열기...`·`탭 닫기`·`모든 탭 닫기` 메뉴는 두지 않는다 - 탭은 에셋 브라우저에서
  열고 탭의 `x` 로 닫는다(기존의 메뉴는 그 창에 메뉴바가 있어서 생긴 것이다). `미리보기 배율`은 미리보기가
  칸 크기에 맞춰 들어가므로 해당 없음이다.

- **D-184. 캔버스 뷰의 눈금을 픽셀로도 읽는다. 다만 PPU 는 프로젝트로 되돌리지 않는다.** (2026-09-24)
  기존 엔진의 에디터 소스 파일 목록을 우리 이식 대조표와 기계적으로 맞춰 보다 나왔다(그 대조에서 빠져 있던 두 줄,
  `Icons/FontAwesomeIcons` 와 `Localization/EditorLocalizationKeys` 도 이때 채웠다). 기존 캔버스 뷰에는 눈금을
  **월드 유닛과 픽셀 사이로 바꾸는 토글**이 있는데 우리에게는 없었다. 그림은 픽셀로 그려 오고 씬은 유닛으로 세므로,
  스프라이트를 자리에 맞출 때 그 둘을 머리로 곱하고 있어야 했다.
  - **곱하는 값을 어디서 가져올지가 이 결정의 요점이다.** 기존 엔진은 `.jproject` 의 `PixelsPerUnit` 을 썼는데,
    우리는 **D-117 에서 그 키를 없애고 PPU 를 에셋 단위로 두기로 이미 결정했다.** 그 결정을 모르고 프로젝트 키를
    되살리는 데까지 갔다가 되돌렸고, 사용자에게 물어 **에셋 PPU 의 기본값(`DefaultPixelsPerUnit`, 100)을 곱하는**
    쪽으로 정했다. 프로젝트 파일은 손대지 않으므로 D-117 이 그대로 선다.
  - 그 대가는 적어 둔다: **기본값이 아닌 PPU 로 들여온 그림에서는 눈금의 픽셀 값이 그 그림의 픽셀과 어긋난다.**
    한 프로젝트가 PPU 를 섞어 쓰기 시작하면 다시 볼 자리다.
  - 3D 에는 두지 않는다. 원근에서는 한 유닛이 거리마다 다른 픽셀이라 곱할 수가 없다.
  회귀 테스트: 단추를 누르면 눈금 숫자가 실제로 다시 그려지고(픽셀 차이), 단추 글자가 `단위: 유닛` ↔ `단위: 픽셀`
  로 오가며, 다시 누르면 유닛으로 돌아온다. 뮤테이션 넷(토글 무시·y 축만 빠뜨리기·글자 고정·한쪽으로만 켜기)이 잡힌다.
  기존 엔진과 남은 차이: `화면에 맞추기` 는 **해당 없음**이다 - 그쪽은 화면 공간 레이어가 있을 때만 뜨는 단추이고
  우리에게는 그 레이어가 없다. `버텍스 삭제` 도 해당 없음이다(폴리곤 콜라이더가 없다).

- **D-183. 레이어 이름 고치기가 글자마다 커맨드를 쌓고 있었다.** (2026-09-24)
  기존 엔진의 레이어 인스펙터를 읽다 나왔다. 그쪽에는 주석이 붙어 있다 - *"이름은 편집이 끝날 때 1회만 커맨드로
  커밋한다 — 글자마다 커밋하면 undo 가 글자 수만큼 쌓인다"*. 우리 계층의 레이어 메뉴는 정확히 그 주석이 경고한
  모양이었다: 매 프레임 `m_renameText != layer.GetName()` 을 견주어 다를 때마다 `RenameLayerCommand` 를 냈다.
  이름을 석 자 고치면 되돌리기가 세 번 든다.
  - `Widget::TextField::CommitOnFinish()` 는 **이미 있었다**(인스펙터의 오브젝트 이름 칸이 쓰고 있다).
    레이어 쪽만 그것을 지나쳤다 - 같은 일을 하는 두 자리 중 하나만 고친 전형이다.
  - `레이어 삭제` 가 마지막 하나일 때 잠기는데 까닭을 말하지 않았다. D-181 의 수로 `캔버스에는 레이어가
    하나 이상 있어야 합니다` 를 붙였고, 그러면서 남아 있던 `BeginDisabled` 쌍도 걷어 냈다.
  회귀 테스트: 계층에서 레이어 줄을 우클릭해 이름 칸에 석 자를 치는 동안 되돌리기 더미가 그대로이고, Enter 를
  누르면 **한 칸만** 쌓이며, 한 번 되돌리면 원래 이름으로 돌아온다. 뮤테이션 둘(글자마다 커밋으로 되돌리기·
  커맨드 자체를 막기)이 잡힌다.
  기존 엔진의 레이어 인스펙터와 남은 차이: `BlendMode`·`Opacity`·`ForceOwnTexture` 는 우리 `Layer` 에 없다
  (레이어가 자기 텍스처를 갖지 않는다, D-142). 남는 것은 이름과 보임인데 둘 다 계층의 줄과 메뉴에 이미 있다.
  → **D-279 에서 뒤집혔다.** 블렌드·불투명도가 생겨 레이어 인스펙터와 레이어 선택이 섰다. 이 판단은 인스펙터 화면만 견주었고,
  기존 엔진에서 레이어 선택이 하던 다른 일(새 오브젝트·붙여넣기의 레이어, Delete, 화면 레이어의 보기)은 따지지 않았다.

- **D-182. 에셋 브라우저에 파일 클립보드가 생겼다. 복제와 붙여넣기는 한 몸이다.** (2026-09-24)
  기존 엔진의 에셋 브라우저 메뉴와 항목 단위로 맞춰 보다 나왔다. 그쪽에는 **잘라내기·복사·붙여넣기**가 있는데
  우리에게는 끌어 놓기뿐이었다. 끌어 놓기는 **두 폴더가 한 화면에 같이 보일 때만** 쓸 수 있다 - 깊은 두 가지 사이를
  오가려면 잘라 두고 걸어가서 붙이는 길이 있어야 한다.
  - `EditorApplication::CopyAssetInto(상대경로, 폴더)` 하나가 붙여넣기와 복제를 함께 맡는다. **복제는 목적지가
    제자리인 복사**다 - 겹치지 않는 이름을 짓는 규칙이 둘로 갈리면 한쪽만 고쳐져 폴더마다 다른 이름이 나온다.
    빈 폴더에는 이름 그대로 가고(숫자를 붙일 까닭이 없다), 부딪히면 뒤에 숫자가 붙는다.
  - `.jmeta` 는 따라가지 않는다(D-175 와 같다). 뒤따르는 스캔이 새 아이디로 새 메타를 쓴다.
  - 클립보드는 **브라우저 안에 산다**. 잘라낸 것은 붙이면 한 번만 가고 클립보드가 빈다 - 남겨 두면 다음 붙여넣기가
    이미 없는 파일을 찾는다. 복사한 것은 남아서 여러 폴더에 잇달아 붙을 수 있다. 오브젝트 클립보드와 따로 산다(D-167 과 같은 까닭).
  - 폴더는 담지 않는다. 폴더를 통째로 옮기는 것은 안의 파일마다 아이디를 지켜야 하는 다른 일이고, 끌어 놓기가 이미 한다.
  - **키 조합은 적지 않았다.** 기존 엔진도 이 항목들에 단축키가 없고, `Ctrl+C`/`Ctrl+V` 는 오브젝트 쪽이 쥐고 있다.
    되지 않는 조합을 메뉴에 적는 것이 없는 것보다 나쁘다.
  회귀 테스트: `TestAssetFileOperationsCarryTheMeta` 에 다른 폴더로의 복사를 더했다 - 빈 폴더에서는 이름 그대로,
  두 번째는 숫자가 붙고, 복제가 같은 번호 규칙을 쓰며, 복사본의 아이디가 원본과 다르다. 뮤테이션 셋(늘 숫자 붙이기·
  목적지 무시·복제를 딴 길로 보내기)이 잡힌다.
  기존 엔진과 남은 차이: **`.meta` 보이기 토글**은 두지 않는다. 우리 브라우저는 디스크가 아니라 레지스트리를 보고,
  `.jmeta` 는 제 파일을 늘 따라다니는 속살이다 - 따로 보여 주면 짝을 깨뜨릴 길이 생긴다. **즐겨찾기 폴더**는
  기존 엔진에도 제목줄만 있고 안이 비어 있다(`추후 구현 예정` 주석).

- **D-181. 회색으로 잠긴 항목은 왜 잠겼는지 말한다.** (2026-09-24)
  메뉴를 기존 엔진과 맞춰 보다 나왔다. 그쪽은 저장 항목이 막혔을 때 `EditorSimulationGuard::GetSaveBlockedMessage`
  를 툴팁으로 띄웠는데, 우리는 어느 항목에도 그것이 없었다. **회색으로만 두면 무엇을 해야 켜지는지 알 수 없다** -
  D-180 의 `이미 추가됨` 과 같은 이야기이므로 같은 수를 쓴다.
  - `EditorShortcuts::WhyBlocked` 가 `CanExecute` **옆에** 산다. 떨어뜨려 놓으면 막는 조건을 고칠 때 한쪽만
    고쳐져 엉뚱한 까닭이 뜬다. 할 수 있으면 nullptr 다.
  - **막은 조건이 여럿이면 먼저 풀어야 하는 것을 말한다.** 프로젝트가 없는데 "복사해 둔 것이 없습니다" 라고 하면
    복사할 것을 찾다 끝난다. 자식으로 붙여넣기는 붙일 것이 없는 것과 들어갈 곳이 없는 것을 갈라 말한다.
  - 띄우는 자리는 `Widget::MenuItem` 의 네 번째 인자 하나다. 항목마다 `BeginDisabled` 와 `IsItemHovered` 를
    다시 쓰던 자리(오브젝트 메뉴의 `DisabledIf` 여섯, 인스펙터의 컴포넌트 붙여넣기)가 전부 이것으로 모였다.
  회귀 테스트: 할 수 있을 때는 말할 것이 없고, 고른 것이 없을 때와 프로젝트가 없을 때 서로 다른 문장이 나오며,
  붙일 것 없음과 들어갈 곳 없음이 같은 문장이 아니다. 뮤테이션 넷(전부 침묵·프로젝트 우선 규칙 제거·자식 붙여넣기의
  까닭 뭉개기·일시정지 침묵)이 잡힌다.

- **D-180. 컴포넌트에 갈래와 다중성이 생겼다. 하나만 붙는 것은 두 번 붙지 않는다.** (2026-09-23)
  인스펙터의 `컴포넌트 추가` 를 열어 보다 나왔다. 목록이 평평한 이름 다섯 줄이었고, **이미 붙어 있는 `Transform2D` 가
  그대로 다시 선택 가능**했다. 골랐다면 한 오브젝트에 트랜스폼이 둘 붙고, 그 뒤로는 조회(`FindComponentRaw`)가 먼저
  붙은 쪽만 돌려주므로 나중 것은 인스펙터에 보이면서도 화면에는 아무 영향을 주지 않는다. 기존 엔진은 이 자리에
  `CReflectionRegistry::CanAddComponent` 가 있어 항목을 회색으로 두고 "이미 추가됨" 툴팁을 띄웠다.
  - `ComponentTypeInfo` 에 `category` 와 `multiplicity` 가 붙었다(기존 `Type.Category`·`EComponentMultiplicity`).
    **기본은 `Multiple`** - 막아야 하는 타입은 등록하는 자리가 그것을 알고, 기본을 `Single` 로 두면 등록을 빠뜨린
    타입이 조용히 하나로 묶여 왜 두 번째가 안 붙는지 알 길이 없다. 2D/3D 모두 트랜스폼·카메라·강체가 `Single`,
    스프라이트/메시 렌더러와 콜라이더가 `Multiple` 이다(기존 엔진의 등록표와 같다).
  - **판정은 `ComponentRegistry::CanAttach` 한 곳**이고, 막는 자리는 `AddComponentCommand::Attach` 다.
    목록에서만 막으면 붙여넣기와 다시하기가 그 옆으로 지나간다 - 실제로 기존 엔진의 붙여넣기가 그 길로 새어
    트랜스폼을 둘씩 붙였다. 값만 붙여넣기(D-167)는 그대로다. 그쪽은 슬롯을 늘리지 않는다.
  - 목록은 `EditorActions::BuildAddComponentList` 하나가 만든다. **인스펙터의 드롭다운과 오브젝트 메뉴가 같은
    목록을 본다** - 한쪽에만 회색 규칙이 있으면 목록에서 막힌 것이 메뉴에서는 눌리고 아무 일도 일어나지 않는다.
  - `FilterCombo` 가 갈래 제목줄(`ItemGroups`)과 회색 항목(`ItemEnabled`·`DisabledTooltip`)을 받는다.
    **목록에서 빼지 않고 회색으로 남긴다** - 찾던 이름이 사라지면 어디로 갔는지를 다시 찾게 된다.
    Enter 는 보이는 첫 항목이 아니라 **고를 수 있는 첫 항목**을 고른다.
  - 오브젝트 메뉴(계층의 줄·캔버스 뷰)에 `컴포넌트 추가` 하위 메뉴가 생겼다(기존 `DrawAddComponentMenu` 가
    `CanvasViewTool`·`LayerTool` 두 곳에서 불리던 자리다). 갈래마다 하위 메뉴 하나다.
  - 타입 이름을 다듬는 세 줄(`DisplayTypeName`)이 인스펙터 안에만 있었다. `EditorNames` 로 옮겨 갈래 이름
    번역(`component_category.<갈래>`)과 함께 둔다(기존 `EditorReflectionLabels` 자리).
  회귀 테스트: 목록이 갈래로 묶이고 이미 붙은 것이 회색인지, 되돌리면 다시 붙일 수 있는지(`EditorApplicationTests`),
  같은 단일 컴포넌트의 붙여넣기가 거절되고 콜라이더는 둘씩 붙는지(컴포넌트 클립보드 테스트), 팝업이 갈래 제목줄만큼
  높아지고 Enter 가 회색 항목을 건너뛰는지(`EditorWidgetTests`). 뮤테이션 다섯(판정 무력화·커맨드 가드 제거·
  회색 무시·제목줄 생략·갈래 묶기 해제)이 모두 잡힌다.

- **D-179. 오브젝트 한가운데를 두 번 눌러도 안으로 들어간다.** (2026-09-23)
  화면을 훑다가 나왔다. 고른 오브젝트의 한가운데에는 **늘 기즈모의 가운데 손잡이**가 있는데, 캔버스 뷰가 두 번 누르기를
  입력 자리(`##canvas`)의 hover 로 재고 있어서 그 자리에서는 두 번 누르기가 **없는 일**이 되었다. 손잡이가 hover 를
  쥐고 있으면 그 값이 거짓이기 때문이다(D-170 과 같은 까닭). 게다가 집기 자체가 `기즈모에 손이 닿아 있으면 돌아간다`
  였으므로, 통과시켰더라도 그 자리에서 막혔다.
  - 마우스가 뷰 그림 위에 있는지는 `PointerInView` 한 곳이 잰다(맥락 메뉴와 같은 것을 쓴다).
  - **손잡이 위의 한 번 누르기는 여전히 고르기가 아니다** - 기즈모를 건드릴 때마다 선택이 바뀌면 여럿 골라 놓고
    옮길 수 없다. 두 번 누르기만 통과시킨다.
  - **같은 원인이 세 군데 더 있었다**: 휠 줌과 화면 끌기(`HandleCameraInput`), 사각 선택의 시작, 3D 집기.
    오브젝트의 한가운데에 마우스를 두면 **휠이 먹지 않고 화면도 끌리지 않았다**. 넷 다 `PointerInView` 를 쓴다.
  - **무언가를 끌고 지나가는 중이면 뷰는 손짓을 받지 않는다.** 에셋을 끌어 인스펙터로 가져가다 이 화면을 지나면
    그것이 사각 선택의 시작이 되어 꾸러미를 집어삼켰다(고치는 도중 테스트가 그것을 잡았다).
  회귀 테스트: 들어가 고르기 테스트(D-157)에 **오브젝트의 한가운데**를 두 번 누르는 경우와 **그 자리에서의 휠 줌**을
  더했다 - 그전까지 그 테스트는 팔(가운데에서 떨어진 자리)만 눌러서 이 자리를 재지 않았다.
  고치기 전에는 죽고, 뮤테이션(두 번 누르기 막기, 휠을 옛 hover 로 되돌리기)으로도 죽는다.

- **D-178. 재생하면 게임 뷰가 앞으로 온다. 카메라가 없으면 그렇다고 말한다.** (2026-09-23)
  화면을 훑다가 둘 다 나왔다.
  - **앞으로 오기**: 기존은 재생에서 `Editor::GameView->Focus()` 를 불렀다. 우리는 그것이 없어, 캔버스 뷰와
    탭으로 겹친 게임 뷰가 뒤에 있으면 **재생을 눌러도 화면이 그대로**였다 - 아무 일도 일어나지 않은 것처럼 보인다.
    `EditorPanel::RequestFocus` 를 두어(닫혀 있으면 함께 연다) 에디터가 그 프레임에 `SetNextWindowFocus` 로 올린다.
    패널 공통이라 다음에 같은 요구가 생기면 그대로 쓴다.
  - **카메라 없음**: 우리 게임 뷰는 **텍스처가 있는지**만 보고 상태를 골랐다. 텍스처는 카메라가 없어도 있으므로,
    카메라 없는 검은 화면을 `실행 중` 이라고 말했다 - 기존은 그 둘을 갈랐다. 엔진이 프레임마다 "게임이 낼 것을
    냈는가" 를 적고(`DidGameSubmitLastFrame`, 편집 화면의 제출은 세지 않는다) 게임 뷰가 그것을 본다.
  회귀 테스트: `TestPlayingAndStoppingRestoresTheCanvas` 에 게임 뷰를 닫아 두고 재생하면 다시 열려 앞에 서는지를
  더했고, `TestTheGameViewKnowsWhenNoCameraDrew` 는 카메라가 없을 때·있을 때·껐을 때를 잰다.
  뮤테이션: 앞으로 가져오는 줄 빼기, 늘 냈다고 적기 - 둘 다 죽는다.
  실제 에디터: 재생하면 게임 뷰가 앞으로 오고 `카메라가 없습니다` 가 뜬다.

- **D-177. 빠르게 친 글자가 하나씩 빠지던 것 - 입력은 꺼내 간 쪽이 비운다.** (2026-09-23)
  에디터에서 이름 칸에 `Beta` 를 치면 `Bea` 가 들어갔다. 화면을 훑다가 눈으로 잡았다.
  - **까닭**: 에디터는 한 프레임에 펌프를 **두 번** 돈다(UI 를 만들기 전 한 번, 엔진 `Tick` 이 한 번).
    그런데 펌프가 **먼저 비우고** 모으는 구조라, 엔진 펌프가 집어 간 입력은 아무도 꺼내 가지 못한 채
    다음 펌프에서 사라졌다. 프레임의 그 구간에 도착한 글자·클릭이 통째로 없어진다.
    입력을 꺼내 가는 쪽은 에디터 UI 하나뿐이어서(게임 쪽 입력 시스템은 아직 없다) 전부 UI 의 손실이었다.
  - **고침**: `PumpEvents` 는 쌓기만 하고, **꺼내 간 쪽이 `ClearInputEvents` 로 비운다**. 에디터는 UI 에 넣어 준
    직후 비우고, 꺼내 가는 쪽이 없으면(게임 호스트) 엔진이 프레임마다 비운다(`SetInputOwnedByHost`) -
    그러지 않으면 목록이 끝없이 자란다는 옛 테스트의 걱정이 그대로 남는다.
  회귀 테스트(`TestUnreadInputSurvivesAnotherPump`): 꺼내 가지 않은 입력이 다음 펌프에도 남고, 비우면 사라진다.
  옛 계약을 재던 테스트(`TestThePumpOwnsTheList` 와 `PostAndPump`)는 새 계약으로 고쳤다 - 그 테스트들이
  **손실을 정상으로 못 박고 있었다**.
  실제 에디터: 이름 칸에 `Beta` 를 빠르게 쳐서 온전히 들어가는 것을 확인했다.

- **D-176. 프로그램과 함께 놓인 것은 실행 파일 기준으로 찾는다.** (2026-09-23)
  **에디터를 다른 폴더에서 띄우면 영어로 떴다.** 글자 표(`Localization/`)와 아이콘 글꼴을 **현재 작업 폴더** 기준으로
  찾고 있어서, 개발 트리에서 띄울 때만 맞았다. 런처나 바탕화면 바로가기로 띄우면 둘 다 없는 자리를 보았다.
  실제 에디터를 다른 폴더에서 띄워 눈으로 확인했다 - 메뉴가 `File`·`Edit`·`Window` 였다.
  - `IPlatform::GetExecutableFolder()` 를 세우고(윈도우는 `GetModuleFileNameW`, 길이를 정해 두지 않는다),
    에디터가 상대경로를 그 폴더 기준으로 푼다. 절대경로는 그대로다.
  - **실행 파일 옆에 실제로 있을 때만 그리로 본다.** 개발 트리에서는 글꼴이 실행 폴더로 복사되지 않는다 -
    없는 것을 가리키면 그것까지 못 읽는다.
  - **아이콘 글꼴을 플랫폼으로 읽는다.** `fopen_s` 는 경로를 이 기계의 ANSI 코드페이지로 보므로, 사용자 폴더에
    한글이 있으면(`C:/Users/박주형/...`) UTF-8 절대경로를 열지 못한다 - 경로를 실행 파일 기준으로 바꾼 날
    그 자리에서 났다. 플랫폼의 읽기는 UTF-8 을 제대로 넓은 문자로 바꾼다(D-112).
  - **테마가 든 플랫폼 포인터는 에디터가 내려갈 때 비운다.** 정적 자리에 남겨 두면 다음 테마 적용이 죽은
    플랫폼으로 글꼴을 읽으러 간다 - 테스트가 그 자리에서 **세그폴트**로 죽었다.
  회귀 테스트(`TestTheEditorFindsItsFilesFromAnywhere`): 지금 폴더에서 한 번, 엉뚱한 폴더에서 한 번 띄워
  글자·아이콘·언어 수가 같아야 한다. **글자만 보면 못 잡는다** - 읽은 표가 전역에 남아 둘째 에디터가 표를 못 찾아도
  앞의 한국어가 나온다. 그래서 그 폴더에서 찾은 **언어 수**도 함께 본다(뮤테이션이 처음에 살아남아 알았다).

- **D-175. 에셋 브라우저의 복제·경로 복사·선택 개수.** (2026-09-23)
  기존 브라우저의 줄 메뉴에는 `복제`·`경로 복사`가 있었고, 여럿 골랐을 때는 맨 위에 `N개 선택됨` 을 적었다. 우리에게는
  셋 다 없어서, 같은 그림을 조금 다르게 쓰려면 탐색기로 나가 복사해 온 뒤 다시 훑어야 했다.
  - **`.jmeta` 는 따라가지 않는다.** 그 안에 아이디가 있어, 함께 베끼면 두 파일이 한 에셋 행세를 한다 -
    한쪽의 임포트 옵션을 고치면 다른 쪽을 가리키던 컴포넌트가 모르는 사이에 다른 그림을 그린다.
    새 아이디는 스캔이 매긴다(가져오기와 같은 길이다). 뮤테이션으로 메타까지 베끼게 하면 복제본이 아예 등록되지 않는다.
  - 이름은 `walk.png` → `walk1.png`, `walk2.png` 로 는다. 폴더는 복제하지 않는다 - 안의 파일마다 새 아이디를
    매겨야 해서 그냥 복사와 다르다.
  - `경로 복사` 는 **실제 경로**를 클립보드에 넣는다. 에셋 폴더 기준 상대경로로는 밖의 프로그램이 열지 못한다.
  - `N개 선택됨` 은 여럿 골랐을 때만 나온다. 지우기가 고른 것 전체에 가므로(D-141) 몇 개인지 모르고 누르면 놀란다.
  회귀 테스트(`TestDuplicatingAnAssetGivesItItsOwnId`): 복제본이 옆에 서고 등록되며 **아이디가 다르고**, 원본의
  아이디는 그대로이고, 한 번 더 복제하면 이름이 또 늘고, 폴더와 없는 파일은 거절한다.
  실제 에디터: `walk.png` 를 복제하면 `walk1.png` 이 서고 두 `.jmeta` 의 아이디가 다르다.

- **D-174. 캔버스를 새로 만들고 다른 것을 연다. 저장하지 않은 것은 묻고 버린다.** (2026-09-23)
  **에디터가 프로젝트 파일에 적힌 캔버스 하나만 편집할 수 있었다.** 새로 만들 길도, 다른 것을 열 길도 화면에 없었다.
  기존 엔진은 에셋 브라우저에서 `에셋 추가 ▸ 캔버스` 로 만들고 두 번 눌러 열었다. 이번 대조에서 찾은 **가장 큰 구멍**이다.
  - **`Canvas::Clear()`**(JBroCanvas): 오브젝트를 모두 없애고 레이어를 기본 하나로 되돌린다. 인스턴스는 버리지 않으므로
    프레임워크가 든 포인터가 산다. `ReadCanvasText` 는 빈 캔버스에만 들어가므로(섞으면 무엇이 파일에서 온 것인지 알 수
    없다) 여는 쪽이 먼저 이것을 부른다. 순회 중이면 거짓이다.
  - **`CreateCanvasAsset`**: 빈 캔버스의 글자는 **캔버스 자신이 낸다**(`WriteCanvasText`) - 기존은 상수 문자열이라
    형식이 바뀌면 그 자리만 옛 모양으로 남았다. 이름은 `NewCanvas.jcanvas`, `NewCanvas1.jcanvas`... 로 겹치지 않게 고르고,
    등록은 스캔이 한다. **레이어를 더 만들지 않는다** - 캔버스는 기본 레이어를 들고 태어나므로 하나 더 얹으면 파일에
    빈 칸이 둘로 적히고 열 때마다 칸이 늘었다(실제 에디터에서 `Default` 가 둘로 보였다).
  - **`RequestOpenCanvas`**: 프레임 밖에서 연다(D-93). 시뮬레이션을 멈추고, 고른 것·오브젝트 번호·되돌리기 더미·
    클립보드를 비운 뒤 캔버스를 비우고 읽는다. 읽다 실패하면 **빈 채로 남긴다** - 반쪽을 섞는 것보다 낫다.
  - **저장하지 않은 것을 말없이 버리지 않는다(기존보다 나은 점).** 기존은 그냥 갈아 끼웠다 - 한 시간 작업한 캔버스가
    더블클릭 한 번에 사라진다. 고칠 것이 남아 있으면 `저장하고 열기` / `저장하지 않고 열기` / `취소` 를 묻는다.
    저장이 실패하면 열지 않는다. 그 물음을 위해 **`ConfirmPopup`**(단추 셋, 닫으면 취소)을 세웠다 - `MessagePopup` 은
    확인 하나뿐이다.
  - 들어가는 자리: 에셋 브라우저의 빈자리 메뉴 `새 캔버스`, 줄 메뉴 `캔버스 열기`, 캔버스 파일 더블클릭.
  회귀 테스트(`TestTheEditorMakesAndOpensCanvases`): 만들면 파일이 서고 등록된다, 이름이 겹치지 않는다, 열면 지난 내용과
  고른 것·되돌리기가 비고 칸이 늘지 않는다, 저장한 것은 다시 열면 돌아온다, 고친 채로 열려 하면 묻고 그동안 아무것도
  바뀌지 않는다, 취소하면 그대로다, `저장하지 않고 열기` 를 고르면 그때 바뀐다.
  뮤테이션: 비우기를 건너뛰기, 묻는 길을 빼기 - 둘 다 테스트가 죽는다(뒤의 것은 처음에 살아남아, 두 캔버스의 오브젝트
  수가 같아 가릴 수 없던 것을 고쳤다).
  실제 에디터: `새 캔버스` 로 `NewCanvas.jcanvas` 가 서고 바로 열린다(칸은 하나). 고친 채로 다시 만들면 물음이 뜨고,
  `저장하지 않고 열기` 를 고르면 그때 바뀐다.

- **D-173. 에셋 인스펙터가 무엇을 보고 있는지 적는다. 그리고 경로 유틸을 한 벌로.** (2026-09-23)
  기존 에셋 인스펙터는 머리에 `에셋`·`GUID`·`경로`·`임포터` 를 적고, 그림이면 `뷰어에서 열기` 를 두었다. 우리는 상대경로
  한 줄뿐이라, 그 파일이 어떤 종류로 등록되었는지와 번호가 무엇인지 알려면 `.jmeta` 를 직접 열어야 했다.
  - 머리 네 줄(`에셋`·`종류`·`경로`·`아이디`)은 다른 칸과 같은 줄 배치(`FormLayout`)를 쓴다. 아이디는 32 자리라
    좁은 칸에서 줄을 바꾼다 - 잘라 보이면 그 번호로 파일을 찾을 수 없다.
  - **`뷰어에서 열기`**: 그림 에셋이면 인스펙터에서 바로 스프라이트 뷰어를 연다. 에셋 브라우저에서 두 번 누르는 길만
    있어서, 옵션을 고치다 칸을 확인하려면 브라우저로 건너가야 했다.
  - **경로 유틸을 진짜 한 벌로 모았다**(`JBro/Editor/EditorPaths.h`). `LeafOfPath`·`FolderOf`·`JoinPath` 가
    `EditorApplication` 과 에셋 브라우저에 **따로** 있었고(대조표에는 "완료" 로 적혀 있었다), 인스펙터가 셋째 벌을 쓸
    뻔했다. 구분자는 `/` 와 `\` 를 둘 다 받는다.
  회귀 테스트(`TestThePathHelpersAgreeOnOneAnswer`): 잎·폴더·잇기의 경계(구분자 없음·끝 구분자·빈 쪽·널).
  실제 에디터: `art/ell.png` 를 고르면 `에셋 ell.png / 종류 Texture / 경로 art/ell.png / 아이디 1c99...` 가 뜨고
  `뷰어에서 열기` 로 뷰어가 열린다.

- **D-172. 캔버스 뷰가 지금 상태를 화면에 적는다.** (2026-09-23)
  기존 캔버스 뷰는 왼쪽 위에 활성 캔버스·고른 것·편집 카메라·들어간 오브젝트를 적었다. 우리는 들어간 오브젝트 하나만
  띠로 적고 나머지는 없어서, 배율을 얼마나 당겨 두었는지와 몇 개를 골랐는지가 인스펙터를 봐야 드러났다.
  - 두 줄이다: `선택: 이름`(여럿이면 `외 N개`)과 `카메라 (x, y) 크기 s`. 3D 는 좌우·위아래 각과 거리를 적는다.
    들어가 있으면 셋째 줄에 그 사실과 나오는 법이 온다(`DrawFocusBanner` 가 여기로 합쳐졌다).
  - **고른 것을 적는 규칙은 `EditorApplication::DescribeSelection` 이 갖는다.** 상태를 아는 쪽이 그 글도 낸다 -
    화면마다 다시 쓰면 이름 없는 것과 여럿 고른 것을 저마다 다르게 적는다. 좁은 칸에도 넘치지 않는다.
  - 활성 캔버스 줄은 두지 않았다. 프로젝트가 없으면 캔버스 뷰가 아예 "열린 프로젝트가 없습니다" 를 말한다 -
    늘 참인 줄을 매 프레임 적을 자리가 아니다.
  회귀 테스트(`TestTheEditorSaysWhatIsChosen`): 아무것도 안 골랐을 때·하나·여럿·이름 없는 것·짧은 칸.
  뮤테이션: 하나 고른 자리를 여럿과 같은 글로 만들면 죽는다.
  실제 에디터: `선택: GameObject` 와 `카메라 (0.00, 0.00) 크기 5.00` 이 왼쪽 위에 선다.

- **D-171. 기즈모의 로컬·월드 축.** (2026-09-23)
  기존 기즈모 툴바의 넷째 단추(`L`/`W`)다. 우리 기즈모는 손잡이를 늘 오브젝트의 축에 두어서,
  **45도 돌아간 것을 오른쪽으로 곧게 미는 길이 없었다** - 두 축으로 나눠 밀거나 값을 직접 쳐야 했다.
  - 캔버스 뷰 툴바에 `로컬`/`월드` 단추가 선다. 월드면 손잡이에 주는 주체의 회전만 지운다 -
    옮기기와 돌리기는 이미 **월드 델타**로 쓰므로(`GizmoEditing::Write`) 그 한 줄이면 축이 바뀐다.
  - **크기는 늘 로컬이다.** 월드 축으로 늘린 결과는 로컬 스케일 세 값으로 적을 수 없다(기울어진 변형이 된다).
    크기 모드에서는 단추를 잠그고, 까닭은 툴팁이 말한다.
  회귀 테스트(`TestTheGizmoCanWorkInWorldAxes`): 90도 돌린 오브젝트의 오른쪽에는 로컬에서 손잡이가 없어
  끌어도 그대로이고, 월드로 바꾸면 그 자리의 손잡이가 오브젝트를 오른쪽으로만 민다(회전은 그대로).
  뮤테이션: 월드에서 회전을 지우지 않게 하면 죽는다.
  실제 에디터: 45도 오브젝트의 손잡이가 `로컬` 에서는 기울어 있고 `월드` 에서는 화면의 축 그대로다.

- **D-170. 캔버스 뷰에서 오브젝트를 우클릭하면 그 오브젝트의 메뉴가 뜬다.** (2026-09-23)
  기존 캔버스 뷰는 누른 자리에 오브젝트가 있으면 그것의 메뉴(자식 추가·복사·붙여넣기·삭제)를, 빈 곳이면 빈자리 메뉴를
  냈다. 우리는 무엇을 눌러도 빈자리 메뉴만 나와서, 캔버스에서 고른 것을 지우려면 계층 창으로 건너가야 했다.
  - 계층 줄의 메뉴를 `EditorActions::DrawObjectMenu` 로 올려 **두 화면이 같은 한 벌을 쓴다**(D-132). 계층 패널에
    있던 몸통이 그대로 옮겨 갔다 - 두 벌이 되면 한쪽만 고쳐지는 날이 온다.
  - **메뉴를 여는 때는 캔버스 뷰가 정한다.** ImGui 의 창 메뉴는 그 자리에 위젯이 있으면 열지 않는데(`NoOpenOverItems`),
    고른 오브젝트 위에는 늘 기즈모 손잡이가 있다 - **오브젝트의 한가운데를 우클릭하면 아무 메뉴도 열리지 않았다**
    (실제 에디터에서 그랬다). 입력 자리(`##canvas`)의 hover 도 쓸 수 없다. 그것은 기즈모를 그리기 전에 재는데 손잡이가
    앞 프레임부터 hover 를 쥐고 있으면 거짓이다. 창 위에 마우스가 있고 그 자리가 뷰 안이면 연다.
  - 오른쪽 단추로 화면을 끈 뒤에는 열지 않는다(`m_panMoved`). 그 판단은 여는 자리보다 위에 그대로 있다.
  회귀 테스트(`TestRightClickingAnObjectInTheCanvasViewOpensItsMenu`): 오브젝트 위에서 우클릭하면 `삭제` 가 있고
  누르면 지워지며 되돌릴 수 있다, 그때 그 오브젝트가 고른 것이 된다, 빈 곳에서는 `삭제` 가 없다.
  뮤테이션: 누른 자리의 오브젝트를 찾지 않게 하면 죽는다.
  실제 에디터: 기즈모 한가운데(654, 320)에서 우클릭해도 메뉴가 뜨고, 빈 곳은 여전히 `오브젝트 추가`·`붙여넣기` 다.

- **D-169. 레이어 창에서 Shift 는 범위다.** (2026-09-23)
  기존 `LayerTool` 은 선택 기준점(`m_selectionAnchorGuid`)을 두고 Shift 로 찍은 줄까지를 통째로 골랐다. 우리는 Shift 를
  Ctrl 과 똑같이 하나씩 넣고 빼는 것으로 두어, 줄이 스무 개면 스무 번 찍어야 했다. **에셋 브라우저는 이미 범위 선택을
  하고 있었다** - 같은 손짓이 창마다 다르게 굴었다.
  - 이번 프레임에 **실제로 그린 줄**만 차례대로 모아 그 사이를 고른다. 접힌 자식과 검색에 걸러진 줄은 들어오지 않는다 -
    보이지 않는 것이 딸려 오면 무엇을 고른 것인지 화면에서 알 수 없다.
  - **줄을 다 그린 뒤에 고른다.** 기준과 찍은 줄 사이에는 아직 그리지 않은 줄이 있다.
  - **기준은 Shift 로 바뀌지 않는다.** 같은 기준에서 다시 재므로 Shift 를 누른 채 위아래로 옮기면 범위가 늘고 준다.
    기준을 옮기는 것은 그냥 찍기와 Ctrl 로 찍기다.
  회귀 테스트(`TestShiftClickingTheHierarchyPicksTheWholeRange`): 그냥 찍으면 하나, Shift 로 찍으면 사이까지 셋,
  다시 찍으면 같은 기준에서 둘로 줄고, Ctrl 로 찍은 줄이 다음 범위의 기준이다. 뮤테이션: 범위를 찍은 줄 하나로
  좁히면 죽는다.

- **D-168. 새로 놓는 것이 어디로 가는가 - 누른 자리와 레이어. 그리고 되돌린 오브젝트가 레이어를 잃던 것.** (2026-09-23)
  기존 `DrawAddObjectMenu(canvas, parent, spawnWorldPos, layer)` 와 `ResolveTargetLayer` 자리다. 우리는 셋 다 없어서
  캔버스 뷰 어디에 우클릭하든 오브젝트가 원점에 생겼고(화면 밖이면 찾으러 화면을 끌어야 했다), 고른 것이 어느 레이어에
  있든 새 오브젝트는 기본 레이어로 갔다.
  - **찾다가 버그를 하나 만났다.** 나무 스냅샷(`ObjectTreeSnapshot`)이 레이어를 안 담고 있어서, 기본 레이어가 아닌 곳의
    오브젝트를 **지웠다 되돌리면 기본 레이어로 돌아왔다**. 복사·붙여넣기도 같았다. 화면에서는 오브젝트가 다른 칸으로
    옮겨 간 것으로만 보여, 되돌리기가 조용히 편집을 하나 더 한 셈이다. 항목에 `layer` 를 더해 뜨고 되살린다.
    그 번호의 레이어가 그 사이에 사라졌으면 기본 레이어다 - 없는 번호를 들고 있으면 어느 칸에도 나오지 않는다.
  - **자리와 레이어는 만들기 커맨드 안에 있다.** 레이어 칸의 `오브젝트 추가` 는 만들기와 레이어 옮기기를 둘로 쌓아
    실행 취소가 두 번 들었다. 이제 `CreateObjectCommand` 가 둘 다 받아 한 번이다.
  - **커맨드는 `Vector2` 인지 `Vector3` 인지 모른다.** 트랜스폼의 `position` 잎사귀가 내놓는 필드를 앞에서부터 채우므로
    둘 다 맞는다. 타입을 견주기 시작하면 프레임워크가 늘 때마다 그 자리가 는다.
  - **`ResolveTargetLayer` 는 한 곳이다**(`EditorActions`): 부모가 있으면 부모의 레이어, 없으면 고른 것의 레이어,
    둘 다 없으면 캔버스 기본 레이어다. 부모가 고른 것보다 먼저다 - 자식만 다른 칸에 있으면 부모를 감춰도 자식이 남는다.
  - 캔버스 뷰는 **메뉴가 열릴 때의** 마우스 자리를 묻는다(`GetMousePosOnOpeningCurrentPopup`). 그 뒤에 마우스는
    항목 위로 움직인다. 3D 뷰는 자리를 대지 않는다 - 화면 한 점이 월드의 한 점으로 정해지지 않는다.
  회귀 테스트 둘: `TestANewObjectLandsWhereItWasAskedFor`(자리를 대지 않으면 원점, 대면 그 자리·그 레이어에 되돌리기
  한 번, 고른 것의 레이어를 따름, 부모가 고른 것보다 먼저), `TestAnObjectKeepsItsLayerThroughDeleteAndPaste`(지우기
  되돌리기와 붙여넣기가 레이어를 지킴, 사라진 레이어면 기본 레이어). 뒤의 것은 **고치기 전에 먼저 죽었다.**
  뮤테이션: 자리 쓰기 빼기, 고른 것의 레이어 보지 않기 - 둘 다 테스트가 죽는다.
  실제 에디터: 캔버스 뷰의 (3.68, 2.68) 근처에서 우클릭해 만들면 그 자리에 생기고, 새 레이어 칸의 `오브젝트 추가` 로
  만든 것은 그 칸에 들어가며 `실행 취소` 한 번에 사라진다.

- **D-167. 컴포넌트를 값째로 옮긴다(기존 `DrawCopyComponentMenuItem`·`DrawPasteComponentMenuItem`).** (2026-09-23)
  인스펙터의 컴포넌트 머리 메뉴에 `컴포넌트 복사`·`컴포넌트 붙여넣기`·`값만 붙여넣기`가 섰다. 기존 엔진에도 같은 자리에
  복사와 붙여넣기가 있었는데 우리에게는 없어서, 다른 오브젝트에 같은 설정을 주려면 필드를 하나씩 손으로 옮겨 적어야 했다.
  - **뜨는 길은 이미 있던 것을 쓴다.** `ComponentSnapshot`·`CaptureComponent`·`ApplyComponent`(D-72·D-76)가 오브젝트
    삭제와 복사에 쓰이던 그 길이다. 클립보드는 스냅샷 하나다.
  - **오브젝트 클립보드와 따로 산다.** 하나로 합치면 오브젝트를 복사해 둔 채로 컴포넌트를 옮기는 순간 둘 중 하나가
    지워진다. 프로젝트를 닫을 때 둘 다 비운다 - 값 안에 이 프로젝트의 에셋 번호가 들어 있다.
  - **붙여넣기는 커맨드다.** 기존은 붙여넣기를 되돌릴 수 없었다(커맨드를 거치지 않고 바로 역직렬화했다). 우리는
    `AddComponentCommand` 가 값을 들고 붙이므로 되돌리기는 떼는 것이고 다시 하기는 값까지 돌아온다. 값을 못 써 넣으면
    붙인 것도 도로 뗀다 - 기본값짜리 반쪽을 남기고 성공했다고 말하지 않는다.
  - **`값만 붙여넣기` 는 기존에 없던 것이다.** 기존은 늘 같은 타입을 하나 **더** 붙였는데, `Transform2D` 처럼 하나만
    있어야 뜻이 서는 타입에서는 쓸 수 없는 손짓이다. 떠 둔 것이 그 컴포넌트와 같은 타입일 때만 켜지고
    (`CanPasteComponentValues`), 덮기 전 값을 먼저 뜨지 못하면 덮지 않는다(D-76 과 같은 규칙). 하나 더 붙이는 쪽도
    기존 그대로 남겨 두었다 - 같은 타입을 여럿 붙이는 컴포넌트가 있다.
  - 프로퍼티를 등록하지 않은 타입은 **복사부터 거절한다.** 붙여 봐야 기본값 하나가 생길 뿐이고, 거절한 복사는
    클립보드를 건드리지 않는다.
  회귀 테스트(`TestCopyingAComponentPastesItsValuesOntoAnotherObject`): 값째로 붙는다, 되돌리면 떨어지고 다시 하면
  값까지 돌아온다, 한 번 더 붙이면 슬롯이 는다, 값만 붙이면 슬롯이 늘지 않고 되돌리면 옛 값이 돌아온다, 다른 타입에는
  덮지 않는다, 뜰 수 없는 타입은 복사가 거절되고 클립보드가 그대로다, 프로젝트를 닫으면 비운다.
  뮤테이션: 값 적용 건너뛰기, 복사 실패 무시, 닫을 때 비우지 않기, 값 붙여넣기의 되돌리기 비우기, 타입 검사 빼기 -
  다섯 모두 테스트가 죽는다.
  실제 에디터: 한 오브젝트의 `Transform2D` 를 복사해 다른 오브젝트에 붙이면 슬롯이 하나 늘며 값이 따라오고,
  `값만 붙여넣기` 는 있던 슬롯의 값만 바뀐다. 둘 다 `편집 > 실행 취소` 로 돌아온다. 클립보드가 비어 있으면 회색이다.

- **D-166. 붙여넣기가 하나 모자랐다 - `자식으로 붙여넣기`(Ctrl+Shift+V).** (2026-09-23)
  기존 단축키 표(`CEditorShortcutManager`)의 `PasteObjectsAsChild` 자리다. 우리 표에는 `Paste` 만 있어서, 복사한 것을
  고른 오브젝트 **안에** 넣으려면 붙여넣고 나서 계층에서 다시 끌어다 넣어야 했다.
  - `EditorApplication::PasteClipboard(bool asChild = false)` 하나로 둘을 모두 처리한다. 기본값은 지금까지와 같은
    형제 붙이기(고른 것의 부모 밑)이고, `asChild` 면 고른 것이 곧 부모다. 커맨드는 그대로 `PasteObjectsCommand` 라
    되돌리기도 한 번이다. **고른 것이 없으면 형제 붙이기와 똑같이 뿌리에 붙는다** - 붙일 곳이 없다고 거절하면
    빈 계층에서 키가 먹통이 된다.
  - 들어가는 자리는 셋이고 전부 같은 곳을 부른다: 편집 메뉴(`DrawShortcutItem`), 계층 줄의 오른쪽 단추 메뉴
    (`EditorActions::DrawPasteAsChildItem` - 메뉴를 연 그 줄이 곧 부모이므로 먼저 그 줄을 고른 것으로 삼는다), 단축키 표.
    빈자리 메뉴에는 넣지 않는다 - 부모가 없는 자리다.
  - 단축키는 `Ctrl+Shift+V` 다. 누른 키를 재는 `Pressed` 가 `KeyShift` 를 **정확히** 견주므로 위에 있는 `Ctrl+V` 가
    먼저 잡아채지 않는다. 할 수 있는지 재는 값(`CanExecute`)은 `클립보드 + 고른 것`이고, 메뉴의 회색 여부도 같은 값을 본다.
  회귀 테스트(`TestCopyAndPasteMakeASiblingAndSelectIt` 에 이어 붙였다): 자식으로 붙이면 고른 것 안에 들어가고 되돌리면
  빠진다, 고른 것이 없으면 뿌리에 붙는다, 표의 글자가 `Ctrl+Shift+V` 이고 고른 것이 없으면 할 수 없다.
  뮤테이션: `asChild` 를 무시하게 되돌리기, `CanExecute` 에서 고른 것 검사 빼기 - 둘 다 테스트가 죽는다.
  실제 에디터: 오브젝트 둘 중 첫째를 복사하고 둘째 줄에서 `자식으로 붙여넣기` → 둘째 밑에 들어가고, 편집 메뉴의
  `실행 취소` 로 되돌아온다. 클립보드가 비어 있을 때는 두 붙여넣기가 모두 회색이다.

- **D-165. 인스펙터에서 스프라이트 프레임을 고른다. 그리고 프로젝트를 다시 열면 터지던 것.** (2026-09-23)
  기존 인스펙터의 `DrawSpriteFramePickRow` 다. `frameIndex` 줄 밑의 단추를 누르면 스프라이트 뷰어가 그 시트로 열리고,
  칸을 누르면 그 번호가 커맨드로 들어간다. 번호를 외워 치는 대신 그림을 보고 고른다 - 칸이 마흔 장을 넘으면 번호만으로는
  찾을 수 없다.
  - **인스펙터는 여전히 컴포넌트 타입을 모른다.** 기존은 타입마다 그리는 법을 인스펙터가 알았다. 우리는 (타입, 필드) →
    그리는 함수 표(`InspectorFieldExtras`)를 두고, 인스펙터는 맨 위 필드마다 그 표를 묻기만 한다. 매 프레임 도는 길이라
    글자가 아니라 `ComponentTypeId` 와 인턴한 `NameId` 를 견준다. 리플렉션 메타에 넣는 길은 `PropertyEditInfo` 가
    스크립트 DLL 경계를 넘는 POD(크기 단언)라 접었다.
  - 줄은 **값 칸**에 둔다. 처음에 줄 전체(`FullRow`)로 두었더니 첫 칸(라벨 칸)에 그려져 라벨 칸이 넓어지고 위의 모든
    값 칸이 밀렸다(에셋 칸을 찾는 테스트가 그래서 깨졌다). 못 누르는 까닭("스프라이트를 먼저 지정하세요")은 툴팁이 말한다 -
    옆에 글로 두면 좁은 칸에서 잘렸다.
  - **고르는 동안 고른 것을 바꾸지 않는다.** 뷰어는 열면서 그 그림을 고른 에셋으로 삼는데(옵션 칸 때문이다), 그러면
    인스펙터가 오브젝트를 떠나 방금 고친 `frameIndex` 가 보이지 않았다(실제 에디터에서 그랬다).
  - 필드 이름으로 커맨드의 길을 만드는 기즈모의 지역 함수를 `SetPropertyCommand::MakeFieldPath` 로 올려 둘이 같이 쓴다.
  - **`CloseProject` 가 이 프로젝트를 가리키는 것을 다 비운다.** 고른 것·오브젝트 번호·되돌리기 더미는 프로젝트를 바꾸는
    쪽만 비웠다 - `CloseProject` 뒤에 바로 다시 열면 옛 번호가 죽은 오브젝트를 가리켰다.
  - **그림·외곽선 캐시가 죽은 에셋 시스템을 가리켰다.** 그 둘은 UI 를 켤 때 한 번 이어 두는데, 에셋 시스템은 프로젝트를
    열 때 생기고 닫을 때 사라진다. **프로젝트를 다시 열고 그림을 하나 달라고 하면 그 자리에서 터졌다** - 테스트가 거기서
    죽어서 찾았고, 실제 에디터에서도 프로젝트를 바꾼 뒤 그림 하나에 꺼진다는 뜻이다. 열 때마다 다시 잇고(`BindAssetTools`)
    닫을 때 끊는다. 회귀 테스트: 그림이 있는 프로젝트를 열어 썸네일을 받고, 닫고, 다른 프로젝트를 열어 다시 받는다.
  실제 에디터: 오브젝트에 `SpriteRenderer2D` 를 붙이고 walk.png 를 지정한 뒤 "프레임 고르기" → 뷰어의 넷째 칸 → 돌아오니
  오브젝트가 그대로 골라져 있고 `frameIndex` 가 3, 캔버스 뷰에 노란 칸이 보인다. 뮤테이션: 칸을 커맨드로 쓰지 않기,
  고르는 동안 선택 바꾸기, 프로젝트 열 때 캐시 다시 잇지 않기 - 각각 되돌리면 죽는다.

- **D-164. 경로 칸에 "찾아보기" 가 선다(기존 `ImPathField`).** (2026-09-23)
  열림으로 두었던 까닭(플랫폼에 폴더 고르기가 없다)이 D-160 에서 풀렸다. 기존은 경로 칸과 단추를 짝지은 함수
  (`DrawReadOnlyPathWithFolderBrowse`·`...FileBrowse`)를 빌드 설정 창에서 썼다. 우리는:
  - **`Widget::PathField`**: 글자 칸 + 폴더 그림 단추(툴팁 "찾아보기"). 단추는 **알리기만 한다** - 대화상자는 막히는
    호출이라 프레임 안에서 열 수 없다(D-93).
  - **`EditorApplication::RequestBrowsePath`**: 프레임이 끝난 뒤 폴더 또는 파일(종류를 걸어) 대화상자를 열고, 고른 경로를
    **기준 폴더 기준 상대경로**로 돌려준다. 기준은 프로젝트 폴더이고, 캔버스 경로는 에셋 폴더다. 절대경로로 적으면
    프로젝트를 옮기는 순간 깨진다. 취소하면 아무것도 돌려주지 않는다.
  - **`MakeProjectRelativePath`·`MakeFolderRelativePath`**(JBroHost): `ResolveProjectRelativePath` 의 거꾸로. 대소문자와
    `\`·`/` 를 가리지 않고, `C:/Game` 과 `C:/GameAssets` 를 가른다. 밖의 경로는 그대로다.
  - 프로젝트 설정의 경로 여섯(`AssetDirectory`·`ScriptSourceDirectory`·`ScriptOutputLibraryPath`(*.dll)·
    `LastOpenedCanvasPath`(*.jcanvas)·`OutputDirectory`·`StartupCanvas`(*.jcanvas))이 한 함수(`DrawPathValue`)로 선다.
  처음에는 기존처럼 "찾아보기..." 글자 단추였는데, 오른쪽 도크의 좁은 설정 창에서 단추가 칸을 먹어 경로가 몇 글자만
  보이고 단추마저 잘렸다(실제 에디터에서 그랬다). 폴더 그림 단추로 바꿔 경로가 읽힌다.
  확인: 실제 에디터에서 폴더 단추 → "폴더 선택" 대화상자 → 프로젝트의 `Assets\art` 를 고르면 칸에 `Assets/art` 가 들어간다.
  테스트: 상대경로 여섯 경우, 요청이 그 프레임에는 돌아오지 않고 다음 틱에 한 번 폴더로 묻고 `Contents/Art` 로 돌아오며,
  취소하면 돌아오는 것이 없다. 상대경로 바꾸기를 빼면 테스트가 죽는다.

- **D-365. 네트워크: 소유권을 클라이언트에 넘기고 그 쓰기를 서버가 받아 퍼뜨린다. 스크립트가 쓰는 예시를 두고, 시험은 루프백에만 묶어 방화벽을 묻지 않는다.**
  (2026-11-03, [network-plan.md](./network-plan.md) §3-9·§3-10)
  D-126 뒤로 네트워크는 그대로였고, 계획서 §3-9 의 남은 것 가운데 셋을 집었다.
  (1) **방화벽.** 시험이 모든 주소에 묶어 Windows 가 허용을 물었다 - 관리자 권한이라 시험 중에 답할 수 없고 그 자리에서 멈춘다.
  `IDatagramSocket::BindLoopback` 과 `Transport::ListenLoopback` 으로 WS·UDP 를 함께 루프백에만 묶고, 망에 포트를 여는 대조
  하나만 `JBRO_NET_OPEN_PORT=1` 로 가뒀다.
  (2) **스크립트 예시.** 블록 바인딩은 이미 시험이 지켰고 없던 것은 쓰는 쪽이었다 - `ProbeNetworkedScript` 가 값 서비스 둘로
  멀티플레이를 적고, 엔진 시험이 같은 표면으로 두 호스트를 돌린다. 계약 하나를 적었다: **메시지는 도착한 프레임에 꺼낸다.**
  (3) **소유 위임.** 1 단계 - `HelloAck` 이 클라이언트에게 그 연결의 번호를 알리고(`ProtocolVersion` 2), 소유자는 복제 서버의
  오브젝트 기록에 살며 스폰과 `ReplicationOwnerMessage` 로 간다. 권한이 오브젝트마다가 되었다. 2 단계 - 소유자의 쓰기가
  `ReplicationOwnedStateMessage` 로 올라가고, **서버는 보낸 연결이 소유자일 때만 받는다**. 클라이언트는 자기 것에 스냅숏을
  입히지 않는다. 시험 +4, 변이 12/12 잡힘.
  **막힌 것**: 프리팹 스폰은 엔진에 프리팹 구현이 없어(`PrefabSpawner` 는 선언만) 네트워크에서 할 수 있는 일이 없다 - §3-10.
  **남은 것**: 예측·되감기, wss, POSIX, 네이티브 WebRTC, DTLS·TURN, 워커 I/O, 시그널링 서버 옵션, 웹 접착 검증(§3-11).

## Assumptions

- 대상은 `Documents/GitHub/JBroEngine` 신규 리포다. 기존 엔진은 **읽기 전용 기준**으로만 쓴다.
- 기초가 서면 기존 엔진을 이 구조로 마이그레이션한다.
- Windows / D3D12 를 먼저 세웠다. D3D11(D-107)·Vulkan(D-108)이 같은 계약 위에 섰다. WebGPU / Android 는
  모듈 규칙만 유지한 채 뒤로 미룬다.

## Historical Findings — 신규 리포 vs 기존 엔진

> Stage B/C 직후 작성한 비교 스냅샷이다. 아래 `잔여`와 `담당` 열은 현재 상태가 아니며,
> 구현 여부는 문서 상단의 Current Audit Snapshot과 현재 코드·테스트로 확인한다.

기존 엔진 구조 (읽어서 확인한 것):

```
CGameCanvas
 ├─ TObjectPool<CGameObject> m_objectPool        청크 32슬롯 · 주소 불변 · ForEachObject
 ├─ m_componentPools  정렬 [TypeKey → TObjectPool<T>]   ForEach<T>
 ├─ m_layers          CGameLayer
 └─ 시스템 소유       AddSystem<TSystem>

CGameObject : GameInstance, EnableSafeFromThis
 ├─ Transform2D Local / WorldTransform2D World          ← 멤버
 ├─ SafePtr<CGameLayer> m_layer                          ← GetLayerIndex() O(1)
 ├─ SafePtr<CGameObject> m_parent / m_children           ← 계층도 멤버
 └─ vector<SafePtr<CComponent>> m_components             ← 논리 소유
```

| # | 항목 | 기존 엔진 | Stage B/C 결과 | 잔여 | 담당 |
|---|---|---|---|---|---|
| F1 | 중간 계층 | Canvas 직접 | Canvas 직접 (World 제거됨) | — | ✓ |
| F2 | 오브젝트 식별 | InstanceGuid | `InstanceId` (24B `Ref`) | 생성 시 발급 (D-20) | W-ref |
| F3 | 컴포넌트 소유 | 오브젝트 `vector<SafePtr>` | 오브젝트 `Array<raw*>` | SafePtr 리트로핏 | W-ref |
| F4 | Transform | 오브젝트 멤버 (기존은 2D-only) | 컴포넌트 (POD) | `ComponentBase` 파생 유지 | W-framework (B5). D-3 완화됨 |
| F5 | 컴포넌트 성격 | 다형성 | 여전히 POD (일부) | `ComponentBase` 파생 | W-framework (B5) |
| F6 | 계층 | 오브젝트 멤버 | 오브젝트 멤버 (raw*) | SafePtr 리트로핏 | W-ref |
| F7 | 레이어 소속 | `SafePtr<Layer>` + O(1) 인덱스 | `uint32 m_layerIndex` 만 | `SafePtr<Layer>` + 인덱스 캐시 | W-ref |
| F8 | 순회 | `ForEach<T>` | `Canvas::ForEach<T>` 시그니처만 | 구현 | W-ref |
| F9 | ComponentTypeId | `MakeStableTypeId` | `MakeStableTypeId` 있음 | 사용 강제 | W-framework (B5) |
| F10 | 활성 게이트 | `IsActiveComponent()` 단일 | `ComponentBase::IsActiveComponent` 있음 | 모든 시스템 사용 | W-framework |
| F11 | 오브젝트 속성 | Tag/Flags/creationOrder | Tag/Flags 있음, order 는 InstanceId 흡수 | — | ✓ |
| F12 | 멀티 컴포넌트 | 같은 타입 여러 개 | 저장 구조 미지원 | B11 지원 | W-framework |
| F13 | 안정 식별자 | `File::Guid` + `Guid128` | `InstanceId uint64` | — | ✓ |
| F14 | 참조 시스템 | `Ref<T>` 5카테고리 + SafePtr | `Ref<T>` 24B 골격 | 구현 · GameObjectHandle | W-ref |

### 신규 리포 자체 결함

| # | 결함 | 담당 |
|---|---|---|
| F16 | 공통 모듈이 차원에 오염 (`GameSystem` 에 `RenderWorld2D`) | W-framework (D1) — 이미 스켈레톤에서 제거됨. 확인만 |
| F17 | Platform 이 GraphicsApi/SurfaceHandle 때문에 RHI 를 include | W-platform (D2 재정의: RHI→Platform 방향) |
| F18 | `IPlatform::CreateWindow` / `DestroyWindow` 가 Win32 매크로와 충돌 | W-platform (D3) |
| F19 | 합성 루트가 둘 (EngineInstance vs EditorApplication) | W-host (D4) |
| F20 | `Physics2DSystem` 이 System + Service 겸함 | W-framework (System) + W-host (Service) |
| F21 | `GameScript` 차원 종속 (`OnCollisionEnter(Collision2D&)`) | W-framework (D5) |
| F22 | `TObjectPool` 주소 안정성 계약이 문서화 안 됨 | W-ref (F6) |

## Success Criteria

- 신규 트리에 `Entity` 정수 ID, `CWorld`, `Query<A,B>`, POD 컴포넌트가 남아 있지 않다.
- `Canvas` 가 오브젝트 풀과 타입별 컴포넌트 풀을 직접 소유한다.
- `Canvas`와 공통 `Layer`는 JBroRuntime에 한 번만 정의되며 Framework별 복제본이 없다.
- Runtime `Layer`에는 2D 합성 상태가 없고, 해당 상태는 Framework2D의 `Layer2D`가 소유한다.
- 3D 게임 구성은 Framework2D 없이 Runtime Canvas의 오브젝트·컴포넌트·시스템 실행 경계를 사용한다.
- 시스템이 `ForEach<T>` 로 컴포넌트 풀을 순회한다.
- 네임스페이스가 §10.1 표대로 적용되고 타입 접두사가 없다(`I` / `m_` 제외).
- 차원 독립 공개 값 타입은 JBroCore에 단 하나만 정의되며 Framework 임시 중복 정의가 없다.
- **스크립트가 `GameObjectHandle` 로 GameObject 를, `Ref<T>` 로 나머지를 본다** (실 객체 참조 없음).
- **`GameObjectHandle` 을 `if` 없이 호출해도 크래시가 없고 로그가 남는다.**
- `Ref<T>` 가 24B 이고 프레임 루프에서 식별자 조회가 0 회다.
- 게임 스크립트 DLL 을 재로드해도 호스트가 살아 있고 참조가 복구된다.
- 모듈 간 역방향 include 0 건, 2D 스크립트 타깃에서 Framework3D include 시 컴파일 실패.
- 테스트가 Debug / Release x64 양쪽에서 통과한다.

## Historical Verification Snapshot — 워크트리 분할 시점

> 아래 체크박스는 당시 검증 기록이며 현재 완료표가 아니다. 특히 `~` 표시는 증거가 보존되지 않은
> 항목이다. 현재 통합 검증 상태는 상단 Current Audit Snapshot을 갱신해 기록한다.

- [x] Debug x64 / Release x64 전체 빌드 (Stage A~C+Types 이식 시점)
- [x] `JBroTests` Debug / Release 통과 (~)
- [x] 모듈 간 역방향 include 0 건 (~)
- [x] 경계 음성 테스트 2 건 (~)
- [ ] 5개 워크트리 병합 후 전체 재빌드 + 테스트
- [ ] 잔여 검색: `Entity`, `CWorld`, `Query<`, `dynamic_cast`, `Manager`, `C` 접두, 매직 TypeId
- [ ] 사용자 스크립트 타깃 음성 테스트 (W-build 의 E2 최종 형태)
- [ ] 스크립트 DLL 재로드 후 호스트 생존 및 `Ref` 복구 (W-host H6)
- [ ] `GameObjectHandle` 무효 접근이 `if` 없이 안전 (W-ref)

## Historical Progress — 워크트리 분할 이전

### Stage A · 빌드 단위 분리 (완료)

Stage A 결과 상세는 아래 [Historical Review Snapshots](#historical-review-snapshots) 참조.

### Stage B0 · 골격 선언 (완료 · `ce2ce97`)

각 워크트리가 나중에 채울 타입·함수의 이름·시그니처만 확정. `InstanceId`, `InstanceIdGenerator`,
`InstanceHandle`, `InstanceRef`, `Ref<T>` (24B POD, static_assert 3종), `EngineContext` /
`SystemContext` / `ServiceContext` + `BindSystemContext` / `BindServiceContext`.

### Stage B · ECS 제거 (완료 · `76fad39`)

- ECS 헤더/소스 삭제 (`Core/ECS/*`, `Runtime/World.*`, `ComponentPoolTests.cpp`)
- `TObjectPool<T>` · `StableTypeId` · `MakeStableTypeId` 도입
- `GameObject` / `ComponentBase` 실 클래스 (raw pointer 판)
- `Canvas` 가 오브젝트/컴포넌트 풀 직접 소유

### Stage C · 네임스페이스와 이름 (완료 · `76fad39`)

- `namespace JBro::Engine` → `namespace JBro` 전 파일
- `CCanvas` / `CLayer` → `Canvas` / `Layer`
- Framework2D 컴포넌트 → `JBro::Component::X2D`
- Framework2D 시스템 → `JBro::System::X2DSystem`
- Framework3D 대칭 정리

### Stage Types · JBro 값타입 이식 (완료 · `9fa0cb1`)

- 기존 엔진의 `Utillity/Types/*` 17개 헤더를 `JBroCore/Include/JBro/Types/` 로 이식
- 모두 `namespace JBro` 로 감쌈 (`StrongTypeOps.h` 매크로 파일 제외)
- 스켈레톤 리트로핏: `std::vector` → `Array`, `std::unordered_map` → `Table`, `std::make_unique` → `MakeOwnerPtr`
- Debug/Release · 테스트 통과

### Stage 워크트리 분기 (이후 철회됨)

당시 `main` 브랜치에서 5개 워크트리를 생성했다:
- `work/build` · `work/platform` · `work/framework` · `work/ref` · `work/host`

각 워크트리의 상세 작업은 [Success Criteria](#success-criteria) 위 링크된 5개 문서에.

## Historical Risks — 워크트리 분할 시점

> W-ref/W-host 병합 순서 등 아래 내용은 현재 작업 지시가 아니다. 아직 유효한 리플렉션·핫 리로드
> 위험은 Current Audit Snapshot과 Success Criteria에서 별도로 추적한다.

- **W-ref 가 가장 크다.** SafePtr 이식 + GameObject 리트로핏 + Canvas 실 구현 + Ref<T> 몸통
  + GameObjectHandle 신설. 서브 브랜치로 나눠 진행 권장.
- **W-host 는 W-ref 와 W-platform 병합 후에만 병합 가능**. 순서 강제.
- W-framework 는 컴포넌트 몸통 완성이 W-ref 의 Canvas 구현에 의존. rebase 필수.
- **리플렉션이 없다.** H5 (핫 리로드 시 Ref 캐시 무효화) 와 F4 (로드 시 InstanceId 패치업) 는
  리플렉션 없이는 계약만 정할 수 있다. 실동작은 리플렉션 붙을 때.
- **기존 엔진 마이그레이션 시 `ScriptAPI.h` 가 공개 표면 정의 역할**을 한다는 당시 계획이었다.
  현재 SDK/Dist 미러는 존재하지 않으며 ScriptAPI의 차원별 공개 표면은 별도 확정이 필요하다.

## 보류

필요해질 때 승격한다.

- Framework / Core / Runtime 등의 DLL 화 (D-14). 별도 exe 를 여럿 띄우게 되면 재검토.
- RHI DLL 화와 런타임 RHI 교체. 두 번째 Windows 백엔드가 생기면.
- `JBroVulkanRHI` / `JBroWebGPURHI` 프로젝트 승격, Android 플랫폼.
- 디바이스 로스트 런타임 복구 (D-16).
- 에디터 Play 모드 "정지 시 원상복구". Canvas 두 벌이 필요해지면 핸들 타입을 재검토해야 한다.
- 리플렉션 시스템 (F4 · H5 실동작 전제).

## Historical Review Snapshots

### Stage A (완료)

#### Changed

- 단일 `JBroEngine.vcxproj` 를 모듈 10 개 + `JBroTests` exe 로 분해.
- 헤더를 `Modules/<Mod>/Include/JBro/<Name>/` 로 재배치, 참조를 `<JBro/…>` 로 전부 교체.
- `JBro.Common.props` 로 toolset · C++20 · 경고 · 출력 경로를 한 곳에서 상속.
- `JBroFramework` 를 `JBroRuntime` 에 흡수해 상호 의존 해소.

#### Verified

- Debug / Release x64 클린 빌드 성공, 경고 0 건.
- `JBroTests.exe` 양쪽 통과.
- 모듈 간 역방향 · 미허용 include 0 건.
- 경계 음성 테스트 2 건 모두 `C1083` 으로 실패 확인 후 프로브 제거, 재빌드 정상.

### Stage B0 / B / C / Types (완료)

#### Changed

- `Stage B0`: `InstanceId` · `InstanceHandle` · `Ref<T>` · Context 3종 시그니처 확정.
- `Stage B`: ECS 걷어내고 `TObjectPool<T>` · `StableTypeId` · `GameObject` · `ComponentBase` 도입.
- `Stage C`: `JBro::Engine` → `JBro` 전 파일 · `CCanvas`/`CLayer` → `Canvas`/`Layer` ·
  컴포넌트/시스템 서브네임스페이스 정리.
- `Stage Types`: 기존 엔진의 `Array` · `Table` · `String` · `Float` · `Int` 등 17개 타입 헤더 이식,
  스켈레톤을 JBro 컨테이너로 리트로핏.

#### Verified

- Debug / Release x64 클린 빌드, 경고 0 건, 오류 0 건.
- `JBroTests` Debug / Release 통과.

#### Not Verified

- 오브젝트 풀 실 구현 (`TObjectPool<T>::Create/Destroy/ForEachLive` 몸통) — W-ref 몫.
- 컴포넌트 풀 실 구현 (`Canvas::AttachComponent<T>` 등) — W-ref 몫.
- 5개 F2D 시스템의 `OnUpdate` 몸통 — W-framework 몫.
- Renderer 실 구현 — W-platform 몫.
- 스크립트 DLL 로드/재로드 — W-host 몫.

### Stage 워크트리 (당시 진행 중 · 현재 아님)

당시에는 각 워크트리 문서에서 독립적으로 관리했다. 현재는 `main` 단일 워크트리만 사용한다.
