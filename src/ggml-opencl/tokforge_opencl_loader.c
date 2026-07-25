// Auto-generated OpenCL symbol loader used by FindOpenCL.cmake.
// This keeps OpenCL optional on Android by avoiding a hard DT_NEEDED
// dependency on libOpenCL.so.

#include <dlfcn.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>

#define TOKFORGE_CL_DEVICE_NOT_FOUND   (-1)
#define TOKFORGE_CL_PLATFORM_NOT_FOUND (-1001)

static pthread_once_t g_tokforge_opencl_once = PTHREAD_ONCE_INIT;
static void * g_tokforge_opencl_handles[8] = { NULL };
static int g_tokforge_opencl_handle_count = 0;

static void tokforge_opencl_try_dlopen(const char * path) {
    if (g_tokforge_opencl_handle_count >= (int)(sizeof(g_tokforge_opencl_handles) / sizeof(g_tokforge_opencl_handles[0]))) {
        return;
    }
    void * handle = dlopen(path, RTLD_NOW | RTLD_LOCAL);
    if (handle) {
        g_tokforge_opencl_handles[g_tokforge_opencl_handle_count++] = handle;
    }
}

static void tokforge_opencl_init(void) {
    tokforge_opencl_try_dlopen("libOpenCL.so");
#if defined(__ANDROID__)
    tokforge_opencl_try_dlopen("/vendor/lib64/libOpenCL.so");
    tokforge_opencl_try_dlopen("/system/vendor/lib64/libOpenCL.so");
    tokforge_opencl_try_dlopen("/vendor/lib64/libOpenCL-pixel.so");
    tokforge_opencl_try_dlopen("/system/vendor/lib64/libOpenCL-pixel.so");
    // Pixel/Tensor and some Mali Android builds expose OpenCL entry points from
    // the Mali GLES driver while libOpenCL.so is only a tiny shim.
    tokforge_opencl_try_dlopen("/vendor/lib64/egl/libGLES_mali.so");
    tokforge_opencl_try_dlopen("/system/vendor/lib64/egl/libGLES_mali.so");
#endif
}

static void * tokforge_opencl_sym(const char * name) {
    pthread_once(&g_tokforge_opencl_once, tokforge_opencl_init);
    for (int i = 0; i < g_tokforge_opencl_handle_count; ++i) {
        void * sym = dlsym(g_tokforge_opencl_handles[i], name);
        if (sym) {
            return sym;
        }
    }
    return dlsym(RTLD_DEFAULT, name);
}

#define TOKFORGE_RESOLVE(NAME, TYPE)    \
    static TYPE fn = NULL;              \
    if (!fn) {                          \
        fn = (TYPE) tokforge_opencl_sym(#NAME); \
    }

int32_t clGetPlatformIDs(uint32_t n, void * p, uint32_t * np) {
    typedef int32_t (*fn_t)(uint32_t, void *, uint32_t *);
    TOKFORGE_RESOLVE(clGetPlatformIDs, fn_t);
    if (!fn) {
        return TOKFORGE_CL_PLATFORM_NOT_FOUND;
    }
    return fn(n, p, np);
}

int32_t clGetPlatformInfo(void * p, uint32_t i, size_t s, void * v, size_t * r) {
    typedef int32_t (*fn_t)(void *, uint32_t, size_t, void *, size_t *);
    TOKFORGE_RESOLVE(clGetPlatformInfo, fn_t);
    if (!fn) {
        return TOKFORGE_CL_PLATFORM_NOT_FOUND;
    }
    return fn(p, i, s, v, r);
}

int32_t clGetDeviceIDs(void * p, uint64_t t, uint32_t n, void * d, uint32_t * nd) {
    typedef int32_t (*fn_t)(void *, uint64_t, uint32_t, void *, uint32_t *);
    TOKFORGE_RESOLVE(clGetDeviceIDs, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(p, t, n, d, nd);
}

int32_t clGetDeviceInfo(void * d, uint32_t i, size_t s, void * v, size_t * r) {
    typedef int32_t (*fn_t)(void *, uint32_t, size_t, void *, size_t *);
    TOKFORGE_RESOLVE(clGetDeviceInfo, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(d, i, s, v, r);
}

void * clCreateContext(void * pr, uint32_t n, void * d, void * cb, void * ud, int32_t * e) {
    typedef void * (*fn_t)(void *, uint32_t, void *, void *, void *, int32_t *);
    TOKFORGE_RESOLVE(clCreateContext, fn_t);
    if (!fn) {
        if (e) {
            *e = TOKFORGE_CL_DEVICE_NOT_FOUND;
        }
        return NULL;
    }
    return fn(pr, n, d, cb, ud, e);
}

void * clCreateCommandQueue(void * c, void * d, uint64_t p, int32_t * e) {
    typedef void * (*fn_t)(void *, void *, uint64_t, int32_t *);
    TOKFORGE_RESOLVE(clCreateCommandQueue, fn_t);
    if (!fn) {
        if (e) {
            *e = TOKFORGE_CL_DEVICE_NOT_FOUND;
        }
        return NULL;
    }
    return fn(c, d, p, e);
}

// TokForge #812 iter2: the OpenCL 2.0 properties-list queue constructor, used by
// the cl_khr_priority_hints queue-priority lever. Resolved lazily like the rest;
// if the device libOpenCL lacks it (returns NULL) the ggml-opencl caller falls
// back to clCreateCommandQueue, so the priority lever is a silent no-op there.
void * clCreateCommandQueueWithProperties(void * c, void * d, const void * props, int32_t * e) {
    typedef void * (*fn_t)(void *, void *, const void *, int32_t *);
    TOKFORGE_RESOLVE(clCreateCommandQueueWithProperties, fn_t);
    if (!fn) {
        if (e) {
            *e = TOKFORGE_CL_DEVICE_NOT_FOUND;
        }
        return NULL;
    }
    return fn(c, d, props, e);
}

int32_t clReleaseContext(void * c) {
    typedef int32_t (*fn_t)(void *);
    TOKFORGE_RESOLVE(clReleaseContext, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(c);
}

void * clCreateProgramWithSource(void * c, uint32_t n, const char ** s, const size_t * l, int32_t * e) {
    typedef void * (*fn_t)(void *, uint32_t, const char **, const size_t *, int32_t *);
    TOKFORGE_RESOLVE(clCreateProgramWithSource, fn_t);
    if (!fn) {
        if (e) {
            *e = TOKFORGE_CL_DEVICE_NOT_FOUND;
        }
        return NULL;
    }
    return fn(c, n, s, l, e);
}

void * clCreateProgramWithBinary(void * c, uint32_t n, const void * d, const size_t * l, const unsigned char ** b, int32_t * bs, int32_t * e) {
    typedef void * (*fn_t)(void *, uint32_t, const void *, const size_t *, const unsigned char **, int32_t *, int32_t *);
    TOKFORGE_RESOLVE(clCreateProgramWithBinary, fn_t);
    if (!fn) {
        if (e) {
            *e = TOKFORGE_CL_DEVICE_NOT_FOUND;
        }
        return NULL;
    }
    return fn(c, n, d, l, b, bs, e);
}

int32_t clBuildProgram(void * p, uint32_t n, void * d, const char * o, void * cb, void * ud) {
    typedef int32_t (*fn_t)(void *, uint32_t, void *, const char *, void *, void *);
    TOKFORGE_RESOLVE(clBuildProgram, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(p, n, d, o, cb, ud);
}

void * clCreateKernel(void * p, const char * n, int32_t * e) {
    typedef void * (*fn_t)(void *, const char *, int32_t *);
    TOKFORGE_RESOLVE(clCreateKernel, fn_t);
    if (!fn) {
        if (e) {
            *e = TOKFORGE_CL_DEVICE_NOT_FOUND;
        }
        return NULL;
    }
    return fn(p, n, e);
}

int32_t clSetKernelArg(void * k, uint32_t i, size_t s, const void * v) {
    typedef int32_t (*fn_t)(void *, uint32_t, size_t, const void *);
    TOKFORGE_RESOLVE(clSetKernelArg, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(k, i, s, v);
}

int32_t clGetProgramBuildInfo(void * p, void * d, uint32_t i, size_t s, void * v, size_t * r) {
    typedef int32_t (*fn_t)(void *, void *, uint32_t, size_t, void *, size_t *);
    TOKFORGE_RESOLVE(clGetProgramBuildInfo, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(p, d, i, s, v, r);
}

int32_t clGetProgramInfo(void * p, uint32_t i, size_t s, void * v, size_t * r) {
    typedef int32_t (*fn_t)(void *, uint32_t, size_t, void *, size_t *);
    TOKFORGE_RESOLVE(clGetProgramInfo, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(p, i, s, v, r);
}

int32_t clReleaseProgram(void * p) {
    typedef int32_t (*fn_t)(void *);
    TOKFORGE_RESOLVE(clReleaseProgram, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(p);
}

void * clCreateBuffer(void * c, uint64_t f, size_t s, void * hp, int32_t * e) {
    typedef void * (*fn_t)(void *, uint64_t, size_t, void *, int32_t *);
    TOKFORGE_RESOLVE(clCreateBuffer, fn_t);
    if (!fn) {
        if (e) {
            *e = TOKFORGE_CL_DEVICE_NOT_FOUND;
        }
        return NULL;
    }
    return fn(c, f, s, hp, e);
}

void * clCreateBufferWithProperties(void * c, const void * p, uint64_t f, size_t s, void * hp, int32_t * e) {
    typedef void * (*fn_t)(void *, const void *, uint64_t, size_t, void *, int32_t *);
    TOKFORGE_RESOLVE(clCreateBufferWithProperties, fn_t);
    if (!fn) {
        if (e) {
            *e = TOKFORGE_CL_DEVICE_NOT_FOUND;
        }
        return NULL;
    }
    return fn(c, p, f, s, hp, e);
}

void * clCreateSubBuffer(void * b, uint64_t f, uint32_t t, const void * i, int32_t * e) {
    typedef void * (*fn_t)(void *, uint64_t, uint32_t, const void *, int32_t *);
    TOKFORGE_RESOLVE(clCreateSubBuffer, fn_t);
    if (!fn) {
        if (e) {
            *e = TOKFORGE_CL_DEVICE_NOT_FOUND;
        }
        return NULL;
    }
    return fn(b, f, t, i, e);
}

void * clCreateImage(void * c, uint64_t f, const void * fmt, const void * desc, void * hp, int32_t * e) {
    typedef void * (*fn_t)(void *, uint64_t, const void *, const void *, void *, int32_t *);
    TOKFORGE_RESOLVE(clCreateImage, fn_t);
    if (!fn) {
        if (e) {
            *e = TOKFORGE_CL_DEVICE_NOT_FOUND;
        }
        return NULL;
    }
    return fn(c, f, fmt, desc, hp, e);
}

int32_t clReleaseMemObject(void * m) {
    typedef int32_t (*fn_t)(void *);
    TOKFORGE_RESOLVE(clReleaseMemObject, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(m);
}

int32_t clEnqueueReadBuffer(void * q, void * b, uint32_t bl, size_t o, size_t s, void * p, uint32_t n, void * el, void * ev) {
    typedef int32_t (*fn_t)(void *, void *, uint32_t, size_t, size_t, void *, uint32_t, void *, void *);
    TOKFORGE_RESOLVE(clEnqueueReadBuffer, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(q, b, bl, o, s, p, n, el, ev);
}

int32_t clEnqueueWriteBuffer(void * q, void * b, uint32_t bl, size_t o, size_t s, const void * p, uint32_t n, void * el, void * ev) {
    typedef int32_t (*fn_t)(void *, void *, uint32_t, size_t, size_t, const void *, uint32_t, void *, void *);
    TOKFORGE_RESOLVE(clEnqueueWriteBuffer, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(q, b, bl, o, s, p, n, el, ev);
}

int32_t clEnqueueCopyBuffer(void * q, void * src, void * dst, size_t so, size_t do2, size_t s2, uint32_t n, void * el, void * ev) {
    typedef int32_t (*fn_t)(void *, void *, void *, size_t, size_t, size_t, uint32_t, void *, void *);
    TOKFORGE_RESOLVE(clEnqueueCopyBuffer, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(q, src, dst, so, do2, s2, n, el, ev);
}

int32_t clEnqueueFillBuffer(void * q, void * b, const void * pat, size_t ps, size_t o, size_t s, uint32_t n, void * el, void * ev) {
    typedef int32_t (*fn_t)(void *, void *, const void *, size_t, size_t, size_t, uint32_t, void *, void *);
    TOKFORGE_RESOLVE(clEnqueueFillBuffer, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(q, b, pat, ps, o, s, n, el, ev);
}

int32_t clEnqueueNDRangeKernel(void * q, void * k, uint32_t d, const size_t * go, const size_t * gs, const size_t * ls, uint32_t n, void * el, void * ev) {
    typedef int32_t (*fn_t)(void *, void *, uint32_t, const size_t *, const size_t *, const size_t *, uint32_t, void *, void *);
    TOKFORGE_RESOLVE(clEnqueueNDRangeKernel, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(q, k, d, go, gs, ls, n, el, ev);
}

int32_t clEnqueueBarrierWithWaitList(void * q, uint32_t n, void * el, void * ev) {
    typedef int32_t (*fn_t)(void *, uint32_t, void *, void *);
    TOKFORGE_RESOLVE(clEnqueueBarrierWithWaitList, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(q, n, el, ev);
}

int32_t clEnqueueMarkerWithWaitList(void * q, uint32_t n, void * el, void * ev) {
    typedef int32_t (*fn_t)(void *, uint32_t, void *, void *);
    TOKFORGE_RESOLVE(clEnqueueMarkerWithWaitList, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(q, n, el, ev);
}

int32_t clFinish(void * q) {
    typedef int32_t (*fn_t)(void *);
    TOKFORGE_RESOLVE(clFinish, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(q);
}

int32_t clFlush(void * q) {
    typedef int32_t (*fn_t)(void *);
    TOKFORGE_RESOLVE(clFlush, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(q);
}

int32_t clWaitForEvents(uint32_t n, void * el) {
    typedef int32_t (*fn_t)(uint32_t, void *);
    TOKFORGE_RESOLVE(clWaitForEvents, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(n, el);
}

int32_t clReleaseEvent(void * e) {
    typedef int32_t (*fn_t)(void *);
    TOKFORGE_RESOLVE(clReleaseEvent, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(e);
}

int32_t clGetKernelInfo(void * k, uint32_t i, size_t s, void * v, size_t * r) {
    typedef int32_t (*fn_t)(void *, uint32_t, size_t, void *, size_t *);
    TOKFORGE_RESOLVE(clGetKernelInfo, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(k, i, s, v, r);
}

int32_t clGetKernelWorkGroupInfo(void * k, void * d, uint32_t i, size_t s, void * v, size_t * r) {
    typedef int32_t (*fn_t)(void *, void *, uint32_t, size_t, void *, size_t *);
    TOKFORGE_RESOLVE(clGetKernelWorkGroupInfo, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(k, d, i, s, v, r);
}

int32_t clGetKernelSubGroupInfo(void * k, void * d, uint32_t i, size_t is2, const void * iv, size_t s, void * v, size_t * r) {
    typedef int32_t (*fn_t)(void *, void *, uint32_t, size_t, const void *, size_t, void *, size_t *);
    TOKFORGE_RESOLVE(clGetKernelSubGroupInfo, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(k, d, i, is2, iv, s, v, r);
}

int32_t clGetEventProfilingInfo(void * e, uint32_t i, size_t s, void * v, size_t * r) {
    typedef int32_t (*fn_t)(void *, uint32_t, size_t, void *, size_t *);
    TOKFORGE_RESOLVE(clGetEventProfilingInfo, fn_t);
    if (!fn) {
        return TOKFORGE_CL_DEVICE_NOT_FOUND;
    }
    return fn(e, i, s, v, r);
}
