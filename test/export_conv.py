import onnx
import numpy as np

# --- 配置 ---
ONNX_MODEL_PATH = '../model/n901_case_vit_conv_16_16_update_update/update.onnx'  # <--- 请将这里替换为你的 ONNX 文件路径
TENSOR_NAMES = {
    'weight': 'vit_patch_embed.proj.weight', # 从图中读取的权重张量名
    'bias': 'vit_patch_embed.proj.bias'      # 从图中读取的偏置张量名
}
OUTPUT_FILENAMES = {
    'weight': 'conv_weight.bin', # 输出的权重文件名
    'bias': 'conv_bias.bin'      # 输出的偏置文件名
}
# ------------

# 加载 ONNX 模型
try:
    model = onnx.load(ONNX_MODEL_PATH)
    print(f"成功加载模型: {ONNX_MODEL_PATH}")
except Exception as e:
    print(f"错误：无法加载模型文件。请检查路径: {ONNX_MODEL_PATH}")
    print(f"详细信息: {e}")
    exit()

# 在模型的初始化器(initializer)中查找权重和偏置
found_tensors = {name: False for name in TENSOR_NAMES.values()}

for tensor in model.graph.initializer:
    if tensor.name == TENSOR_NAMES['weight']:
        print(f"找到权重张量: '{tensor.name}'")
        # 将 ONNX 张量转换为 NumPy 数组
        weight_array = onnx.numpy_helper.to_array(tensor)
        # 将数组以 float32 格式保存为二进制文件
        weight_array.astype(np.float32).tofile(OUTPUT_FILENAMES['weight'])
        print(f" -> 已保存到 '{OUTPUT_FILENAMES['weight']}' (形状: {weight_array.shape}, 大小: {weight_array.size * 4} bytes)")
        found_tensors[tensor.name] = True
    
    elif tensor.name == TENSOR_NAMES['bias']:
        print(f"找到偏置张量: '{tensor.name}'")
        bias_array = onnx.numpy_helper.to_array(tensor)
        bias_array.astype(np.float32).tofile(OUTPUT_FILENAMES['bias'])
        print(f" -> 已保存到 '{OUTPUT_FILENAMES['bias']}' (形状: {bias_array.shape}, 大小: {bias_array.size * 4} bytes)")
        found_tensors[tensor.name] = True

print("\n--- 摘要 ---")
for name, found in found_tensors.items():
    if not found:
        print(f"警告：未在模型中找到名为 '{name}' 的张量。")