import os
import struct

def convert_endianess(input_data):
    int_size = 4
    if len(input_data) % int_size != 0:
        raise ValueError("数据长度不是32位整数的倍数")
    
    # Unpack the data into a list of 32-bit integers (big-endian)
    unpacked_data = struct.unpack('>' + 'I' * (len(input_data) // int_size), input_data)
    
    # Pack the data back into bytes with little-endian format
    packed_data = struct.pack('<' + 'I' * len(unpacked_data), *unpacked_data)
    
    return packed_data

def process_folder(folder_path):
    target_bin_file = 'output.bin'
    output_bin_file = 'output_s.bin'
    
    input_file_path = os.path.join(folder_path, target_bin_file)
    output_file_path = os.path.join(folder_path, output_bin_file)
    
    if not os.path.exists(input_file_path):
        print(f"文件 {target_bin_file} 在文件夹 {folder_path} 中不存在，跳过此文件夹。")
        return
    
    with open(input_file_path, 'rb') as f:
        data = f.read()
    
    converted_data = convert_endianess(data)
    
    with open(output_file_path, 'wb') as f:
        f.write(converted_data)
    print(f"文件 {output_bin_file} 已成功创建在文件夹 {folder_path} 中。")

def batch_process(parent_directory):
    base_folder_name = "../model/pow_test"
    start_index = 1
    end_index = 0
    
    for index in range(start_index, end_index + 1):
        folder_name = f"{index:05}{base_folder_name}"  # 格式化为5位数字+固定后缀
        folder_path = os.path.join(parent_directory, folder_name,"case")
        
        if os.path.isdir(folder_path):  # 检查文件夹是否存在
            process_folder(folder_path)
        else:
            print(f"文件夹 {folder_name} 不存在，跳过。")

# 使用示例
parent_directory = '../model/pow_test/'  # 替换为你的父目录路径
batch_process(parent_directory)



