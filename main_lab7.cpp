
#include <iostream>
#include <limits>
#include <random>
#include <vector>
#include <chrono>

using Matrix = std::vector<std::vector<int>>;
using AdjacencyList = std::vector<std::vector<int>>;

// Самописный стек
template <typename T>
class Stack {
private:
    std::vector<T> data;
    
public:
    void push(T value) {
        data.push_back(value);
    }

    void pop() {
        data.pop_back();
    }

    T top() {
        return data.back();
    }

    bool empty() {
        return data.empty();
    }
};

Matrix generateMatrix(int vertexCount) {
    Matrix matrix(vertexCount, std::vector<int>(vertexCount, 0));
    std::random_device device;
    std::mt19937 generator(device());
    std::bernoulli_distribution edge(0.5);

    for (int i = 0; i < vertexCount; ++i) {
        for (int j = i + 1; j < vertexCount; ++j) {
            matrix[i][j] = matrix[j][i] = edge(generator);
        }
    }

    return matrix;
}

void printMatrix(const Matrix& matrix) {
    for (const auto& row : matrix) {
        for (int value : row) {
            std::cout << value << ' ';
        }
        std::cout << '\n';
    }
}

void dfsMatrixRecursive(const Matrix& matrix, int vertex, std::vector<bool>& visited,
                        std::vector<int>& order) {
    visited[vertex] = true;
    order.push_back(vertex);

    for (int neighbour = 0; neighbour < static_cast<int>(matrix.size()); ++neighbour) {
        if (matrix[vertex][neighbour] == 1 && !visited[neighbour]) {
            dfsMatrixRecursive(matrix, neighbour, visited, order);
        }
    }
}

std::vector<int> traverseMatrixRecursive(const Matrix& matrix, int start) {
    std::vector<bool> visited(matrix.size(), false);
    std::vector<int> order;

    dfsMatrixRecursive(matrix, start, visited, order);
    for (int vertex = 0; vertex < static_cast<int>(matrix.size()); ++vertex) {
        if (!visited[vertex]) {
            dfsMatrixRecursive(matrix, vertex, visited, order);
        }
    }

    return order;
}

AdjacencyList makeAdjacencyList(const Matrix& matrix) {
    AdjacencyList list(matrix.size());

    for (int vertex = 0; vertex < static_cast<int>(matrix.size()); ++vertex) {
        for (int neighbour = 0; neighbour < static_cast<int>(matrix.size()); ++neighbour) {
            if (matrix[vertex][neighbour] == 1) {
                list[vertex].push_back(neighbour);
            }
        }
    }

    return list;
}

// Вывод списка смежности
void printAdjacencyList(const AdjacencyList& list) {
    for (int i = 0; i < static_cast<int>(list.size()); ++i) {
        std::cout << i + 1 << ": ";

        for (int neighbour : list[i]) {
            std::cout << neighbour + 1 << ' ';
        }

        std::cout << '\n';
    }
}

void dfsListRecursive(const AdjacencyList& list, int vertex, std::vector<bool>& visited,
                      std::vector<int>& order) {
    visited[vertex] = true;
    order.push_back(vertex);

    for (int neighbour : list[vertex]) {
        if (!visited[neighbour]) {
            dfsListRecursive(list, neighbour, visited, order);
        }
    }
}

std::vector<int> traverseListRecursive(const AdjacencyList& list, int start) {
    std::vector<bool> visited(list.size(), false);
    std::vector<int> order;

    dfsListRecursive(list, start, visited, order);
    for (int vertex = 0; vertex < static_cast<int>(list.size()); ++vertex) {
        if (!visited[vertex]) {
            dfsListRecursive(list, vertex, visited, order);
        }
    }

    return order;
}

std::vector<int> traverseMatrixIterative(const Matrix& matrix, int start) {
    std::vector<bool> visited(matrix.size(), false);
    std::vector<int> order;

    std::vector<int> starts{start};
    for (int vertex = 0; vertex < static_cast<int>(matrix.size()); ++vertex) {
        if (vertex != start) {
            starts.push_back(vertex);
        }
    }

    for (int componentStart : starts) {
        if (visited[componentStart]) {
            continue;
        }

        std::vector<int> stack{componentStart};

        while (!stack.empty()) {
            int vertex = stack.back();
            stack.pop_back();

            if (visited[vertex]) {
                continue;
            }

            visited[vertex] = true;
            order.push_back(vertex);

            for (int neighbour = static_cast<int>(matrix.size()) - 1; neighbour >= 0;
                 --neighbour) {
                if (matrix[vertex][neighbour] == 1 && !visited[neighbour]) {
                    stack.push_back(neighbour);
                }
            }
        }
    }

    return order;
}

// Нерекурсивный обход DFS по списку смежности
std::vector<int> traverseListIterative(const AdjacencyList& list, int start) {
    std::vector<bool> visited(list.size(), false);
    std::vector<int> order;

    std::vector<int> starts{start};

    for (int vertex = 0; vertex < static_cast<int>(list.size()); ++vertex) {
        if (vertex != start) {
            starts.push_back(vertex);
        }
    }

    for (int componentStart : starts) {
        if (visited[componentStart]) {
            continue;
        }

        Stack<int> stack;
        stack.push(componentStart);

        while (!stack.empty()) {
            int vertex = stack.top();
            stack.pop();

            if (visited[vertex]) {
                continue;
            }

            visited[vertex] = true;
            order.push_back(vertex);

            for (int i = static_cast<int>(list[vertex].size()) - 1; i >= 0; --i) {
                int neighbour = list[vertex][i];

                if (!visited[neighbour]) {
                    stack.push(neighbour);
                }
            }
        }
    }

    return order;
}

void printOrder(const std::vector<int>& order) {
    for (int vertex : order) {
        std::cout << vertex + 1 << ' ';
    }
    std::cout << '\n';
}

int main() {
    int vertexCount;
    while (true) {
        std::cout << "Введите количество вершин: ";
        if (std::cin >> vertexCount && vertexCount > 0) {
            break;
        }
        std::cerr << "Количество вершин должно быть положительным числом.\n";
        if (std::cin.eof()) {
            return 1;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    Matrix matrix = generateMatrix(vertexCount);
    AdjacencyList list = makeAdjacencyList(matrix);

    std::cout << "\nМатрица смежности:\n";
    printMatrix(matrix);

    // Вывод списка смежности
    std::cout << "\nСписок смежности:\n";
    printAdjacencyList(list);

    int startVertex;
    while (true) {
        std::cout << "Введите начальную вершину обхода (от 1 до " << vertexCount << "): ";
        if (!(std::cin >> startVertex)) {
            std::cerr << "Введите целый номер вершины от 1 до " << vertexCount << ".\n";
            if (std::cin.eof()) {
                return 1;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        if (startVertex < 1 || startVertex > vertexCount) {
            std::cerr << "Номер вершины должен быть от 1 до " << vertexCount << ".\n";
            continue;
        }

        break;
    }
    const int start = startVertex - 1;

    // Рекурсивный обход по матрице
    auto time1 = std::chrono::high_resolution_clock::now();
    std::vector<int> result1 = traverseMatrixRecursive(matrix, start);
    auto time2 = std::chrono::high_resolution_clock::now();

    std::cout << "\nОбход DFS рекурсивно по матрице:\n";
    printOrder(result1);
    std::cout << "Время выполнения: "
              << std::chrono::duration_cast<std::chrono::microseconds>(time2 - time1).count()
              << " мкс\n";

    // Рекурсивный обход по списку смежности
    auto time3 = std::chrono::high_resolution_clock::now();
    std::vector<int> result2 = traverseListRecursive(list, start);
    auto time4 = std::chrono::high_resolution_clock::now();

    std::cout << "\nОбход DFS рекурсивно по спискам смежности:\n";
    printOrder(result2);
    std::cout << "Время выполнения: "
              << std::chrono::duration_cast<std::chrono::microseconds>(time4 - time3).count()
              << " мкс\n";

    // Нерекурсивный обход по матрице
    auto time5 = std::chrono::high_resolution_clock::now();
    std::vector<int> result3 = traverseMatrixIterative(matrix, start);
    auto time6 = std::chrono::high_resolution_clock::now();

    std::cout << "\nОбход DFS нерекурсивно по матрице:\n";
    printOrder(result3);
    std::cout << "Время выполнения: "
              << std::chrono::duration_cast<std::chrono::microseconds>(time6 - time5).count()
              << " мкс\n";

    // Нерекурсивный обход по списку смежности
    auto time7 = std::chrono::high_resolution_clock::now();
    std::vector<int> result4 = traverseListIterative(list, start);
    auto time8 = std::chrono::high_resolution_clock::now();

    std::cout << "\nОбход DFS нерекурсивно по спискам смежности:\n";
    printOrder(result4);
    std::cout << "Время выполнения: "
              << std::chrono::duration_cast<std::chrono::microseconds>(time8 - time7).count()
              << " мкс\n";

    return 0;
}

//выводить списки смежности, использовать самописный стек из 3 лабы, применить не рекурсивныый обход к спискам, вычислить время для каждого из обходов