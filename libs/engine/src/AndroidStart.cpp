#include <jni.h>
#include <unistd.h>

#include <SDL3/SDL_log.h>

#include <core/Assert.h>

// GameActivity.java calls this before main(), with the folder it copied the game's files to, so they're found as they
// are beside the program on desktop
extern "C" JNIEXPORT void JNICALL Java_org_cpptemplate_GameActivity_nativeEnterFolder(JNIEnv* pEnv, jclass, jstring path)
{
    if (!CORE_ASSERT(pEnv != nullptr) || !CORE_ASSERT(path != nullptr))
    {
        return;
    }
    const char* pPath = pEnv->GetStringUTFChars(path, nullptr);
    if (pPath == nullptr)
    {
        return;
    }
    if (chdir(pPath) != 0)
    {
        SDL_Log("Couldn't go into %s, so the game's files won't be found", pPath);
    }
    pEnv->ReleaseStringUTFChars(path, pPath);
}
