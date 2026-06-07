project_name='npu_run'

bcc_version='2.2.3'
optimize_level='O2'
compile_mode='release'
do_float_store='yes'
do_strip_symbol='no'

# Remove all
rm -rf ./lib/libnpu

# Build libnpu
cd ../libnpu
make COMPILE_MODE=$compile_mode BCC_VERSION=$bcc_version OPTIMIZE_LEVEL=$optimize_level DO_FLOAT_STORE=$do_float_store
cp -r ./build/$compile_mode/libnpu ../$project_name/lib/libnpu

# Build application
cd ../$project_name
make TARGET=$project_name COMPILE_MODE=$compile_mode BCC_VERSION=$bcc_version OPTIMIZE_LEVEL=$optimize_level DO_FLOAT_STORE=$do_float_store DO_STRIP_SYMBOL=$do_strip_symbol

# Copy to grmon
cp ./build/$compile_mode/$project_name ../grmon/windows/bin64/programs/$project_name
