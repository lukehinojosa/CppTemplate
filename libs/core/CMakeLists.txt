# On its own so libraries that need nothing else from core, such as cyclone, can use CORE_ASSERT
add_library(core_assert STATIC src/Assert.cpp)
target_include_directories(core_assert PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
template_set_warnings(core_assert)

add_library(core STATIC
    src/MemoryTracker.cpp
    src/Trackable.cpp
    src/MemoryPool.cpp
    src/MemoryManager.cpp
    src/EventSystem.cpp
    src/EventListener.cpp
    src/CallbackManager.cpp
    src/Config.cpp
    src/Data.cpp
    src/DataJson.cpp
    src/Threads.cpp
)
target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(core PUBLIC core_assert)
template_set_warnings(core)

if(TEMPLATE_YAML_CONFIG)
    # yaml-cpp 0.8.0 asks for an old CMake minimum that CMake 4 rejects; this only affects fetched code
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
    CPMAddPackage(
        NAME yaml-cpp
        GITHUB_REPOSITORY jbeder/yaml-cpp
        GIT_TAG 0.8.0
        SYSTEM YES
        OPTIONS "YAML_CPP_BUILD_TESTS OFF" "YAML_CPP_BUILD_TOOLS OFF" "YAML_CPP_BUILD_CONTRIB OFF"
    )
    unset(CMAKE_POLICY_VERSION_MINIMUM)
    template_add_license("yaml-cpp" ${yaml-cpp_SOURCE_DIR}/LICENSE)

    target_sources(core PRIVATE src/ConfigYaml.cpp)
    target_link_libraries(core PRIVATE yaml-cpp::yaml-cpp)
else()
    target_sources(core PRIVATE src/ConfigNone.cpp)
endif()
