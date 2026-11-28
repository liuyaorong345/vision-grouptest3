import cv2

# 读取原图
img = cv2.imread("images/logo.png")

# 拆分 B、G、R 三个通道
b, g, r = cv2.split(img)

# 分别保存单通道结果
cv2.imwrite("images/task4_b.png", b)
cv2.imwrite("images/task4_g.png", g)
cv2.imwrite("images/task4_r.png", r)

print("done")