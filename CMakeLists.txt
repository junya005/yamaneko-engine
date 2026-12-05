cmake_minimum_required(VERSION 3.20)
project(YamanekoEngineProject VERSION 0.7.0 LANGUAGES CXX)

# C++23 標準設定
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options("/utf-8")
endif()

# ビルド対象ターゲットの切り替えオプション
option(YAMANEKO_BUILD_RUNTIME "Build standalone game runtime executable" ON)
option(YAMANEKO_BUILD_EDITOR  "Build integrated editor executable" OFF)

# 実行ファイル向けポストビルド処理（ライセンス収集 & assets コピー）の共通関数
function(yamaneko_configure_app_post_build TARGET_NAME)
    if(DEFINED VCPKG_INSTALLED_DIR AND DEFINED VCPKG_TARGET_TRIPLET)
        set(VCPKG_SHARE_DIR "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}/share")
        file(GLOB VCPKG_COPYRIGHT_FILES "${VCPKG_SHARE_DIR}/*/copyright")

        foreach(COPYRIGHT_FILE ${VCPKG_COPYRIGHT_FILES})
            get_filename_component(PORT_DIR "${COPYRIGHT_FILE}" DIRECTORY)
            get_filename_component(PORT_NAME "${PORT_DIR}" NAME)

            if(PORT_NAME MATCHES "^vcpkg-")
                continue()
            endif()

            add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:${TARGET_NAME}>/licenses"
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${COPYRIGHT_FILE}"
                    "$<TARGET_FILE_DIR:${TARGET_NAME}>/licenses/${PORT_NAME}-LICENSE.txt"
            )
        endforeach()
    endif()

    set(ASSETS_SRC_DIR "${CMAKE_SOURCE_DIR}/assets")
    set(ASSETS_DEST_DIR "$<TARGET_FILE_DIR:${TARGET_NAME}>/assets")

    if(EXISTS "${ASSETS_SRC_DIR}")
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${ASSETS_SRC_DIR}"
                "${ASSETS_DEST_DIR}"
        )
    endif()
endfunction()

# エンジン本体
add_subdirectory(engine)

# ゲームランタイム
if(YAMANEKO_BUILD_RUNTIME)
    add_subdirectory(runtime)
endif()

# 統合エディタ（有効時のみビルド）
if(YAMANEKO_BUILD_EDITOR)
    add_subdirectory(editor)
endif()

# テスト環境
include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()