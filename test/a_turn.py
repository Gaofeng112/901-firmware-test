# import numpy as np
# import pdb

# # --- 用户需要配置的参数 ---
# NPY_INPUT_PATH = '../model/pow_test/case/ILSVRC2012_val_00000001.npy'  # 你的输入npy文件路径
# BINARY_OUTPUT_PATH = '../model/pow_test/input_ori.bin'         # 将要生成的二进制文件路径

# # 加载.npy文件
# input_tensor = np.load(NPY_INPUT_PATH)
# # pdb.set_trace()
# # 确保数据类型是 float32，与C代码中的 float 一致
# if input_tensor.dtype != np.float32:
#     input_tensor = input_tensor.astype(np.float32)

# # 将numpy数组以二进制形式写入文件
# input_tensor.tofile(BINARY_OUTPUT_PATH)

# # 打印出张量的形状，这在C程序中需要用到
# print(f"输入张量的形状 (C, H, W): {input_tensor.shape}")
# print(f"数据已保存到: {BINARY_OUTPUT_PATH}")


import numpy as np
import pdb
import sys # 引入sys模块

# --- 用户需要配置的参数 ---
# NPY_INPUT_PATH = '../model/n901_case_model_Single_update_update/case/ILSVRC2012_val_00000001.npy'  # 你的输入npy文件路径
NPY_INPUT_PATH = '../model/n901_board/files/mobilenet_v2/img_npy/ILSVRC2012_val_00000001.npy'  # 你的输入npy文件路径
BINARY_OUTPUT_PATH = '../model/n901_case_model_Single_update_update/input.bin'  # 生成的大端二进制文件路径

# 加载.npy文件
input_tensor = np.load(NPY_INPUT_PATH)

# 确保数据类型是 float32
if input_tensor.dtype != np.float32:
    input_tensor = input_tensor.astype(np.float32)

# --- 核心修改：转换字节序为大端 ---
# 检查当前系统的字节序
print(f"当前系统字节序: {sys.byteorder}")

# 创建一个大端字节序的dtype对象
big_endian_dtype = np.dtype('>f4') # '>'表示大端, 'f4'表示4字节浮点数

# 使用astype()进行转换，它会返回一个字节序转换后的新数组
big_endian_tensor = input_tensor.astype(big_endian_dtype)

# 将转换后的大端数组以二进制形式写入文件
big_endian_tensor.tofile(BINARY_OUTPUT_PATH)

# 打印出张量的形状，这在C程序中需要用到
print(f"输入张量的形状 (C, H, W): {input_tensor.shape}")
print(f"数据已保存到 (大端): {BINARY_OUTPUT_PATH}")

# pdb.set_trace()

