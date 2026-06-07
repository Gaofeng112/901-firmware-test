import numpy as np
import os
import sys

# --- 用户需要配置的参数 ---
# 输入的大端字节序二进制文件路径
INPUT_BIG_ENDIAN_PATH = '../model/n901_case_model_Single_update_update/output.bin'  
# 输出的小端字节序二进制文件路径
OUTPUT_LITTLE_ENDIAN_PATH = '../model/n901_case_model_Single_update_update/output_s.bin' 

def convert_endianness(input_path, output_path):
    """
    读取一个大端字节序的 float32 二进制文件，并将其转换为小端字节序后保存。
    """
    # 检查输入文件是否存在
    if not os.path.exists(input_path):
        print(f"错误: 输入文件 '{input_path}' 不存在。")
        return

    try:
        # 1. 定义大端 float32 数据类型
        #    '>' 表示大端 (big-endian)
        #    'f4' 表示4字节浮点数 (float32)
        big_endian_dtype = np.dtype('>f4')

        # 2. 从文件读取数据，并按照大端解析
        #    np.fromfile会读取整个文件并按指定dtype解析成一维数组
        data_big_endian = np.fromfile(input_path, dtype=big_endian_dtype)
        
        if data_big_endian.size == 0:
            print(f"警告: 输入文件 '{input_path}' 为空或无法解析。")
            # 创建一个空的输出文件
            open(output_path, 'w').close()
            return
            
        print(f"成功读取 {data_big_endian.size} 个 float32 数据。")

        # 3. 转换数组的字节序为小端
        #    '<' 表示小端 (little-endian)
        #    astype会创建一个新的、字节序转换后的数组副本
        #    在x86等小端机器上，'<f4' 和 'f4' 效果一样，但显式指定更安全
        data_little_endian = data_big_endian.astype('<f4')

        # 4. 将转换后的小端数据写入新文件
        #    .tofile() 会将数组的内存内容直接写入文件。
        #    因为数组已经是小端，所以文件内容也是小端的。
        data_little_endian.tofile(output_path)

        print("-" * 30)
        print(f"文件转换成功！")
        print(f"输入 (大端): {input_path}")
        print(f"输出 (小端): {output_path}")
        print("-" * 30)
        
        # 额外检查：确认当前系统的字节序
        print(f"(当前系统字节序为: {sys.byteorder})")

    except Exception as e:
        print(f"处理文件时发生错误: {e}")

# --- 主程序入口 ---
if __name__ == "__main__":
    convert_endianness(INPUT_BIG_ENDIAN_PATH, OUTPUT_LITTLE_ENDIAN_PATH)