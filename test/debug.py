import numpy as np
import struct

add_a = np.load("../model/n901_case_model_sub_16_16/case/ILSVRC2012_val_00000001.npy")  # 原始输入，比如 input.bin

# 读取 shape + 内容 的安全函数
def load_add_b(path):
    with open(path, "rb") as f:
        shape_len = struct.unpack('<I', f.read(4))[0]
        dims = struct.unpack('<' + 'I'*shape_len, f.read(4 * shape_len))
        print("add_b shape =", dims)
        data = np.frombuffer(f.read(), dtype=np.float32).reshape(dims)
        return data

add_b = load_add_b("add_b.bin")   # ✅ 只保留这行

add = np.fromfile("debug_add_out.bin", np.float32).reshape(1, 197, 768)
mean = np.fromfile("debug_mean_out.bin", np.float32).reshape(1, 197, 1)
final = np.fromfile("c_output.bin", np.float32).reshape(1, 197, 768)
golden = np.load("../model/n901_case_model_sub_16_16/case/layer_Sub_27_img_ILSVRC2012_val_00000001.npy")

idx = (0, 0, 523)
print("Add_a     :", add_a[idx])
print("Add_b     :", add_b[idx])
print("Add       :", add[idx])
print("Mean      :", mean[idx[0], idx[1], 0])
print("C-out     :", final[idx])
print("Golden    :", golden[idx])

recalc = add[idx] - mean[idx[0], idx[1], 0]
print("手动减法结果:", recalc)
print("误差（C-out vs 手动）:", final[idx] - recalc)