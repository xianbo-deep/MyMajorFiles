import pandas as pd
import matplotlib.pyplot as plt
from sklearn.metrics import silhouette_score
from sklearn.preprocessing import StandardScaler
from sklearn.cluster import KMeans
from sklearn.decomposition import PCA




def load_data():
    data = pd.read_csv('data.csv')
    return data

def process_data(data):
    x = data.iloc[:, 1:].values
    countries = data.iloc[:, 0].values

    # 数据标准化
    scaler = StandardScaler()
    x = scaler.fit_transform(x)

    return x, countries, scaler

# 使用轮廓系数法寻找聚类数量
def find_c(x,max_cluster_num = 10):
    # 初始化最佳c值和最佳轮廓系数
    best_c = 2
    best_score = -1 # 轮廓系数范围是[-1,1]，初始设定为-1

    # 计算轮廓系数
    for c in range(2,max_cluster_num+1):
        # 创建kmeans模型
        kmeas = KMeans(
            n_clusters=c,
            random_state=42,
            n_init=10 # 用不同初始中心运行10次，取结果最好的
        )

        # 训练模型并预测所属样本簇
        labels = kmeas.fit_predict(x)

        # 计算当前c值的轮廓系数
        score = silhouette_score(x, labels)

        # 更新
        if score > best_score:
            best_c = c
            best_score = score

    # 输出
    print(f'最佳c值为：{best_c}')
    print(f'最佳轮廓系数为：{best_score}')

    return best_c


def train(x,countries,best_c,data):
    kmeans = KMeans(
        n_clusters=best_c,
        random_state=42,
        n_init=10
    )

    # 训练模型并预测所属样本簇
    data['label'] = kmeans.fit_predict(x)

    return data


def plot(x,countries,data):
    # 设置可以显示中文
    plt.rcParams['font.sans-serif'] = ['SimHei']  # 黑体
    plt.rcParams['axes.unicode_minus'] = False

    plt.figure(figsize=(10,8))
    x = PCA(n_components=2).fit_transform(x)
    plt.scatter(x[:,0],x[:,1],c=data['label'])

    # 添加国家名称
    for i, country in enumerate(countries):
        plt.text(x[i,0] + 0.05,x[i,1],country,fontsize=6)

    plt.title('聚类结果')
    plt.xlabel('主成分1')
    plt.ylabel('主成分2')
    plt.grid(True)
    plt.show()


if __name__ == '__main__':
    # 加载数据
    data = load_data()
    # 处理数据
    x, countries, scaler = process_data(data)
    # 根据轮廓系数寻找最佳c值
    best_c = find_c(x)
    # 训练模型
    data = train(x,countries,best_c,data)
    # 画图
    plot(x,countries,data)