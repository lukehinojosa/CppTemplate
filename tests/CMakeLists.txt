CPMAddPackage("gh:doctest/doctest@2.4.12")

add_executable(tests
    main.cpp
    CoreTests.cpp
    RulesTests.cpp
    NetTests.cpp
    NetSocketTests.cpp
    PageServerTests.cpp
    RollbackTests.cpp
    CycloneTests.cpp
    PhysicsTests.cpp
    LevelTests.cpp
    LightTests.cpp
    WorldQueryTests.cpp
    EffectDesignTests.cpp
    WorldEffectsTests.cpp
    AdvancedPhysicsTests.cpp
    Physics2DTests.cpp
    AiTests.cpp
    AsepriteTests.cpp
    EngineTests.cpp
    FileChoicesTests.cpp
    ModelChoicesTests.cpp
    ParallelTests.cpp
    TileTests.cpp
    TouchTests.cpp
    SpriteTests.cpp
    WalkerTests.cpp
    BehaviourTests.cpp
    SoundBankTests.cpp
    SynthChangeTests.cpp
    SynthTests.cpp
    MusicObjectTests.cpp
    MusicTests.cpp
    MusicTimingTests.cpp
    MidiTests.cpp
    SceneTests.cpp
    DataTests.cpp
    NumbersTests.cpp
    LoaderTests.cpp
    NavMapTests.cpp
    SavesTests.cpp
    AnimationTests.cpp
    SkeletonTests.cpp
    MathTests.cpp
    PictureTests.cpp
    PickingTests.cpp
    ViewTests.cpp
    HeadsetTests.cpp
    FrameCostTests.cpp
    FrameFillingTests.cpp
    FrameRateTests.cpp
    QualityTests.cpp
    TerrainTests.cpp
    CrashTests.cpp
    TranslationsTests.cpp
    WatchedFilesTests.cpp
    UiTests.cpp
    GpuTests.cpp
    CreatureTests.cpp
    LifelikeTests.cpp
    Creatures2DTests.cpp
    SkinTests.cpp
    ReflexTests.cpp
    UpscalingTests.cpp
    UrgencyTests.cpp
    PoseTests.cpp
    SettingsTests.cpp
    TypingTests.cpp
    AcousticsTests.cpp
    MistTests.cpp
    OutdoorTests.cpp
    WindNoiseTests.cpp
    AtmosphereTests.cpp
    CloudsTests.cpp
    CascadeTests.cpp
    ShadowLampTests.cpp
    ShadowPagesTests.cpp
    BlockerTests.cpp
    GlobalSceneTests.cpp
    NamedValueTests.cpp
    EventTests.cpp
    EventHistoryTests.cpp
    InputEventTests.cpp
    LinkTests.cpp
    CameraLookTests.cpp
    CardTests.cpp
    ChangesTests.cpp
    ComputeShaderTests.cpp
    CanvasObjectTests.cpp
    ObjectTests.cpp
    ObjectWorldTests.cpp
    RewindTests.cpp
    SceneMergeTests.cpp
    PrefabTests.cpp
    TilePaintingTests.cpp
    GroundTests.cpp
    PathTests.cpp
    RiverTests.cpp
    SoakingTests.cpp
    LooseGrainsTests.cpp
    LooseSandTests.cpp
    PlainWaterTests.cpp
    WaterNoiseTests.cpp
    WaterTests.cpp
    FloatingTests.cpp
)
# raylib is only here to compare our maths and keys with its own
target_link_libraries(tests PRIVATE core net cyclone cyclone2d ai acoustics engine synth music ui creatures creatures2d objects raylib doctest::doctest)
template_set_warnings(tests)
template_precompile(tests)
# To check the smooth skin as it's made, before its limbs are folded back, and animations as they go from one model to another
target_include_directories(tests PRIVATE ${CMAKE_SOURCE_DIR}/libs/creatures/src ${CMAKE_SOURCE_DIR}/libs/engine/src ${CMAKE_SOURCE_DIR}/libs/objects/src)

if(TARGET editor_parts)
    target_sources(tests PRIVATE
        ArtworkTests.cpp
        CommandLineTests.cpp
        EditorBuildTests.cpp
        EditorCaptureTests.cpp
        EditorChartTests.cpp
        EditorEffectTests.cpp
        EditorEventTests.cpp
        EditorFileTests.cpp
        EditorConflictTests.cpp
        EditorGlobalTests.cpp
        EditorImportTests.cpp
        EditorLibraryTests.cpp
        EditorMusicTests.cpp
        EditorPackageTests.cpp
        EditorPlayTests.cpp
        EditorSceneTests.cpp
        EditorShaderTests.cpp
        EditorSoundTests.cpp
        EditorSearchTests.cpp
        EditorStageTests.cpp
        EditorViewTests.cpp
        EditorTests.cpp
        EditorValueTests.cpp
        EditorCanvasTests.cpp
        EditorRemoteTests.cpp
        EditorVrTests.cpp
        EditorPhoneTests.cpp
        MoonlightInputTests.cpp
        MoonlightStreamTests.cpp
        MoonlightTests.cpp
        MoonlightViewer.cpp
        EditorPixelTests.cpp
        EditorTileTests.cpp
        EditorWorldTests.cpp
        EditorWorkspaceTests.cpp
        SoundMixTests.cpp
    )
    target_link_libraries(tests PRIVATE editor_parts asio enet Opus::opus mbedtls mbedx509 mbedcrypto)
    target_compile_definitions(tests PRIVATE MBEDTLS_SSL_DTLS_SRTP) # As Mbed TLS itself is built with
    target_compile_definitions(tests PRIVATE "TEST_CMAKE=\"${CMAKE_COMMAND}\"" "TEST_CMAKE_FOLDER=\"${PROJECT_SOURCE_DIR}/cmake\"") # A program that's sure to be there
endif()

if(TARGET net_sockets)
    target_link_libraries(tests PRIVATE net_sockets asio)
endif()

if(TARGET gpu)
    target_link_libraries(tests PRIVATE gpu)
    template_copy_webgpu_runtime(tests)
endif()

if(TARGET net_relay)
    target_link_libraries(tests PRIVATE net_relay)
endif()

# Several files of tests at once where there's Python, which is quicker
find_package(Python3 3.9 QUIET COMPONENTS Interpreter)
if(Python3_Interpreter_FOUND)
    add_test(NAME tests COMMAND Python3::Interpreter ${CMAKE_SOURCE_DIR}/tools/run_tests.py ${CMAKE_BINARY_DIR})
else()
    add_test(NAME tests COMMAND tests)
endif()
target_compile_definitions(tests PRIVATE TEST_LEVEL="${CMAKE_SOURCE_DIR}/tests/assets/level.glb"
                           PLAYGROUND_ASSETS="${CMAKE_SOURCE_DIR}/examples/playground/assets"
                           EDITOR_STAGES="${CMAKE_SOURCE_DIR}/libs/editor/stages"
                           GALLERY_LEVEL="${CMAKE_SOURCE_DIR}/examples/gallery/assets/gallery.glb"
                           DOG_MOVES_FILE="${CMAKE_SOURCE_DIR}/examples/creatures/assets/dog.moves.json"
                           CAT_MOVES_FILE="${CMAKE_SOURCE_DIR}/examples/creatures/assets/cat.moves.json")

# CrashTests.cpp runs this, which crashes, to read the report it leaves
add_executable(crash_dummy crash_dummy.cpp)
set_target_properties(crash_dummy PROPERTIES FOLDER "Other Parts") # Only the tests run it
target_link_libraries(crash_dummy PRIVATE engine)
template_set_warnings(crash_dummy)
template_name_functions(crash_dummy)
add_dependencies(tests crash_dummy)
target_compile_definitions(tests PRIVATE CRASH_DUMMY="$<TARGET_FILE:crash_dummy>")

# CardTests.cpp runs this, as only a program with a window gets to use the graphics card
add_executable(card_checks card_checks.cpp)
set_target_properties(card_checks PROPERTIES FOLDER "Other Parts")
target_link_libraries(card_checks PRIVATE engine raylib)
template_embed_shaders(card_checks ${CMAKE_CURRENT_SOURCE_DIR}/shaders)
template_set_warnings(card_checks)
add_dependencies(tests card_checks)
target_compile_definitions(tests PRIVATE CARD_CHECKS="$<TARGET_FILE:card_checks>")
