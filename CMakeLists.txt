cmake_minimum_required(VERSION 3.19)
project(spire-of-flame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTORCC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)

qt_standard_project_setup()

qt_add_executable(spire-of-flame
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    res.qrc
    newimagedialog.h newimagedialog.cpp newimagedialog.ui
    sofhelpers.h sofhelpers.cpp
    sofgraphicsscene.h sofgraphicsscene.cpp
)

qt_add_translations(
    TARGETS spire-of-flame
    TS_FILES spire-of-flame_en_US.ts
)

target_link_libraries(spire-of-flame
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS spire-of-flame
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET spire-of-flame
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
