/******************************************************************************
 *
 *  Copyright 2026 NXP
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 *
 ******************************************************************************/
#include "Weaver3.h"
#include <android-base/logging.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <log/log.h>

using Weaver3 = ::aidl::android::hardware::weaver::Weaver3;

int main() noexcept {
  ALOGI("Starting up Weaver3 Service");

  ABinderProcess_setThreadPoolMaxThreadCount(0);

  std::shared_ptr<Weaver3> weaver3_instance = nullptr;
  try {
    weaver3_instance = ndk::SharedRefBase::make<Weaver3>();
  } catch (const std::exception &e) {
    ALOGE("Exception during Weaver3 creation: %s", e.what());
    return -1;
  }

  if (weaver3_instance == nullptr) {
    ALOGE("Failed to create Weaver3 instance");
    return -1;
  }

  std::string instance;
  try {
    instance = std::string() + Weaver3::descriptor + "/default";
  } catch (const std::exception &e) {
    ALOGE("Exception during instance string creation: %s", e.what());
    return -1;
  }

  binder_status_t status = AServiceManager_addService(
      weaver3_instance->asBinder().get(), instance.c_str());

  CHECK(status == STATUS_OK);
  ALOGI("Weaver3 Service registered successfully");
  ABinderProcess_joinThreadPool();

  // Should never reach here
  ALOGE("ABinderProcess_joinThreadPool returned unexpectedly");
  return -1;
}
