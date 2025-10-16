from torch import optim
import os
import torch
from tqdm import tqdm
from model import *
from sklearn.model_selection import train_test_split
from torch.utils.data import DataLoader
from torch.nn.utils.rnn import pad_sequence


# 超参数设置
VOCAB_SIZE = 89527
EMBEDDING_DIM = 128
BATCH_SIZE = 128
HIDDEN_DIM = 512
EPOCHS = 10
LR = 3e-4
MAX_LEN = 200

# 导入模型
model = LSTMModel(VOCAB_SIZE,EMBEDDING_DIM,HIDDEN_DIM)

# 损失函数
criterion = nn.BCEWithLogitsLoss()

# 优化器
optimizer = optim.Adam(model.parameters(),lr=LR)

# 加载数据
def load_data(folder_path,label):
    # 文本存储容器
    texts = []
    # 标签存储容器
    labels = []
    for file_name in os.listdir(folder_path):
        # 获取文件路径
        file_path = os.path.join(folder_path,file_name)
        # 读取文件内容
        with open(file_path,'r',encoding='utf-8') as f:
            text = f.read()
        # 添加文本和标签
        texts.append(text)
        labels.append(label)

    return texts,labels
# 加载词表
def load_imdb_vocab(vocab_path = "aclImdb/imdb.vocab"):
    with open(vocab_path,'r',encoding='utf-8') as f:
        vocab = [line.strip() for line in f.readlines()]

    # 创建词汇映射
    # <pad>:填充标记
    # <unk>:未知标记
    word2idx = {'<pad>': 0, '<unk>': 1}
    for i,word in enumerate(vocab):
        word2idx[word] = i + 2

    return word2idx

def caculate_acc(output, label):
    # 进行sigmoid映射
    output = torch.sigmoid(output)
    # 四舍五入
    output = torch.round(output)
    acc = (output == label).float().sum()
    return acc

def train(train_loader,val_loader):
    for epoch in range(EPOCHS):
        model.train()
        total_loss = 0
        total_samples = 0
        total_acc = 0
        train_tqdm = tqdm(train_loader,desc=f"Epoch {epoch+1}/{EPOCHS}",leave=True)
        for texts,labels in train_tqdm:
            # 梯度清零
            optimizer.zero_grad()
            # 计算输出
            output = model(texts)
            # 计算损失
            loss = criterion(output,labels)
            total_loss += loss.item() * texts.shape[0]
            total_acc += caculate_acc(output, labels)
            total_samples += texts.shape[0]
            # 反向传播
            loss.backward()
            # 更新参数
            optimizer.step()
            # 记录损失
            train_tqdm.set_postfix({
                'loss': f'{loss.item():.4f}'
            })

        print(f"第{epoch+1}轮的训练平均损失为：{total_loss / total_samples:.4f}")
        print(f"第{epoch+1}轮的训练正确率为：{total_acc / total_samples:.4f}")

        # 进行验证
        val_tqdm = tqdm(val_loader,desc=f"Testing",leave=True)
        model.eval()
        val_loss = 0
        val_samples = 0
        val_acc = 0
        with torch.no_grad():
            for texts,labels in val_tqdm:
                # 输出
                output = model(texts)
                # 损失
                loss = criterion(output,labels)
                val_loss += loss.item() * texts.shape[0]
                val_samples += texts.shape[0]
                val_acc += caculate_acc(output, labels)
                val_tqdm.set_postfix({
                    'loss': f'{loss.item():.4f}'
                })

        print(f"第{epoch+1}轮的验证平均损失为：{val_loss / val_samples:.4f}")
        print(f"第{epoch+1}轮的验证正确率为：{val_acc / val_samples:.4f}")

def test(test_loader):
    model.eval()
    test_loss = 0
    test_samples = 0
    test_acc = 0
    test_tqdm = tqdm(test_loader,desc=f"Testing",leave=True)
    with torch.no_grad():
        for texts,labels in test_tqdm:
            output = model(texts)
            loss = criterion(output,labels)
            test_loss += loss.item() * texts.shape[0]
            test_acc += caculate_acc(output,labels)
            test_samples += texts.shape[0]
            test_tqdm.set_postfix({
                'loss': f'{loss.item():.4f}'
            })

    print(f"测试平均损失为：{test_loss / test_samples:.4f}")
    print(f"测试准确率为：{test_acc / test_samples:.4f}")


# 填充函数，保证每个批次的序列长度相同
def collate_fn(batch):
    texts, labels = zip(*batch)
    texts = pad_sequence(texts, batch_first=True, padding_value=0)  # <pad> = 0
    labels = torch.tensor(labels, dtype=torch.float)
    return texts, labels




if __name__ == "__main__":
    # 加载词汇表
    word2idx = load_imdb_vocab()

    # 加载数据集
    train_texts_pos , train_labels_pos = load_data("aclImdb/train/pos",1)
    train_texts_neg , train_labels_neg = load_data("aclImdb/train/neg",0)
    test_texts_pos , test_labels_pos = load_data("aclImdb/test/pos",1)
    test_texts_neg , test_labels_neg = load_data("aclImdb/test/neg",0)

    # 合并数据集
    train_texts = train_texts_pos + train_texts_neg
    train_labels = train_labels_pos + train_labels_neg
    test_texts = test_texts_pos + test_texts_neg
    test_labels = test_labels_pos + test_labels_neg

    # 分隔训练集和测试集
    train_texts,val_texts,train_labels,val_labels = train_test_split(train_texts,train_labels,test_size=0.2,random_state=42)

    # 创建数据集
    train_dataset = IMDBDataset(train_texts,train_labels,word2idx,MAX_LEN)
    val_dataset = IMDBDataset(val_texts,val_labels,word2idx,MAX_LEN)
    test_dataset = IMDBDataset(test_texts,test_labels,word2idx,MAX_LEN)

    # 创建数据加载器
    train_loader = DataLoader(train_dataset,batch_size=BATCH_SIZE,shuffle=True,collate_fn=collate_fn)
    val_loader = DataLoader(val_dataset,batch_size=BATCH_SIZE,shuffle=False,collate_fn=collate_fn)
    test_loader = DataLoader(test_dataset,batch_size=BATCH_SIZE,shuffle=False,collate_fn=collate_fn)

    # 训练
    train(train_loader, val_loader)

    # 测试
    test(test_loader)