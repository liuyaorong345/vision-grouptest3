import cv2
import numpy as np

# 读取原图
img = cv2.imread("images/logo.png")

# 打印图片是否读取成功
print(img is None)

# 找出白色背景位置
mask = np.all(img > 240, axis=2)

# 背景改成黑色
img[mask] = [0, 0, 0]

# 保存结果图
cv2.imwrite("images/task3_black_bg.png", img)

print("done")