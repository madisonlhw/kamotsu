cmake_minimum_required(VERSION 3.19)
project(Kamotsu LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools Sql)

qt_standard_project_setup()

qt_add_executable(Kamotsu
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    README.md
    aboutview.h aboutview.cpp aboutview.ui
    kamotsu.png
    typedesignatorview.h typedesignatorview.cpp typedesignatorview.ui
)

qt_add_translations(Kamotsu TS_FILES Kamotsu_ja_JP.ts)

qt_add_translations(
    TARGETS Kamotsu
    TS_FILES Kamotsu_ja_JP.ts
)

target_link_libraries(Kamotsu
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Sql
)

install(TARGETS Kamotsu
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET Kamotsu
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
