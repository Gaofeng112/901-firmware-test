import numpy as np
import pdb

# --- 用户需要配置的参数 ---
GOLDEN_NPY_PATH = '../model/n901_case_model_Single_update_update/case/layer_add_new_img_ILSVRC2012_val_00000001.npy'  # 你的标准答案npy文件
C_OUTPUT_BIN_PATH = '../model/n901_case_model_Single_update_update/output_s.bin'         # C程序生成的二进制输出

# 用于防止除以零的小常数，你的脚本已经有了，这很好
EPSILON = 1e-8

# --- 比较时使用的容差 ---
# rtol: relative tolerance (相对误差), atol: absolute tolerance (绝对误差)
RTOL = 1e-5
ATOL = 1e-5

# 1. 加载标准答案
# ------------------
try:
    golden_output = np.load(GOLDEN_NPY_PATH)
except FileNotFoundError:
    print(f"错误: 标准答案文件未找到: {GOLDEN_NPY_PATH}")
    exit(1)

# 2. 从二进制文件加载C程序的输出
# --------------------------------
try:
    c_test_output_flat = np.fromfile(C_OUTPUT_BIN_PATH, dtype=np.float32)
except FileNotFoundError:
    print(f"错误: C程序输出文件未找到: {C_OUTPUT_BIN_PATH}")
    exit(1)

# 检查元素数量是否匹配
if c_test_output_flat.size != golden_output.size:
    print(f"错误: 数据量不匹配！")
    print(f"  标准答案共有 {golden_output.size} 个元素。")
    print(f"  C程序输出文件共有 {c_test_output_flat.size} 个元素。")
    exit(1)

# 将一维数组恢复为正确的张量形状
c_test_output = c_test_output_flat.reshape(golden_output.shape)

# 3. 误差统计与验证
# ====================
print(f"\n--- 误差统计 ---")

# --- 绝对误差 ---
abs_diff = np.abs(golden_output - c_test_output)
mean_abs_error = np.mean(abs_diff)
max_abs_error = np.max(abs_diff)
print(f"平均绝对误差 (MAE): {mean_abs_error:.6e}")
print(f"最大绝对误差 (Max): {max_abs_error:.6e}")

# --- 相对误差 ---
# 分母加上 EPSILON 防止除以零 (|golden - c_output| / (|golden| + ε))
relative_diff = abs_diff / (np.abs(golden_output) + EPSILON)
mean_rel_error = np.mean(relative_diff)
max_rel_error = np.max(relative_diff)

# 使用百分比显示可能更直观
print(f"平均相对误差 (MRE): {mean_rel_error:.6%}")
print(f"最大相对误差 (Max): {max_rel_error:.6%}")

# 4. 验证与分析
# ====================
are_close = np.allclose(golden_output, c_test_output, rtol=RTOL, atol=ATOL)

if are_close:
    print(f"\n✅ 验证成功: C语言函数的输出与标准答案在容差范围内一致 (rtol={RTOL}, atol={ATOL})!")
else:
    print(f"\n❌ 验证失败：输出超出容差范围 (rtol={RTOL}, atol={ATOL})。")
    # 找出最大绝对差异点信息
    max_abs_diff_index = np.unravel_index(np.argmax(abs_diff), abs_diff.shape)
    
    print(f"  最大绝对误差发生在位置: {max_abs_diff_index}")
    # 详细对比问题点 (以最大绝对误差点为例)
    print("\n  --- 问题点数值对比 (最大绝对误差点) ---")
    golden_val = golden_output[max_abs_diff_index]
    c_test_val = c_test_output[max_abs_diff_index]
    print(f"    标准答案在 {max_abs_diff_index} 的值是: {golden_val}")
    print(f"    C程序输出在 {max_abs_diff_index} 的值是: {c_test_val}")

# pdb.set_trace()
# 5. 无论成功与否，都进行最大相对误差的追溯分析
# ######################## 新增分析模块 ########################
print("\n--- 深入分析：最大相对误差追溯 ---")
max_rel_diff_index = np.unravel_index(np.argmax(relative_diff), relative_diff.shape)

golden_val_rel = golden_output[max_rel_diff_index]
c_test_val_rel = c_test_output[max_rel_diff_index]
abs_diff_at_max_rel = np.abs(golden_val_rel - c_test_val_rel)

print(f"最大相对误差 ({max_rel_error:.4%}) 发生在位置: {max_rel_diff_index}")
print(f"  - 该点的标准答案 (Golden) 值是: {golden_val_rel:.6e}")
print(f"  - 该点的 C 程序输出值是:       {c_test_val_rel:.6e}")
print(f"  - 该点的绝对误差是:             {abs_diff_at_max_rel:.6e}")

# 分析原因
if np.isclose(golden_val_rel, 0.0, atol=ATOL * 10): # 使用一个比atol稍大的阈值来判断
    print("\n  分析结论: Golden 值非常接近于零。")
    print("  这种情况下，即使绝对误差很小，相对误差也可能被显著放大。")
    print(f"  由于该点的绝对误差 ({abs_diff_at_max_rel:.2e}) 小于设定的绝对容差 (atol={ATOL:.2e}), 这种情况通常是可接受的。")
else:
    print("\n  分析结论: Golden 值并不接近于零。")
    print("  这表明此处的误差可能并非由分母过小导致，值得进一步关注。")
# ######################## 新增模块结束 ########################

# 6. 打印形状信息
# ====================
print("\n--- 张量形状 ---")
print(f"标准答案: {golden_output.shape}")
print(f"C程序输出: {c_test_output.shape}")