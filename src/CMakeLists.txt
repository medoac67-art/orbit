add_library(orbit_core STATIC
    core/Models.h
    core/Config.h core/Config.cpp
    core/Database.h core/Database.cpp
    core/Scanner.h core/Scanner.cpp
    core/Launcher.h core/Launcher.cpp
    models/GameListModel.h models/GameListModel.cpp
    input/GamepadManager.h input/GamepadManager.cpp
    platform/HardwareInfo.h platform/HardwareInfo.cpp
    platform/ShellMode.h platform/ShellMode.cpp
    AppController.h AppController.cpp
)
target_include_directories(orbit_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(orbit_core PUBLIC
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::Sql Qt6::Concurrent SDL2::SDL2)
if(WIN32)
    target_link_libraries(orbit_core PUBLIC dxgi)
    target_compile_definitions(orbit_core PUBLIC NOMINMAX WIN32_LEAN_AND_MEAN)
endif()
if(MSVC)
    target_compile_options(orbit_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(orbit_core PRIVATE -Wall -Wextra)
endif()

qt_add_executable(orbit WIN32 main.cpp)

set(ORBIT_QML Main.qml LibraryPage.qml PlatformTabs.qml GameShelf.qml GameDetails.qml
              QuickMenu.qml SettingsPage.qml Theme.qml)
set(ORBIT_QML_PATHS)
foreach(f IN LISTS ORBIT_QML)
    set_source_files_properties(ui/${f} PROPERTIES QT_RESOURCE_ALIAS ${f})
    list(APPEND ORBIT_QML_PATHS ui/${f})
endforeach()
set_source_files_properties(ui/Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_qml_module(orbit URI Orbit VERSION 1.0 QML_FILES ${ORBIT_QML_PATHS})

qt_add_resources(orbit orbit_resources
    PREFIX "/config"
    BASE "${PROJECT_SOURCE_DIR}/config"
    FILES "${PROJECT_SOURCE_DIR}/config/emulators.json")

target_link_libraries(orbit PRIVATE orbit_core Qt6::QuickControls2)
