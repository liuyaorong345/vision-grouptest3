# TASK1 类与对象：食堂点单系统
from abc import ABC, abstractmethod


class Dish(ABC):
    count = 0  # 统计对象个数

    def __init__(self, name, price, stock):
        self._name = name
        self.price = price
        self.stock = stock
        Dish.count += 1

    @property
    def name(self):
        return self._name

    @property
    def price(self):
        return self._price

    @price.setter
    def price(self, p):
        if p <= 0:
            raise ValueError("价格必须大于0")
        self._price = p

    @property
    def stock(self):
        return self._stock

    @stock.setter
    def stock(self, s):
        if s < 0:
            raise ValueError("库存不能小于0")
        self._stock = s

    def sell(self, n):
        if n <= 0:
            raise ValueError("数量必须大于0")
        if n > self._stock:
            raise ValueError(f"{self._name} 库存不够，只剩 {self._stock} 份")
        self._stock -= n

    @abstractmethod
    def show(self):
        pass

    def cost(self, n):
        return self._price * n


class Rice(Dish):
    def __init__(self, name, price, stock, soup):
        super().__init__(name, price, stock)
        self._soup = soup

    def show(self):
        print(f"{self.name}（配{self._soup}）{self.price} 元/份")


class Noodle(Dish):
    def __init__(self, name, price, stock, spicy):
        super().__init__(name, price, stock)
        if spicy < 0 or spicy > 3:
            raise ValueError("辣度只能是0~3")
        self._spicy = spicy

    def show(self):
        level = ["不辣", "微辣", "中辣", "特辣"]
        print(f"{self.name}（{level[self._spicy]}）{self.price} 元/碗")


class Drink(Dish):
    def __init__(self, name, price, stock, temp):
        super().__init__(name, price, stock)
        self._temp = temp

    def show(self):
        print(f"{self.name}（{self._temp}）{self.price} 元/杯")

    def cost(self, n):
        if n <= 1:
            return self.price * n
        return self.price + self.price * 0.5 * (n - 1)  # 第二杯半价


class Order:
    def __init__(self):
        self.items = []

    def add(self, dish, num):
        dish.sell(num)
        self.items.append((dish, num))

    def show(self):
        for dish, num in self.items:
            print(f"{num} 份 ", end="")
            dish.show()

    def total(self):
        s = 0
        for dish, num in self.items:
            s += dish.cost(num)
        return s

    def empty(self):
        return len(self.items) == 0

    def clear(self):
        self.items = []


def show_menu(menu):
    for i in range(len(menu)):
        print(f"{i + 1}. ", end="")
        menu[i].show()


def main():
    menu = [
        Rice("宫保鸡丁盖饭", 14, 20, "紫菜蛋花汤"),
        Noodle("牛肉面", 12, 3, 2),
        Drink("冰红茶", 5, 50, "冰"),
        Drink("可乐", 4, 50, "常温"),
    ]
    order = Order()

    while True:
        print()
        print("===== 食堂点单 =====")
        print("1. 查看菜单")
        print("2. 点单")
        print("3. 查看订单")
        print("4. 结账")
        print("5. 修改价格")
        print("0. 退出")

        try:
            choice = int(input("请选择："))
        except ValueError:
            print("输入有误")
            continue

        if choice == 0:
            break
        elif choice == 1:
            show_menu(menu)
        elif choice == 2:
            show_menu(menu)
            try:
                idx = int(input("菜品编号："))
                num = int(input("数量："))
            except ValueError:
                print("输入有误")
                continue
            if idx < 1 or idx > len(menu):
                print("没有这个菜")
                continue
            try:
                order.add(menu[idx - 1], num)
                print("已加入订单")
            except ValueError as e:
                print(f"点单失败：{e}")
        elif choice == 3:
            if order.empty():
                print("订单为空")
            else:
                order.show()
                print(f"合计：{order.total()} 元")
        elif choice == 4:
            if order.empty():
                print("订单为空")
            else:
                order.show()
                print(f"合计：{order.total()} 元")
                print("支付成功")
                order.clear()
        elif choice == 5:
            try:
                idx = int(input("菜品编号："))
                p = float(input("新价格："))
            except ValueError:
                print("输入有误")
                continue
            if idx < 1 or idx > len(menu):
                print("没有这个菜")
                continue
            try:
                menu[idx - 1].price = p
                print("修改成功")
            except ValueError as e:
                print(f"修改失败：{e}")
        else:
            print("输入有误")

    print(f"一共创建了 {Dish.count} 个菜品对象")


if __name__ == "__main__":
    main()