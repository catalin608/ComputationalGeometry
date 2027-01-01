import numpy as np
import matplotlib.pyplot as plt

points = np.loadtxt("points.csv", delimiter=",")
hull = np.loadtxt("hull.csv", delimiter=",")

plt.scatter(points[:, 0], points[:, 1],
            color="blue", label="Points", s = 1.5)

# Close the polygon
hull = np.vstack([hull, hull[0]])

plt.plot(hull[:, 0], hull[:, 1],
         color="red", marker="o", label="Convex Hull", markersize = 5)

plt.axis("equal")
plt.grid()
plt.legend()
plt.show()