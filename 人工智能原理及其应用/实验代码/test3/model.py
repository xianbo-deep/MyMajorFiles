from torch import nn
import torch
class BPModel(nn.Module):
    def __init__(self,input_size,hidden_size,output_size):
        super(BPModel, self).__init__()
        self.net = nn.Sequential(
            nn.Linear(input_size, hidden_size),
            nn.ReLU(),
            nn.Linear(hidden_size, output_size)
        )

    def forward(self, x):
        return self.net(x)


class BookPredictor:
    def __init__(self,model_path,mapdata,features):
        self.model = BPModel(input_size=len(features), hidden_size=64, output_size=1)
        self.model.load_state_dict(torch.load(model_path))
        self.model.eval()
        self.mapdata = mapdata  # 包含书名和特征的DataFrame
        self.features = features

    def predict(self, book_name):
        book_features = self.mapdata[self.mapdata['书名'] == book_name][self.features]
        book_features = torch.FloatTensor(book_features.values[0])
        with torch.no_grad():
            prediction = self.model(book_features.unsqueeze(0))
        return prediction.item()