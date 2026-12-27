# What makes a full-size picture from a smaller one and those before it: NVIDIA's DLSS, Intel's XeSS and AMD's FSR, as
# their makers built them for Windows. Defines the `upscalers` target, for libs/renderer.

if(TARGET upscalers)
    return()
endif()

set(upscalerDir "${CMAKE_SOURCE_DIR}/.cpm-cache/upscalers")
set(dlssVersion v310.9.16)
set(xessVersion v3.0.2)
set(fsrVersion v2.4.0)
set(dlssDir "${upscalerDir}/dlss-${dlssVersion}")
set(xessDir "${upscalerDir}/xess-${xessVersion}")
set(fsrDir "${upscalerDir}/fsr-${fsrVersion}")

# One file, kept for every build that needs it
function(template_fetch_upscaler from to hash)
    if(EXISTS "${to}")
        return()
    endif()
    get_filename_component(name "${to}" NAME)
    # The site turns computers away for a while when many ask at once, as CI's do
    foreach(wait 0 5 15 30 60)
        execute_process(COMMAND ${CMAKE_COMMAND} -E sleep ${wait})
        message(STATUS "Downloading ${name}")
        file(DOWNLOAD "${from}" "${to}.part" STATUS status)
        list(GET status 0 error)
        if(error EQUAL 0)
            break()
        endif()
    endforeach()
    if(NOT error EQUAL 0)
        message(FATAL_ERROR "Couldn't download ${from}: ${status}")
    endif()
    file(SHA256 "${to}.part" found)
    if(NOT found STREQUAL hash)
        message(FATAL_ERROR "What came from ${from} isn't the file that's expected")
    endif()
    file(RENAME "${to}.part" "${to}")
endfunction()

function(template_fetch_upscaler_files site dir)
    # Bounded: each round takes three off
    while(ARGN)
        list(POP_FRONT ARGN path to hash)
        template_fetch_upscaler("${site}/${path}" "${dir}/${to}" ${hash})
    endwhile()
endfunction()

template_fetch_upscaler_files("https://raw.githubusercontent.com/NVIDIA/DLSS/${dlssVersion}" "${dlssDir}"
    include/nvsdk_ngx.h include/nvsdk_ngx.h dc38e7467cf415379c9d12ae1b6e4a494c453ed92720fb53e92aecb523e7b848
    include/nvsdk_ngx_defs.h include/nvsdk_ngx_defs.h ea23f33497cd274860d1c25a97644fce807dcb0037c594547203343103fad03e
    include/nvsdk_ngx_defs_dlssd.h include/nvsdk_ngx_defs_dlssd.h 2e97fe1595b1334f71b51724f2cb67496e8c296a7a2eec5606da53055882e716
    include/nvsdk_ngx_defs_vk.h include/nvsdk_ngx_defs_vk.h 0a24d0861ace7d6b9362a67b7f08bea1b33ea123c5ce730b19133de8a891d031
    include/nvsdk_ngx_helpers.h include/nvsdk_ngx_helpers.h 5bcbadfe7478b802cf6d3aca4dc5ddd7d0889b99726e69c63f9e9bd555f44471
    include/nvsdk_ngx_helpers_cuda.h include/nvsdk_ngx_helpers_cuda.h f2851a76107bdf4fbcb7b261f3c35573c312d8ecb4bc18fb02d9e2cec7705042
    include/nvsdk_ngx_helpers_d3d.h include/nvsdk_ngx_helpers_d3d.h ec75224f36ed6580baaf250fa83620405ad81a1d98c2c436654a0c9cf6a6b8ba
    include/nvsdk_ngx_helpers_dlssd_vk.h include/nvsdk_ngx_helpers_dlssd_vk.h 11df8fbda532a97fe867c8ef2b40058b49b7898183710f3468e55b1eedb8f40b
    include/nvsdk_ngx_helpers_vk.h include/nvsdk_ngx_helpers_vk.h c192bff72138f12f770db48e12c1d8f712dfc81ea0e8e055ebb27d8dd1b31623
    include/nvsdk_ngx_params.h include/nvsdk_ngx_params.h 943bc8cc5cdae03b6303016fbad3183636f2335ae27a2d18776798c3b4efabbc
    include/nvsdk_ngx_params_dlssd.h include/nvsdk_ngx_params_dlssd.h d41e3ba8f1d72583b55273092c99bf426dc4a0d46de827229e25d5b1325a370e
    include/nvsdk_ngx_vk.h include/nvsdk_ngx_vk.h 2d364ce7132881eb669e9498fd570d74cba563b1fbebc82c235f8e1ad2dd8b6d
    lib/Windows_x86_64/x64/nvsdk_ngx_d.lib lib/nvsdk_ngx_d.lib bc43df9ec032004fde681d3e3afd01cde239e03a0125b822e88674c84287f99c
    lib/Windows_x86_64/x64/nvsdk_ngx_d_dbg.lib lib/nvsdk_ngx_d_dbg.lib 3f804d50b0323baa2c4976c4c94e2454c4a3f9c6c04e7d1f2302392d5add0009
    lib/Windows_x86_64/x64/nvsdk_ngx_s.lib lib/nvsdk_ngx_s.lib 7b9a5239c1145af5f645ab472aa066f9ea79db36ac819562312aae69d65f3765
    lib/Windows_x86_64/x64/nvsdk_ngx_s_dbg.lib lib/nvsdk_ngx_s_dbg.lib d4beb60cfd83468ea1f58ac885c3e826011a1199e358ba159e7fa0604ace290e
    lib/Windows_x86_64/rel/nvngx_dlss.dll bin/nvngx_dlss.dll d00b5b0ab29c3ca101b70c3a5ecb3a01b7ef33766a3383a28a18623083e6123e
    lib/Windows_x86_64/rel/nvngx_dlssd.dll bin/nvngx_dlssd.dll b49435ae346f227feafe7bbe937d88277ea0ee7323975ec06488f377fdb46cee
    LICENSE.txt LICENSE.txt d4216e39ebef5f9b50a6712ebb37beeb5379862a67733a9999c651f21592aaf0
)
template_fetch_upscaler_files("https://raw.githubusercontent.com/intel/xess/${xessVersion}" "${xessDir}"
    inc/xess/xess.h include/xess/xess.h 98dc435f5aed252d83a161fc1f86223f20c67eb863214fe3b5cb215a3f6e3319
    inc/xess/xess_vk.h include/xess/xess_vk.h 859086df3c531ceccab628b287f69bd9a4528045bcbdd8c639589082dcbf8977
    bin/libxess.dll bin/libxess.dll 251659dd84a3e84de67c886a4186e01f3eca49b00641906fe38bb6b807e5d5b7
    LICENSE.txt LICENSE.txt 784be42c39a4a4d03cf85d88e15e59d75828fca773ce45b8dbfffbd7eaf208df
    third-party-programs.txt third-party-programs.txt e8d8899dbfc4de0e8ca25560be9358e03c1405d7c956d20a1838c3c709b9b51c
)
# Its headers find each other by where they are, so its folders stay as they were
template_fetch_upscaler_files("https://raw.githubusercontent.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/${fsrVersion}/Kits/FidelityFX" "${fsrDir}"
    api/include/ffx_api.h api/include/ffx_api.h 4d9dcf243ef5efbf03340a02f16b51a22053243a22e8a9a0b3ce91c26982b4bf
    api/include/ffx_api_types.h api/include/ffx_api_types.h 53f07c113a9ba493f297656e4481b6539aed0afc9f3cc8da682aa477d270c46c
    api/include/vk/ffx_api_vk.h api/include/vk/ffx_api_vk.h 09ac1855bc4c2f711243d6982909385072ca3f8d30db44d1a82ee5bd637832ad
    upscalers/include/ffx_upscale.h upscalers/include/ffx_upscale.h 13091e7fe5fd9c82b1fb7c044b9f08f664d9653f599d2ea500738709236fca4d
    signedbin/amd_fidelityfx_loader_vk.dll bin/amd_fidelityfx_loader_vk.dll 38a56a01fb3565c0757d9f5c1e4e69de4b65e5f2e5769b323b200dc1f142bab9
    signedbin/amd_fidelityfx_upscaler_vk.dll bin/amd_fidelityfx_upscaler_vk.dll 4a7e895af6e0b615d40a84d59eb8c2b1054ad91cdd0c739567940270d51bdab7
    docs/license.md license.md 32357259b965d6a8001e9e508ba60eda6034027c5923a7d226ffbaff813c2bfb
)
template_add_license("NVIDIA DLSS" "${dlssDir}/LICENSE.txt")
template_add_license("Intel XeSS" "${xessDir}/LICENSE.txt")
template_add_license("What Intel XeSS is made with" "${xessDir}/third-party-programs.txt")
template_add_license("AMD FSR" "${fsrDir}/license.md")

# DLSS has a small library that has to be built in, one for each way of using the C runtime
set(runtime "${CMAKE_MSVC_RUNTIME_LIBRARY}")
if(NOT runtime)
    set(runtime "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()
set(isStatic "$<NOT:$<IN_LIST:${runtime},MultiThreadedDLL$<SEMICOLON>MultiThreadedDebugDLL>>")
set(isDebug "$<IN_LIST:${runtime},MultiThreadedDebug$<SEMICOLON>MultiThreadedDebugDLL>")
add_library(upscalers INTERFACE)
target_include_directories(upscalers SYSTEM INTERFACE "${dlssDir}/include" "${xessDir}/include" "${fsrDir}/api/include" "${fsrDir}/upscalers/include")
target_link_libraries(upscalers INTERFACE "${dlssDir}/lib/nvsdk_ngx_$<IF:${isStatic},s,d>$<${isDebug}:_dbg>.lib")

# The rest is only looked for once a game runs, so it sits next to every game, and still starts without
set(upscalerFiles "${dlssDir}/bin/nvngx_dlss.dll" "${dlssDir}/bin/nvngx_dlssd.dll" "${xessDir}/bin/libxess.dll" "${fsrDir}/bin/amd_fidelityfx_loader_vk.dll" "${fsrDir}/bin/amd_fidelityfx_upscaler_vk.dll")
set_property(GLOBAL APPEND PROPERTY TEMPLATE_EXTRA ${upscalerFiles})
set(copied "${CMAKE_BINARY_DIR}/upscalers.copied")
add_custom_command(OUTPUT "${copied}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${upscalerFiles} "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
    COMMAND ${CMAKE_COMMAND} -E touch "${copied}"
    DEPENDS ${upscalerFiles}
    COMMENT "Copying DLSS, XeSS and FSR"
    VERBATIM
)
add_custom_target(upscaler_files DEPENDS "${copied}")
add_dependencies(upscalers upscaler_files)
