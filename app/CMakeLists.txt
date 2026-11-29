find_package(ftxui 6 QUIET)

if(NOT ftxui_FOUND)
    include(FetchContent)
    set(FTXUI_BUILD_EXAMPLES OFF CACHE BOOL "")
    set(FTXUI_BUILD_DOCS OFF CACHE BOOL "")
    set(FTXUI_BUILD_TESTS OFF CACHE BOOL "")
    set(FTXUI_ENABLE_INSTALL OFF CACHE BOOL "")
    FetchContent_Declare(
        ftxui
        GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI.git
        GIT_TAG v6.1.9
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(ftxui)
endif()

add_library(visualizacao STATIC
    src/destaques.cpp
    src/painel_estatisticas.cpp
    src/tela_principal.cpp
    src/visualizacao_frames.cpp
)
target_include_directories(visualizacao PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(visualizacao PUBLIC simulacao ftxui::dom)

add_executable(pager_tui src/main.cpp)
target_link_libraries(pager_tui PRIVATE visualizacao simulacao io algoritmos ftxui::component)
