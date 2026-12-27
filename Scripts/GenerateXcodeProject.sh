# Must be used from the root of the project.
mkdir build-xcode
cd build-xcode || exit
cmake -G "Xcode" .. -DCMAKE_BUILD_TYPE=RelWithDebInfo
exit