#pragma once
#include <jni.h>
#include <sys/types.h>
#include <stdlib.h>

namespace zygisk {
enum class Option { DLCLOSE_MODULE_LIBRARY = 0, FORCE_DENYLIST_UNMOUNT = 1 };

struct Api {
    void setOption(Option opt);
};

struct AppSpecializeArgs {
    jint &uid;
    jint &gid;
    jintArray &gids;
    jint &runtime_flags;
    jobjectArray &rlimits;
    jint &mount_external;
    jstring &se_info;
    jstring &nice_name;
    jstring &instruction_set;
    jstring &app_data_dir;
};
class ModuleBase {
public:
    virtual void onLoad(Api *api, JNIEnv *env) {}
    virtual void preAppSpecialize(AppSpecializeArgs *args) {}
    virtual void postAppSpecialize(AppSpecializeArgs *args) {}
    virtual void preServerSpecialize(void *args) {}
    virtual void postServerSpecialize(void *args) {}
    virtual ~ModuleBase() = default;
};
}

extern "C" void zygisk_module_entry(zygisk::ModuleBase **out);
#define REGISTER_ZYGISK_MODULE(clazz) \
    extern "C" void zygisk_module_entry(zygisk::ModuleBase **out) { \
        static clazz instance; \
        *out = &instance; \
}
