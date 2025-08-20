cmake_minimum_required(VERSION 3.16)

project(luatestsol2 VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.6 REQUIRED COMPONENTS Quick)
find_package(PkgConfig REQUIRED)

# find_package(Lua REQUIRED)

pkg_check_modules(LUA REQUIRED lua5.3)

include_directories(${LUA_INCLUDE_DIRS})

qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(appluatestsol2
    main.cpp
)

qt_add_qml_module(appluatestsol2
    URI luatestsol2
    VERSION 1.0
    QML_FILES
        Main.qml
        SOURCES hellolua.h hellolua.cpp
        SOURCES sol/sol.hpp
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appluatestsol2 PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appluatestsol2
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

target_link_libraries(appluatestsol2
    PRIVATE Qt6::Quick ${LUA_LIBRARIES}
)

include(GNUInstallDirs)
install(TARGETS appluatestsol2
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
