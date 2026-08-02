# 这是一个c++初始化项目。(X_Y)
```cpp
// g++ version 16.1.0 
// cmake version 4.4.0

mkdir build && cd build
// DCMAKE_BUILD_TYPE: Debug or Release
cmake -G "Ninja" -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .
// 打包的话，输出output文件夹
cmake --install . --prefix ./output
```
