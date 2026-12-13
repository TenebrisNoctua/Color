add_library(Noctua.ColorCore STATIC
    ColorCore.h
    ColorCore.cpp
)
target_include_directories(Noctua.ColorCore
    PUBLIC ${COLOR_ROOT}/src
    PRIVATE $<TARGET_PROPERTY:Luau.VM,INTERFACE_INCLUDE_DIRECTORIES>
)
target_compile_definitions(Noctua.ColorCore PRIVATE $<TARGET_PROPERTY:Luau.VM,INTERFACE_COMPILE_DEFINITIONS>)

luwow_add_library(Noctua.ColorLibrary
    NAME color
    MODES SERIAL
    SOURCES
        Library.h
        Library.cpp
)
target_link_libraries(Noctua.ColorLibrary PRIVATE Noctua.ColorCore)
