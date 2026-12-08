#include <jni.h>
#include <android/log.h>
#include <string>
#include "zygisk.hpp"

#define LOG(...) __android_log_print(ANDROID_LOG_INFO, "ZygiskStandoff", __VA_ARGS__)

static bool is_standoff = false;

class StandoffModule : public zygisk::ModuleBase {
public:
    void onLoad(zygisk::Api *api, JNIEnv *env) override {
        this->api = api;
        this->env = env;
    }

    void preAppSpecialize(zygisk::AppSpecializeArgs *args) override {
        const char *pkg = env->GetStringUTFChars(args->nice_name, nullptr);
        if (pkg && std::string(pkg).find("com.axlebolt.standoff2") != std::string::npos) {
            is_standoff = true;
            LOG("Standoff 2 detected. Injection ready.");
        }
        env->ReleaseStringUTFChars(args->nice_name, pkg);
    }

    void postAppSpecialize(zygisk::AppSpecializeArgs *args) override {
        if (is_standoff) {
            LOG("Process hijacked. Base address hooking could go here.");
            // Здесь будет dl_iterate_phdr и чтение памяти
        }
    }

private:
    zygisk::Api *api;
    JNIEnv *env;
};

REGISTER_ZYGISK_MODULE(StandoffModule)
