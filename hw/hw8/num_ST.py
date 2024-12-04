import numpy as np

def num_of_spanning_trees(graph):
    V = len(graph)
    # Compute the degree matrix D
    degree_matrix = np.zeros((V, V))
    for i in range(V):
        degree_matrix[i][i] = sum(graph[i])

    # Compute the Laplacian matrix L = D - A
    laplacian_matrix = degree_matrix - graph

    # Form the reduced Laplacian matrix L' by deleting the last row and column
    reduced_laplacian = np.delete(laplacian_matrix, V - 1, axis=0)
    reduced_laplacian = np.delete(reduced_laplacian, V - 1, axis=1)

    # Calculate the determinant of L'
    num_trees = round(np.linalg.det(reduced_laplacian))

    return int(num_trees)

# Driver program
if __name__ == '__main__':
    # Adjacency matrix representation of the graph
    graph = [
        [0, 1, 1, 0, 0, 1],
        [1, 0, 0, 0, 1, 0],
        [1, 0, 0, 1, 1, 0],
        [0, 0, 1, 0, 1, 0],
        [0, 1, 1, 1, 0, 1],
        [1, 0, 0, 0, 1, 0]
    ]

    num_trees = num_of_spanning_trees(graph)
    print(f"The number of spanning trees is: {num_trees}")
