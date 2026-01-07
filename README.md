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

## TODO:
    * set up clang
        * setup -fboudns-safety
        * setup asan
    * setup boost
