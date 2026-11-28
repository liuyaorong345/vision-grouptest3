import cv2

# 读取原图
img = cv2.imread("images/粘贴的图像.png")

if img is None:
    print("图片读取失败，检查路径和文件名")
else:
    # TASK2：彩色图转灰度图
    gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)

    # 显示原图和灰度图
    cv2.imshow("原图", img)
    cv2.imshow("灰度图", gray)

    # 保存灰度结果
    cv2.imwrite("images/task2_gray.png", gray)

    cv2.waitKey(0)
    cv2.destroyAllWindows()