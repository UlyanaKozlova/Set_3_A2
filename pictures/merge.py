import matplotlib.pyplot as plt
import pandas as pd
import numpy as np

df = pd.read_excel('merge.xlsx')

x = df.iloc[:, 0]
y1 = df.iloc[:, 1]
y2 = df.iloc[:, 2]
y3 = df.iloc[:, 3]

plt.figure(figsize=(10, 6))

plt.plot(x, y1, linewidth=1.3, label='Случайный массив')
plt.plot(x, y2, linewidth=1.3, label='Отсортированный в обратном порядке массив')
plt.plot(x, y3, linewidth=1.3, label='Почти отсортированный массив')


plt.xlabel('Количество элементов массива')
plt.ylabel('Время, микросекунды')
plt.legend()
plt.grid(True, alpha=0.3)

plt.xticks(np.arange(min(x), max(x) + 1, (max(x) - min(x)) / 15))
plt.yticks(np.arange(min(min(y1), min(y2), min(y3)),
                     max(max(y1), max(y2), max(y3)) + 0.01,
                     (max(max(y1), max(y2), max(y3))
                      - min(min(y1), min(y2), min(y3))) / 20))

plt.tight_layout()
plt.show()
