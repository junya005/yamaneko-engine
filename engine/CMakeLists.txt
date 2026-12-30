# 依存パッケージの検索
find_package(glm CONFIG REQUIRED)
find_package(unofficial-sodium CONFIG REQUIRED)
find_package(SDL2 CONFIG REQUIRED)
find_package(SDL2_image CONFIG REQUIRED)
find_package(SDL2_ttf CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(assimp CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(EnTT CONFIG REQUIRED)
# 将来追加する物理エンジン:
# find_package(Jolt CONFIG REQUIRED)
# find_package(box2d CONFIG REQUIRED)

# ==============================================================================
# yamaneko_core（純粋ロジック・CQRS・物理・実行パイプライン）
# ==============================================================================
file(GLOB_RECURSE CORE_PUBLIC_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/core/include/*.h"
)
file(GLOB_RECURSE CORE_PRIVATE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/core/src/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/core/src/*.cpp"
)

add_library(yamaneko_core STATIC
    ${CORE_PUBLIC_HEADERS}
    ${CORE_PRIVATE_SOURCES}
)

target_compile_features(yamaneko_core PUBLIC cxx_std_23)

# include/ のみ PUBLIC に公開し、src/ は内部実装（Impl）として隠蔽
target_include_directories(yamaneko_core
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/core/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/core/src"
)

# 公開ヘッダ（Transform / Math）が使う GLM のみ PUBLIC、物理SDK等は PRIVATE に閉じ込める
target_link_libraries(yamaneko_core
    PUBLIC
        glm::glm
        EnTT::EnTT
    PRIVATE
        unofficial-sodium::sodium
        # Jolt::Jolt
        # box2d::box2d
)

# ==============================================================================
# yamaneko_director（RHI・レンダラー・シーン・プラットフォーム抽象層）
# ==============================================================================
file(GLOB_RECURSE DIRECTOR_PUBLIC_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/director/include/*.h"
)
file(GLOB_RECURSE DIRECTOR_PRIVATE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/director/src/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/director/src/*.cpp"
)

add_library(yamaneko_director STATIC
    ${DIRECTOR_PUBLIC_HEADERS}
    ${DIRECTOR_PRIVATE_SOURCES}
)

target_compile_features(yamaneko_director PUBLIC cxx_std_23)

target_include_directories(yamaneko_director
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/director/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/director/src"
)

# core への単方向依存のみ PUBLIC とし、描画・メディアSDKはすべて PRIVATE で遮断
target_link_libraries(yamaneko_director
    PUBLIC
        yamaneko_core
    PRIVATE
        SDL2::SDL2
        SDL2_image::SDL2_image
        SDL2_ttf::SDL2_ttf
        glad::glad
        imgui::imgui
        assimp::assimp
        OpenGL::GL
)

# Visual Studio のソリューションエクスプローラー上でディレクトリ階層を維持
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES
    ${CORE_PUBLIC_HEADERS} ${CORE_PRIVATE_SOURCES}
    ${DIRECTOR_PUBLIC_HEADERS} ${DIRECTOR_PRIVATE_SOURCES}
)