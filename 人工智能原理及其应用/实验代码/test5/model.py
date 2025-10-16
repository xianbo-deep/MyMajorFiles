import torch
from torch import nn
from torch.utils.data import Dataset


class LSTMModel(nn.Module):
    def __init__(self,vocab_size,embedding_dim,hidden_dim):
        super().__init__()
        self.embedding = nn.Embedding(vocab_size,embedding_dim)
        self.lstm = nn.LSTM(embedding_dim,hidden_dim,batch_first=True)
        self.fc = nn.Linear(hidden_dim,1)

        self.dropout = nn.Dropout(0.5)


    def forward(self,x):
        # 对离散映射进行词嵌入
        embedding = self.dropout(self.embedding(x))
        # 使用RNN进行语义信息提取
        # output:所有时间步的输出特征
        # hidden:所有时间步的最终隐藏层状态
        # cell:细胞状态
        output, (hidden,cell) = self.lstm(embedding)
        # 获取最后一个时间步的输出
        hidden = hidden[-1,:,:]
        # 丢弃层
        hidden = self.dropout(hidden)
        # 线性层进行分类
        output = self.fc(hidden)

        return output.squeeze(1)





class IMDBDataset(Dataset):
    def __init__(self,texts,labels,word2idx,max_len):
        self.texts = texts
        self.labels = labels
        self.word2idx = word2idx
        self.max_len = max_len


    def __len__(self):
        return len(self.texts)

    def __getitem__(self,idx):
        text = self.texts[idx]
        label = self.labels[idx]

        # 文本清洗
        tokens = text.split()[:self.max_len]

        # 创建文本索引
        # 如果单词不存在，使用'<unk>'的索引代替
        sequence = [self.word2idx.get(token, self.word2idx['<unk>']) for token in tokens]

        # 填充文本
        text = torch.tensor(sequence,dtype=torch.long)

        # 标签
        label = torch.tensor(label,dtype=torch.float)

        return text,label