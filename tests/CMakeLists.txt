CPMAddPackage("gh:doctest/doctest@2.4.12")

add_executable(tests
    main.cpp
    CoreTests.cpp
    RulesTests.cpp
    NetTests.cpp
    NetSocketTests.cpp
    RollbackTests.cpp
    CycloneTests.cpp
    PhysicsTests.cpp
    LevelTests.cpp
    LightTests.cpp
    WorldQueryTests.cpp
    WorldEffectsTests.cpp
    AdvancedPhysicsTests.cpp
    Physics2DTests.cpp
    AiTests.cpp
    EngineTests.cpp
    ParallelTests.cpp
    TouchTests.cpp
    SynthTests.cpp
    SceneTests.cpp
    SkeletonTests.cpp
    MathTests.cpp
    PictureTests.cpp
    PickingTests.cpp
    ViewTests.cpp
    HeadsetTests.cpp
    FrameRateTests.cpp
    QualityTests.cpp
    TerrainTests.cpp
    UiTests.cpp
    GpuTests.cpp
)
# raylib is only here to compare our maths and keys with its own
target_link_libraries(tests PRIVATE core net cyclone cyclone2d ai engine synth ui raylib doctest::doctest)
template_set_warnings(tests)

if(TARGET net_sockets)
    target_link_libraries(tests PRIVATE net_sockets)
endif()

if(TARGET gpu)
    target_link_libraries(tests PRIVATE gpu)
    template_copy_webgpu_runtime(tests)
endif()

if(TARGET net_relay)
    target_link_libraries(tests PRIVATE net_relay)
endif()

add_test(NAME tests COMMAND tests)
target_compile_definitions(tests PRIVATE PLAYGROUND_LEVEL="${CMAKE_SOURCE_DIR}/examples/playground/assets/playground.glb"
                           GALLERY_LEVEL="${CMAKE_SOURCE_DIR}/examples/gallery/assets/gallery.glb")
