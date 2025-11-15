import matplotlib.pyplot as plt
import pandas as pd
import numpy as np

df = pd.read_excel('comparerandom.xlsx')

x = df.iloc[:, 0]
y1 = df.iloc[:, 1]
y2 = df.iloc[:, 2]
y3 = df.iloc[:, 3]
y4 = df.iloc[:, 4]
y5 = df.iloc[:, 5]
y6 = df.iloc[:, 6]

plt.figure(figsize=(10, 6))

plt.plot(x, y1, linewidth=1, label='Merge Sort')
plt.plot(x, y2, linewidth=1, label='Гибридная сортировка с переходом 5')
plt.plot(x, y3, linewidth=1, label='Гибридная сортировка с переходом 10')
plt.plot(x, y4, linewidth=1, label='Гибридная сортировка с переходом 20')
plt.plot(x, y5, linewidth=1, label='Гибридная сортировка с переходом 30')
plt.plot(x, y6, linewidth=1, label='Гибридная сортировка с переходом 50')

plt.xlabel('Количество элементов массива')
plt.ylabel('Время, микросекунды')
plt.title("Сортировки на случайном массиве")
plt.legend()
plt.grid(True, alpha=0.3)

plt.xticks(np.arange(min(x), max(x) + 1, (max(x) - min(x)) / 15))
plt.yticks(np.arange(min(min(y1), min(y2), min(y3), min(y4), min(y5), min(y6)),
                     max(max(y1), max(y2), max(y3), max(y4), max(y5), max(y6)) + 0.01,
                     (max(max(y1), max(y2), max(y3), max(y4), max(y5), max(y6))
                      - min(min(y1), min(y2), min(y3), min(y4), min(y5), min(y6))) / 20))

plt.tight_layout()
plt.show()
