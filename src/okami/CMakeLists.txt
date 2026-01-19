

file(GLOB_RECURSE TARGET_HEADERS CONFIGURE_DEPENDS "*.h")
file(GLOB_RECURSE TARGET_SOURCES CONFIGURE_DEPENDS "*.cpp")

add_library(
    okami STATIC 
    ${TARGET_HEADERS}
    ${TARGET_SOURCES}
)

target_link_libraries(okami
	PUBLIC 
	pthread
)
