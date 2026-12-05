find_package(imgui CONFIG REQUIRED)

file(GLOB_RECURSE RUNTIME_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(YamanekoGame ${RUNTIME_SOURCES})

target_include_directories(YamanekoGame PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(YamanekoGame PRIVATE
    yamaneko_core
    yamaneko_director
    imgui::imgui # ランタイム側で直接 ImGui::Text() 等を呼ぶ場合のみ記載
)

yamaneko_configure_app_post_build(YamanekoGame)
