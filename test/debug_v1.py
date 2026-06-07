import numpy as np

add = np.fromfile("debug_add_out.bin", np.float32).reshape(1,197,768)
mean = np.fromfile("debug_mean_out.bin", np.float32).reshape(1,197,1)
final = np.fromfile("c_output.bin", np.float32).reshape(1,197,768)
golden = np.load("xxx.npy")  # 标准输出

idx = (0, 0, 527)
print("Add     :", add[idx])
print("Mean    :", mean[idx[0], idx[1], 0])
print("C-out   :", final[idx])
print("Golden  :", golden[idx])

# 误差核对
recalc = add[idx] - mean[idx[0], idx[1], 0]
print("手动减法结果 :", recalc)
print("与实际结果误差:", final[idx] - recalc)