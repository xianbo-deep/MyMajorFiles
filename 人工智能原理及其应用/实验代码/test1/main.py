import matplotlib.pyplot as plt
import pandas as pd
import numpy as np
from sklearn.linear_model import LinearRegression
from sklearn.metrics import r2_score

def process_data():
    # 获取训练数据
    data = pd.read_csv('房价预测.csv')
    x = data['Year'].values
    y = data['Price'].values
    # 转成二维数组
    x = x.reshape(-1,1)
    return x, y


def train(x,y):
    # 创建模型
    model = LinearRegression()
    model.fit(x,y)
    # 获取拟合参数
    slope = model.coef_[0]
    intercept = model.intercept_

    # 打印拟合方程
    print(f"拟合直线方程: Price = {slope:.3f} * Year + {intercept:.3f}")

    predicted = model.predict(x)

    # 计算R^2系数
    r2_sklearn = r2_score(y, predicted)

    print(f"R² (sklearn): {r2_sklearn:.6f}")

    # 画图
    plot(x,y,predicted,slope,intercept)

def plot(x,y,predicted,slope,intercept):
    plt.rcParams['font.sans-serif'] = ['SimHei']  # 黑体
    plt.rcParams['axes.unicode_minus'] = False
    plt.figure(figsize=(10,5))
    plt.scatter(x,y,color='blue',label='实际房价')
    plt.plot(x,predicted,'r--',label=f'拟合直线:predicted = {slope:.3f} * Year + {intercept:.3f}')
    plt.title('2000-2013年房价线性回归拟合')
    plt.xlabel('年份')
    plt.ylabel('价格')
    plt.legend()
    plt.grid(True)
    plt.show()
if __name__ == '__main__':
    x, y = process_data()
    train(x,y)



