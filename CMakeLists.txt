cmake_minimum_required(VERSION 3.21)
project(DeployDemo VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.3 REQUIRED COMPONENTS Core Gui Widgets Sql Network Svg)

qt_add_executable(DeployDemo
    main.cpp
    mainwindow.cpp mainwindow.h
    aboutdialog.ui
)
target_link_libraries(DeployDemo PRIVATE
    Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Sql Qt6::Network Qt6::Svg
)

# Ресурсы регистрируются явно, а файл resources.qrc оставлен как альтернативный пример.
qt_add_resources(DeployDemo app_files
    PREFIX "/"
    FILES icons/app.svg text/about.txt
)

set_target_properties(DeployDemo PROPERTIES WIN32_EXECUTABLE ON)
install(TARGETS DeployDemo RUNTIME DESTINATION bin BUNDLE DESTINATION .)
qt_generate_deploy_app_script(TARGET DeployDemo OUTPUT_SCRIPT deploy_script NO_UNSUPPORTED_PLATFORM_ERROR)
install(SCRIPT ${deploy_script})

set(CPACK_PACKAGE_NAME "DeployDemo")
set(CPACK_PACKAGE_VENDOR "University")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Учебная диагностика Qt-дистрибутива")
if(WIN32)
    set(CPACK_GENERATOR "ZIP")
else()
    set(CPACK_GENERATOR "TGZ")
endif()
include(CPack)
