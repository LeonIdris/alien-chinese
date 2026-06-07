#pragma once

#include <vector>
#include <string>
#include <cuda_runtime.h>
#include <device_launch_parameters.h>
#include <cuda/helper_cuda.h>
#include <sstream>

#include "Base/Exceptions.h"
#include "Base/GlobalSettings.h"
#include "Base/LoggingService.h"

template< typename T >
void checkAndThrowError(T result, char const *const func, const char *const file, int const line)
{
    if (result) {
        DEVICE_RESET
        std::stringstream stream;
        switch (result) {
        case cudaError::cudaErrorInsufficientDriver:
            stream << "\u60a8\u7684\u663e\u5361\u9a71\u52a8\u4e0e\u6240\u9700\u7684 CUDA \u7248\u672c\u4e0d\u517c\u5bb9\u3002\u8bf7\u66f4\u65b0\u60a8\u7684 NVIDIA \u663e\u5361\u9a71\u52a8\u5e76\u91cd\u542f\u3002";
            break;
        case cudaError::cudaErrorOperatingSystem:
            stream << "CUDA API \u5185\u7684\u64cd\u4f5c\u7cfb\u7edf\u8c03\u7528\u5931\u8d25\u3002\u8bf7\u68c0\u67e5\u60a8\u7684\u663e\u793a\u5668\u662f\u5426\u63d2\u5728\u6b63\u786e\u7684\u663e\u5361\u4e0a\u3002";
            break;
        case cudaError::cudaErrorInitializationError:
            stream
                << "\u65e0\u6cd5\u521d\u59cb\u5316 CUDA\u3002\u8bf7\u68c0\u67e5\u662f\u5426\u6ee1\u8db3\u6700\u4f4e\u786c\u4ef6\u8981\u6c42\u3002\u5982\u679c\u6ee1\u8db3\uff0c\u8bf7\u66f4\u65b0\u60a8\u7684 NVIDIA \u663e\u5361\u9a71\u52a8\u5e76"
                   "\u91cd\u542f\u3002";
            break;
        case cudaError::cudaErrorUnsupportedPtxVersion:
            stream << "\u53d1\u751f CUDA \u9519\u8bef\uff08cudaErrorUnsupportedPtxVersion\uff09\u3002\u8bf7\u66f4\u65b0\u60a8\u7684 NVIDIA \u663e\u5361\u9a71\u52a8\u5e76\u91cd\u542f\u3002";
            break;
        case cudaError::cudaErrorMemoryAllocation:
            stream << "\u5206\u914d\u5185\u5b58\u65f6\u53d1\u751f CUDA \u9519\u8bef\u3002\u53ef\u80fd\u7684\u539f\u56e0\u662f\u53ef\u7528\u663e\u5b58\u4e0d\u8db3\u3002";
            break;
        default: {
            stream << "CUDA \u9519\u8bef\u3002";
        }
            break;
        }
        stream << std::endl << "Location: " << file << ":" << line << " code=" << static_cast<unsigned int>(result) << "(" << _cudaGetErrorEnum(result) << ") \"" << func
               << "\"";
        auto text = stream.str();
        log(Priority::Important, text);

        if (cudaError::cudaErrorMemoryAllocation == result) {
            throw CudaMemoryAllocationException(text);
        } else {
            throw std::runtime_error(text);
        }
    }
}

#define __FILENAME__ (strrchr(__FILE__, '\\') ? strrchr(__FILE__, '\\') + 1 : __FILE__)

#define CHECK_FOR_CUDA_ERROR(val) \
    checkAndThrowError( (val), #val, __FILENAME__, __LINE__ )

#define ABORT() asm("trap;");

#define NEAR_ZERO 0.00001f

#define CUDA_CHECK(condition) \
    if (!(condition)) { \
        printf("Check failed. File: %s, Line: %d\n", __FILE__, __LINE__); \
        ABORT(); \
    }

#define CUDA_THROW_NOT_IMPLEMENTED() \
    printf("Not implemented error. File: %s, Line: %d\n", __FILE__, __LINE__); \
    ABORT();

#define KERNEL_CALL(func, ...) \
    if (GlobalSettings::get().isDebugMode()) { \
        func<<<gpuSettings.numBlocks, 8>>>(__VA_ARGS__); \
        cudaDeviceSynchronize(); \
        CHECK_FOR_CUDA_ERROR(cudaGetLastError()); \
    } \
    else { \
        func<<<gpuSettings.numBlocks, 8>>>(__VA_ARGS__); \
    }

#define KERNEL_CALL_1_1(func, ...) \
    if (GlobalSettings::get().isDebugMode()) { \
        func<<<1, 1>>>(__VA_ARGS__); \
        cudaDeviceSynchronize(); \
        CHECK_FOR_CUDA_ERROR(cudaGetLastError()); \
    } else { \
        func<<<1, 1>>>(__VA_ARGS__); \
    }

#define KERNEL_CALL_MOD(func, threadsPerBlock, ...) \
    if (GlobalSettings::get().isDebugMode()) { \
        func<<<gpuSettings.numBlocks, threadsPerBlock>>>(__VA_ARGS__); \
        cudaDeviceSynchronize(); \
        CHECK_FOR_CUDA_ERROR(cudaGetLastError()); \
    } else { \
        func<<<gpuSettings.numBlocks, threadsPerBlock>>>(__VA_ARGS__); \
    }
