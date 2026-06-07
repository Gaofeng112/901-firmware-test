# extract_mul_b.py
import onnx
import numpy as np
import struct

# --- 已根据您的 `update.onnx` 文件进行配置 ---
ONNX_MODEL_PATH = '../model/n901_case_vit_Mul_16_16_update_update/update.onnx'
# 在 update.onnx 中, Mul 节点的常量输入张量名称为 'B'
CONSTANT_TENSOR_NAME = "vit_blocks.0.norm1.weight" 
OUTPUT_BIN_FILE = "mul_b.bin"
# ---------------------------------------------

def extract_and_save_tensor(model_path, tensor_name, output_file):
    """
    从 ONNX 模型中查找一个常量张量（initializer），并将其以
    [shape_len, shape_array..., data_array...] 的二进制格式保存。
    """
    try:
        model = onnx.load(model_path)
    except FileNotFoundError:
        print(f"错误: ONNX 模型文件未找到 '{model_path}'")
        return

    target_tensor = None
    for initializer in model.graph.initializer:
        if initializer.name == tensor_name:
            target_tensor = initializer
            break
            
    if target_tensor is None:
        print(f"错误: 在模型的 initializers 中未找到名为 '{tensor_name}' 的张量。")
        return

    from onnx.numpy_helper import to_array
    numpy_array = to_array(target_tensor)
        
    if numpy_array.dtype != np.float32:
        print(f"警告: 张量数据类型为 {numpy_array.dtype}, 将其转换为 float32。")
        numpy_array = numpy_array.astype(np.float32)

    shape = numpy_array.shape
    shape_len = len(shape)
    
    if shape_len > 3:
        print(f"警告: 张量维度为 {shape_len} (>3)，您的C代码可能不支持。")

    print(f"找到张量 '{tensor_name}'")
    print(f"  - 维度 (Shape): {shape}")
    print(f"  - 秩 (Rank/shape_len): {shape_len}")
    print(f"  - 数据类型: {numpy_array.dtype}")

    with open(output_file, 'wb') as f:
        # 1. 写入 shape_len (uint32_t)
        f.write(struct.pack('<I', shape_len))
        # 2. 写入 shape 数组 (每个维度是 uint32_t)
        for dim in shape:
            f.write(struct.pack('<I', dim))
        # 3. 写入数据
        f.write(numpy_array.tobytes())
        
    print(f"成功将张量数据写入到 '{output_file}'")

if __name__ == "__main__":
    extract_and_save_tensor(ONNX_MODEL_PATH, CONSTANT_TENSOR_NAME, OUTPUT_BIN_FILE)