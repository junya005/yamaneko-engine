# YamanekoEngine

[![C++23](https://img.shields.io/badge/C%2B%2B-23-blue.svg)](https://en.cppreference.com/w/cpp/23)
[![License](https://img.shields.io/badge/License-Apache%202.0-green.svg)](./LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Windows%20x64-lightgrey.svg)](#前提条件)
[![CMake](https://img.shields.io/badge/CMake-3.20%2B-064F8C.svg)](https://cmake.org/)

**YamanekoEngine** は、C++23 / SDL2 / OpenGL をベースとしたモジュール型ゲームエンジンおよびゲーム開発テンプレートです。
純粋なロジックを担う **Core** 層と、描画・RHI・シーン・プラットフォーム統合を担う **Director** 層の 2 層アーキテクチャを採用しており、`Setup.bat` / `Build.bat` と CMake + vcpkg プリセットにより、クローン後すぐに開発・テストを開始できます。

---

## 目次

- [主な特徴とアーキテクチャ](#主な特徴とアーキテクチャ)
- [前提条件](#前提条件)
- [クイックスタート](#クイックスタート)
- [ディレクトリ構成](#ディレクトリ構成)
- [基本的な使い方](#基本的な使い方)
- [ビルドオプションとスクリプト](#ビルドオプションとスクリプト)
- [テストの実行](#テストの実行)
- [使用ライブラリ](#使用ライブラリ)
- [ドキュメント](#ドキュメント)
- [ライセンス](#ライセンス)

---

## 主な特徴とアーキテクチャ

YamanekoEngine は、`engine/` 配下で以下の 2 つの静的ライブラリに責務を分離しています。

### 1. `yamaneko_core`（コア層）
プラットフォームや描画 SDK に依存しない純粋な基盤モジュールです（公開ヘッダの外部依存は GLM のみ）。

- **アプリケーション & 実行パイプライン**: `Application`、`EntryPoint`、`ExecutionPipline` による 9 段階のライフサイクル管理（`Initialize` → `BeginFrame` → `FixedUpdate` → `Update` → `LateUpdate` → `Render` → `Present` → `EndFrame` → `Shutdown`）
- **AI**: ビヘイビアツリー（`BehaviorTree`）およびブラックボード（`BTBlackBoard`）
- **設定・I/O・時間**: `Config`（ウィンドウ設定の読み書き）、`FileSystem`、`Time`
- **数学・物理**: `Math`、`Random`、`Transform`、`Collision`
- **デバッグ**: `Log` マクロによるログ出力

### 2. `yamaneko_director`（ディレクター層）
`yamaneko_core` への単方向依存を持ち、ゲーム実行に必要な入出力・描画・シーン管理を提供します。

- **RHI（Rendering Hardware Interface）**: `RHIDevice`、`RHICommandList`、`RHIBuffer`、`RHIShader`、`RHITexture` による抽象化と OpenGL バックエンド実装
- **レンダラー**: 3D メッシュ・モデル描画（`Mesh`, `Model`, `PrimitiveMesh`, `Vertex`）および UI 描画（`UIRenderer`）
- **シーン & オブジェクト管理**: `SceneManager`、`Scene`、`GameObject`、`Module`（コンポーネント指向の `Camera` 等）
- **プラットフォーム & 入力**: SDL2 ベースのウィンドウ・サーフェス（`Window`, `SDLRenderSurface`）、アセット読込（`MediaLoader`）、入力管理（`Input`, `KeyCode`）、Dear ImGui 統合（`ImGuiContext`）

---

## 前提条件

| ツール | 要件・備考 |
|---|---|
| **OS** | Windows x64 |
| **[Visual Studio 2022](https://visualstudio.microsoft.com/ja/vs/)** | **「C++ によるデスクトップ開発」** ワークロードが必要（C++23 対応） |
| **[Git](https://git-scm.com/)** | サブモジュール（vcpkg）の取得に使用 |
| **CMake 3.20 以上** | Visual Studio 2022 に同梱されているものでも可 |

---

## クイックスタート

### 1. リポジトリの取得

テンプレートとして使用する場合は、GitHub 上の **[Use this template]** から新しいリポジトリを作成し、サブモジュールを含めてクローンします。

```bat
git clone --recursive https://github.com/YOUR_USERNAME/YOUR_REPOSITORY.git
cd YOUR_REPOSITORY
```

> [!NOTE]
> `--recursive` を付けずにクローンした場合や ZIP でダウンロードした場合でも、次の `Setup.bat` が自動で `vcpkg` の取得と初期化を行います。

### 2. セットアップ（`Setup.bat`）

リポジトリルートの `Setup.bat` を実行します。

```bat
Setup.bat
```

`Setup.bat` は以下を自動実行します。
1. `vcpkg` サブモジュールの初期化（未取得時はクローン＆指定コミットのチェックアウト）
2. `vcpkg.exe` のブートストラップ
3. `cmake --preset vcpkg-windows` による依存パッケージのインストールと Visual Studio 用ビルド構成の生成

> [!TIP]
> vcpkg のバイナリキャッシュは `%LOCALAPPDATA%\YamanekoEngine\vcpkg_cache` に保存され、2 回目以降のクリーンビルドを高速化します。

### 3. ビルド・実行

#### 方法 A: バッチスクリプトでビルドする

```bat
Build.bat          :: Debug ビルド（デフォルト）
Build.bat Release  :: Release ビルド
```

ビルド完了後、`build\runtime\Debug\YamanekoGame.exe`（または `Release`）が生成されます。

#### 方法 B: Visual Studio 2022 で開く

1. Visual Studio 2022 を起動し、**「ローカルフォルダーを開く」** からリポジトリルートを選択する
2. `CMakePresets.json` により **Windows x64 (vcpkg)** プリセットが自動で読み込まれる
3. スタートアップアイテムとして **`YamanekoGame.exe`** を選択し、**F5** キーでビルド・実行する

> [!NOTE]
> ポストビルド処理により、`assets/` ディレクトリおよび vcpkg 依存ライブラリのライセンス一覧（`licenses/`）が実行ファイルと同じディレクトリへ自動コピーされます。

---

## ディレクトリ構成

```text
yamaneko-engine/
├── engine/                     # エンジン本体
│   ├── CMakeLists.txt          # yamaneko_core / yamaneko_director ターゲット定義
│   ├── core/                   # コア層（Application, ExecutionPipline, AI, Math, Physics, Log 等）
│   └── director/               # ディレクター層（RHI/OpenGL, Renderer, Scene, Input, Window, SDL/ImGui）
├── runtime/                    # ゲームランタイム（YamanekoGame 実行ターゲット）
│   └── src/                    # エントリーポイント（main.cpp, GameApp.h, サンプルシーン）
├── tests/                      # GoogleTest ユニットテスト（yamaneko_tests）
├── assets/                     # ゲームアセット（シェーダー等）
├── vcpkg/                      # vcpkg パッケージマネージャー（Git サブモジュール）
├── Setup.bat                   # 初回セットアップ用スクリプト
├── Build.bat                   # CLI ビルド用スクリプト（Debug / Release）
├── CleanCache.bat              # ビルド成果物・バイナリキャッシュ削除スクリプト
├── CMakeLists.txt              # ルート CMake ビルド定義（C++23）
├── CMakePresets.json           # CMake プリセット（vcpkg-windows）
├── vcpkg.json                  # 依存ライブラリマニフェスト
├── Doxyfile                    # Doxygen API ドキュメント設定
└── LICENSE                     # Apache License 2.0
```

---

## 基本的な使い方

`runtime/src/main.cpp` で `yamaneko_engine::CreateApplication()` を実装し、`Application` を継承したクラス（例: `runtime/src/GameApp.h`）を返します。`Director` を `ExecutionPipline` にアタッチすることで、ウィンドウ生成・描画・シーン更新などのディレクション機能が有効になります。

```cpp
// runtime/src/GameApp.h（抜粋）
class GameApp : public yamaneko_engine::Application {
public:
    GameApp() {
        director_ = std::make_unique<yamaneko_engine::director::Director>();
    }

    void OnInitialize(yamaneko_engine::Config::EngineConfigData& config) override {
        yamaneko_engine::director::SceneManager::Initialize(std::make_unique<TitleScene>());
        yamaneko_engine::director::SceneManager::AddScene(std::make_unique<MainScene>());
    }

    void OnConfigureExecutionPipline(yamaneko_engine::ExecutionPipline& execution_pipline) override {
        director_->AttachToExecutionPipline(execution_pipline);
    }

    void OnShutdown() override {
        yamaneko_engine::director::SceneManager::Shutdown();
    }

private:
    std::unique_ptr<yamaneko_engine::director::Director> director_;
};
```

ウィンドウタイトルや解像度などの初期設定は `Config::EngineConfigData` / `Config::WindowConfig`（デフォルト `1280x720`、VSync 有効）で管理されます。

---

## ビルドオプションとスクリプト

### CMake オプション

| オプション | デフォルト | 説明 |
|---|---|---|
| `YAMANEKO_BUILD_RUNTIME` | `ON` | ゲームランタイム実行ファイル（`YamanekoGame`）をビルドする |
| `YAMANEKO_BUILD_EDITOR` | `OFF` | 統合エディタターゲットをビルドする |
| `BUILD_TESTING` | `ON` | `tests/` 配下のユニットテスト（`yamaneko_tests`）をビルドする |

### メンテナンス用スクリプト

- **`CleanCache.bat`**: 対話形式でローカルのビルド成果物（`build/`, `out/`, `vcpkg_installed/`）および `%LOCALAPPDATA%\YamanekoEngine\vcpkg_cache` のバイナリキャッシュを削除します。削除後は再度 `Setup.bat` を実行してください。

---

## テストの実行

`tests/` には GoogleTest を用いたユニットテスト（`yamaneko_tests`）が含まれています。ビルド後、CTest で実行できます。

```bat
ctest --test-dir build -C Debug --output-on-failure
```

---

## 使用ライブラリ

依存パッケージは `vcpkg.json` により管理されています。

| ライブラリ | 用途 |
|---|---|
| [SDL2](https://www.libsdl.org/) | ウィンドウ作成・イベント処理・入力基盤 |
| [SDL2_image](https://github.com/libsdl-org/SDL_image) | 画像読み込み（`libjpeg-turbo` 対応） |
| [SDL2_ttf](https://github.com/libsdl-org/SDL_ttf) | フォント・テキスト描画 |
| [OpenGL](https://www.opengl.org/) / [glad](https://glad.dav1d.de/) | グラフィックス API・OpenGL 関数ローダー |
| [GLM](https://github.com/g-truc/glm) | ベクトル・行列などの 3D 数学ライブラリ |
| [Dear ImGui](https://github.com/ocornut/imgui) | デバッグ・UI 構築（SDL2 + OpenGL3 バックエンド） |
| [Assimp](https://github.com/assimp/assimp) | 3D モデル読み込み |
| [GoogleTest](https://github.com/google/googletest) | ユニットテストフレームワーク |

---

## ドキュメント

リポジトリルートの `Doxyfile` および `.github/workflows/doxygen.yml` により、Doxygen + Graphviz を用いた API ドキュメント生成が構成されています。ローカルで生成する場合は、Doxygen インストール後にリポジトリルートで以下を実行します。

```bat
doxygen Doxyfile
```

---

## ライセンス

本プロジェクトは **Apache License 2.0** の下で公開されています。詳細は [LICENSE](./LICENSE) を参照してください。
