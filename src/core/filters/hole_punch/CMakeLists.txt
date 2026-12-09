set(CMAKE_AUTOUIC ON)

set(ui_files
    OptionsWidget.ui)

set(sources
    ApplyDialog.cpp ApplyDialog.h
    CacheDrivenTask.cpp CacheDrivenTask.h
    Filter.cpp Filter.h
    OptionsWidget.cpp OptionsWidget.h
    Settings.cpp Settings.h
    Task.cpp Task.h
    Thumbnail.cpp Thumbnail.h)

add_library(hole_punch STATIC ${sources} ${ui_files})

target_include_directories(hole_punch PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/hole_punch_autogen/include>)
target_link_libraries(hole_punch PUBLIC core)

translation_sources(scantailor ${sources} ${ui_files})
