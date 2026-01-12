# Jelly
3D Ray Tracing Game Engine

## Building
```bash
bazel build //JellyEditor:JellyEditor 

# building release
#TODO:

# building just JellyEngine
bazel build //Jelly:JellyEngine
```

## Running Editor
```bash
bazel run //JellyEditor:JellyEditor 
# or
./bazel-bin/JellyEditor/JellyEditor
```

## linux specific details
when developing in linux to use the Nvidia GPU drivers instead of the Intel ones add these to your env
before running the program:
```bash
export __NV_PRIME_RENDER_OFFLOAD=1
export __GLX_VENDOR_LIBRARY_NAME=nvidia
```

# Common errors

* *gdbserver fish error*
In linux Clion running Debug hangs and nothing happens, if you are using the fish shell as your main shell then this is why:
https://sourceware.org/bugzilla/show_bug.cgi?id=26116

to fix add `SHELL=/bin/bash` to Environment variables in Edit Configurations...

this is the same as running
```bash
SHELL=/bin/bash gdbserver --once localhost:5006 bazel-bin/ ...
```

## TODO:
    * set up clang
        * setup -fboudns-safety
        * setup asan
    * setup boost
    * setup c++ 20 standard
    * fix --fission=no for debuging with spdlog
    * findout why spdlog `color_mode` must be `always` for clion or xterm to work
    * fix toolchain setup for cross platform
        * clang pcm(-fmodules)/gcc pch
        * https://bazel.build/versions/8.5.0/extending/exec-groups
        * https://bazel.build/versions/8.5.0/tutorials/ccp-toolchain-config#before-you-begin
