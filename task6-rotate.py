import cv2
import numpy as np

# 读取原图
img = cv2.imread("images/logo.png")

# 获取图片尺寸
h, w = img.shape[:2]

# 以图片中心为旋转点，向左旋转 45°
center = (w / 2, h / 2)
rot_mat = cv2.getRotationMatrix2D(center, 45, 1.0)

# 计算旋转后的新画布尺寸
abs_cos = np.abs(rot_mat[0, 0])
abs_sin = np.abs(rot_mat[0, 1])
new_w = int(h * abs_sin + w * abs_cos)
new_h = int(h * abs_cos + w * abs_sin)

# 平移到新画布中心
rot_mat[0, 2] += (new_w - w) / 2
rot_mat[1, 2] += (new_h - h) / 2

# 执行旋转
rotate = cv2.warpAffine(img, rot_mat, (new_w, new_h))

# 保存结果
cv2.imwrite("images/task6_rotate.png", rotate)

print("done")