import pandas as pd
import torch
from torch import optim
from torch.utils.data import TensorDataset,DataLoader
from sklearn.model_selection import train_test_split
from sklearn.preprocessing import StandardScaler
from model import *
from tqdm import tqdm

def load_data():
    # 数字特征
    num_features = ['页数','价格','评论数量']

    # 标签
    target = '评分'

    # 获取数据
    data = pd.read_excel('实验3-豆瓣读书评价分析.xlsx')

    # 获取书名
    book_names = data['书名']

    # 处理出版时间，转换为书籍年龄
    data['出版时间'] = pd.to_datetime(data['出版时间'],errors='coerce').dt.year
    current_time = pd.Timestamp.now().year
    data['书籍年龄'] = current_time - data['出版时间']

    # 特征编码，使用频率编码
    data['作者'] = data['作者'].map(data['作者'].value_counts())
    data['出版社'] = data['出版社'].map(data['出版社'].value_counts())

    # 进行特征归一化
    features = num_features + ['作者','出版社','书籍年龄']
    scaler = StandardScaler()
    data[features] = scaler.fit_transform(data[features])

    # 获取输入和输出并进行返回
    x = data[features]
    y = data[target]

    # 将处理后的数据和书名组成一个新的特征集合
    mapdata = pd.concat([x, book_names], axis=1)

    return x,y,mapdata,features

def split_data(x,y):
    # 切割数据集
    x_train, x_test, y_train, y_test = train_test_split(x, y, test_size=0.3, random_state=42)

    # 转换为张量
    x_train,x_test,y_train,y_test = torch.FloatTensor(x_train.values), torch.FloatTensor(x_test.values), torch.FloatTensor(y_train.values), torch.FloatTensor(y_test.values)

    # 创建数据集
    train_dataset = TensorDataset(x_train,y_train)
    test_dataset = TensorDataset(x_test,y_test)

    # 创建数据集加载器
    train_loader = DataLoader(train_dataset,batch_size=128,shuffle=True)
    test_loader = DataLoader(test_dataset,batch_size=128,shuffle=False)

    return train_loader,test_loader

def train(train_loader,test_loader,input_size,epochs = 25):
    # 导入模型
    model = BPModel(input_size=input_size, hidden_size=256, output_size=1)

    # 定义损失函数
    criterion = nn.MSELoss()

    # 定义优化器
    optimizer = optim.Adam(model.parameters(),lr=0.001)

    # 初始化最佳损失
    best_loss = float('inf')

    # 训练
    for epoch in range(epochs):
        # 设置模型为训练模型式
        model.train()

        # 初始化进度条
        train_tqdm = tqdm(train_loader, desc=f'Epoch {epoch + 1}/{epochs}', leave=True)

        for input,label in train_tqdm:
            # 计算输出
            output = model(input)
            # 计算损失
            loss = criterion(output,label.unsqueeze(1))
            # 梯度清零
            optimizer.zero_grad()
            # 反向传播
            loss.backward()
            # 更新参数
            optimizer.step()
            # 设置损失
            train_tqdm.set_postfix({
                'loss': f'{loss.item():.4f}'
            })
        # 测试
        model.eval()
        # 禁用梯度
        with torch.no_grad():
            test_loss = 0
            test_tqdm = tqdm(test_loader,desc='Testing',leave=True)
            for input,label in test_tqdm:
                # 输出
                output = model(input)
                # 损失
                loss = criterion(output,label.unsqueeze(1))
                test_loss += loss.item()
            if test_loss < best_loss:
                best_loss = test_loss
                torch.save(model.state_dict(),'best_model.pth')




def test(test_loader,input_size):
    # 加载最佳模型
    model = BPModel(input_size=input_size, hidden_size=256, output_size=1)
    model.load_state_dict(torch.load('best_model.pth'))
    # 设置模型为测试模式
    model.eval()
    # 设置损失函数
    criterion = nn.MSELoss()
    # 初始化测试损失
    test_loss = 0
    # 初始化正确个数
    total_correct_10 = 0
    total_correct_05 = 0
    # 初始化总样本数
    total_sample = 0
    # 定义评分容忍范围
    tolerance_10 = 1.0
    tolerance_05 = 0.5
    # 禁用梯度
    with torch.no_grad():
        # 初始化测试进度条
        test_tqdm = tqdm(test_loader,desc='Testing',leave=True)
        # 测试
        for input, label in test_tqdm:
            # 输出
            output = model(input)
            # 损失
            loss = criterion(output,label.unsqueeze(1))
            test_loss += loss.item()
            # 计算准确率
            predictions = output.squeeze()
            # 容忍度为0.5的正确个数
            total_correct_05 += torch.sum(torch.abs(predictions - label) <= tolerance_05).item()
            # 容忍度为1.0的正确个数
            total_correct_10 += torch.sum(torch.abs(predictions - label) <= tolerance_10).item()
            total_sample += label.size(0)

    # 计算平均损失和准确率
    avg_loss = test_loss / len(test_loader)
    avg_acc_10 = total_correct_10 / total_sample * 100
    avg_acc_05 = total_correct_05 / total_sample * 100

    print(f'训练损失(MSE): {avg_loss:.4f}')
    print(f'1.0 容忍度的准确率: {avg_acc_10:.2f}%')
    print(f'0.5 容忍度的准确率: {avg_acc_05:.2f}%')






if __name__ == '__main__':
    # 加载数据
    x, y, mapdata, features= load_data()
    # 切割数据集
    train_loader,test_loader = split_data(x,y)
    # 训练模型
    train(train_loader,test_loader,input_size=len(features))
    # 测试模型
    test(test_loader,input_size=len(features))