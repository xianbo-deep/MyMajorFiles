import numpy as np
from scipy.io import loadmat
from sklearn import svm
from sklearn.metrics import accuracy_score, classification_report
from sklearn.preprocessing import StandardScaler

# 加载数据
bedroom = loadmat('bedroom.mat')
forest = loadmat('forest.mat')
labelset = loadmat('labelset.mat')

# 把两个数据集在垂直方向上进行合并
input = np.vstack((bedroom['bedroom'], forest['MITforest']))
# 转换成一维数组
output = np.array(labelset['lableset']).reshape(-1)

# 准备训练集和测试集
train_x = np.vstack((input[0:5,:], input[10:15,:]))
# 垂直方向上进行拼接(axis= 0)
train_y = np.concatenate([output[0:5], output[10:15]])
test_x = np.vstack((input[5:10,:], input[15:20,:]))
test_y = np.concatenate([output[5:10], output[15:20]])

# 进行数据归一化
scaler = StandardScaler()

train_x = scaler.fit_transform(train_x)
test_x = scaler.transform(test_x)

# 导入模型
model = svm.SVC(kernel='linear')

# 训练模型
model.fit(train_x, train_y)

# 预测和评估
train_pred = model.predict(train_x)
test_pred = model.predict(test_x)

# 计算准确率
train_accuracy = accuracy_score(train_y, train_pred)
test_accuracy = accuracy_score(test_y, test_pred)


# 训练正确率
print(f'训练正确率: {train_accuracy * 100:.2f}%')
# 生成全面测试报告
print(classification_report(train_y, train_pred,target_names=['森林','卧室']))

# 测试正确率
print(f'测试正确率: {test_accuracy * 100:.2f}%')
print(classification_report(test_y, test_pred,target_names=['森林','卧室']))