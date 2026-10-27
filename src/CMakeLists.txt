add_library(Luwow.ColorCore STATIC
    ColorCore.h
    ColorCore.cpp
)
target_include_directories(Luwow.ColorCore
    PUBLIC ${COLOR_ROOT}/src
    PRIVATE $<TARGET_PROPERTY:Luau.VM,INTERFACE_INCLUDE_DIRECTORIES>
)
target_compile_definitions(Luwow.ColorCore PRIVATE $<TARGET_PROPERTY:Luau.VM,INTERFACE_COMPILE_DEFINITIONS>)

luwow_add_library(Luwow.ColorLibrary
    NAME color
    MODES SERIAL
    SOURCES
        Library.h
        Library.cpp
)
target_link_libraries(Luwow.ColorLibrary PRIVATE Luwow.ColorCore)
