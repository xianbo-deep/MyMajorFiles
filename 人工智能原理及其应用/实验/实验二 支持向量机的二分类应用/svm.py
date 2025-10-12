import scipy.io
import numpy as np
from sklearn.preprocessing import StandardScaler
from libsvm.svmutil import *
from libsvm.svm import *
from sklearn.metrics import confusion_matrix
import matplotlib.pyplot as plt

bedroom = scipy.io.loadmat('bedroom.mat')
forest = scipy.io.loadmat('forest.mat')
labelset = scipy.io.loadmat('labelset.mat')

input = np.concatenate((bedroom['bedroom'], forest['MITforest']))
output = np.array(labelset['lableset']).reshape(-1)

train_x = np.concatenate((input[0:5, :], input[10:15, :]))
test_x = np.concatenate((input[5:10, :], input[15:20, :]))
train_y = np.concatenate((output[0:5], output[10:15]))
test_y = np.concatenate((output[5:10], output[15:20]))

idx = np.random.permutation(len(train_y))
train_x = train_x[idx]
train_y = train_y[idx]

scaler = StandardScaler()
train_x = scaler.fit_transform(train_x)
test_x = scaler.transform(test_x)

prob  = svm_problem(train_y, train_x)
param = svm_parameter('-t 0 -c 4 -b 1')
model = svm_train(prob, param)

pred_y, _, _ = svm_predict(test_y, test_x, model)

cm = confusion_matrix(test_y, pred_y)
plt.matshow(cm, cmap=plt.cm.Reds)
for i in range(len(cm)):
    for j in range(len(cm)):
        plt.annotate(cm[j, i], xy=(i, j), horizontalalignment='center', verticalalignment='center', fontsize=12)
plt.ylabel('True label')
plt.xlabel('Predicted label')
plt.show()

print("done!")