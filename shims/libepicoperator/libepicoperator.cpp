//
// Copyright (C) 2026 The LineageOS Project
//
// SPDX-License-Identifier: Apache-2.0
//

#include <ui/GraphicBufferMapper.h>

/**
 * Stub implementation of Samsung's libepicoperator.so for Exynos OMX blobs.
 * Exynos_OSAL_CreatePerformanceHandle() checks for NULL from createOperator()
 * and cleanly skips EPIC DVFS hints when no operator is returned.
 */
extern "C" void* createOperator(int /* scenario */) {
    return nullptr;
}

/**
 * Legacy 1-arg GraphicBufferMapper::unlock(buffer_handle_t) shim required by
 * Android 11 Exynos OMX blobs (all of which link libepicoperator.so).
 */
extern "C" android::status_t _ZN7android19GraphicBufferMapper6unlockEPK13native_handle(
        void* thisptr, buffer_handle_t handle) {
    auto* mapper = reinterpret_cast<android::GraphicBufferMapper*>(thisptr);
    return mapper->unlock(handle);
}

extern "C" void* createScenarioOperator(int /* scenario */) {
    return nullptr;
}
