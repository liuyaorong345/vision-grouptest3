import cv2
import numpy as np

# 读取原图
img = cv2.imread("images/logo.png")

# 转灰度图
gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)

# 二值化：提取前景
_, binary = cv2.threshold(gray, 200, 255, cv2.THRESH_BINARY_INV)

# 膨胀，让轮廓更完整
kernel = np.ones((3, 3), np.uint8)
dilate = cv2.dilate(binary, kernel, iterations=1)

# 查找外轮廓
contours, _ = cv2.findContours(dilate, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

# 沿轮廓画红色线条
cv2.drawContours(img, contours, -1, (0, 0, 255), 2)

# 保存结果
cv2.imwrite("images/task5_contour.png", img)

print("done")