import torch
from torch import nn
from tqdm import tqdm
from torch import optim
from torchvision import datasets,transforms
from torch.utils.data import DataLoader,Dataset
from torch.utils.tensorboard import SummaryWriter
from model import *

# 创建SummaryWriter对象
writer = SummaryWriter('runs/mnist')


# 对图片进行预处理
transform = transforms.Compose([
    transforms.ToTensor(),  # 转为 Tensor，并自动缩放到 [0,1]
    transforms.Normalize((0.5,), (0.5,))  # 归一化到 [-1, 1]
])

# 加载数据集
train_data = datasets.MNIST(root='./dataset/mnist', train=True, download=False, transform=transform)
train_data_loader = DataLoader(train_data, batch_size=64, shuffle=True)

test_data = datasets.MNIST(root='./dataset/mnist', train=False, download=False, transform=transform)
test_data_loader = DataLoader(test_data, batch_size=64, shuffle=False)

# 三个模型
# model = Lenet()
# model = AlexNet()
model = MyModel ()

# 损失函数
criterion = nn.CrossEntropyLoss()
# 优化器
optimizer = optim.Adam(model.parameters(), lr=0.001)
# 训练轮数
epochs = 10
# 每5轮训练测试一次模型
test_epoch = 5

def caculate_acc(output, label):
    pred = torch.argmax(output, dim=1)
    correct = (pred == label).sum().item()
    acc = correct / len(label)
    return acc

def train():
    # 设置模型为训练模式
    model.train()
    # 全局步长
    global_steps = 0
    for epoch in range(epochs):
        train_tqdm = tqdm(train_data_loader, desc=f"Epoch {epoch+1}/{epochs}",leave=True)
        # 记录每一轮的损失
        total_loss = 0
        # 记录样本数量、
        total_sample = 0
        for batch_idx,(input,label) in enumerate(train_tqdm):
            # 计算输出
            output = model(input)
            # 计算损失
            loss = criterion(output, label)
            total_loss += loss.item() * input.size(0)
            total_sample += input.size(0)
            # 计算正确率
            acc = caculate_acc(output, label)
            # 梯度清零
            optimizer.zero_grad()
            # 反向传播
            loss.backward()
            # 更新参数
            optimizer.step()
            # 在进度条设置训练损失和正确率
            train_tqdm.set_postfix({
                'loss': f'{loss.item():.4f}',
                'acc': f'{acc:.4f}'
            })
            # 在SummaryWriter中记录训练损失和正确率
            writer.add_scalar('Train/Loss', loss.item(), global_steps)
            writer.add_scalar('Train/Acc', acc, global_steps)
        # 打印每一轮的损失
        print(f"第{epoch + 1}轮训练损失: {total_loss / total_sample:.4f}")
        # 测试模式
        if(epoch % test_epoch == 0):
            loss,acc = test()
            # 在tensorboard添加数据
            writer.add_scalar('Test/Loss', loss, epoch)
            writer.add_scalar('Test/Acc', acc, epoch)
            # 打印测试正确率
            print(f"第{epoch + 1}轮测试正确率: {acc:.4f}")


def test():
    # 设置模型为测试模型
    model.eval()
    # 总损失,总正确数,总样本数
    test_loss, test_correct, total = 0, 0, 0

    # 禁用梯度
    with torch.no_grad():
        test_tqdm = tqdm(test_data_loader, desc="Testing", leave=True)
        for batch_idx,(input,labels) in enumerate(test_tqdm):
            outputs = model(input)
            # 统计指标
            test_loss += criterion(outputs, labels).item() * input.size(0)
            test_correct += (outputs.argmax(1) == labels).sum().item()
            total += len(labels)
            # 在进度条显示损失和正确率
            test_tqdm.set_postfix({
                'loss': f'{test_loss / total:.4f}',
                'acc': f'{(test_correct / total):.4f}'
            })

    # 记录整体测试结果
    avg_loss = test_loss / total
    avg_acc = test_correct / total

    return avg_loss, avg_acc



if __name__ == "__main__":
    train()
    # 关闭writer
    writer.close()