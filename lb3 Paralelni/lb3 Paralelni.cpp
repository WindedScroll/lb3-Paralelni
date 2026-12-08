#include <iostream>
#include <vector>
#include <omp.h>
#include <cmath>
#include <iomanip>
#include <limits>
#include <map>
#include <random>
#include <Windows.h>

using namespace std;
const int INF = INT_MAX;

int getValidInput(int min_val, int max_val)
{
    int choice;
    while (true)
    {
        cin >> choice;
        if (cin.fail() || choice < min_val || choice > max_val)
        {
            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            cout << "Помилка! Введіть число від " << min_val << " до " << max_val << ": ";
        }
        else
        {
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            return choice;
        }
    }
}

double countPolynom(double A, double B) 
{
    return  1.1 * pow(A, 2) - 0.6 * A * B + 0.9 * pow(B, 2) + 0.3 * A - 1.7 * B + 2.2;
}

map<int, vector<vector<int>>> getTestMatrices()
{
    map<int, vector<vector<int>>> matrices;

    matrices[1] =
    {
        {0, INF, INF, INF, INF, INF, INF},
        {1, 0, -1, 5, INF, INF, INF},
        {2, 4, 0, 3, INF, -2, 6},
        {7, 8, -4, 0, INF, INF, INF},
        {INF, 10, INF, 11, 0, INF, 9},
        {12, INF, 13, INF, 14, 0, INF},
        {-5, 15, INF, -6, INF, 16, 0}
    };

    matrices[2] =
    {
        {0, INF, 1, INF, 3, INF, 4},
        {INF, 0, INF, 5, INF, INF, INF},
        {2, INF, 0, INF, INF, -2, 6},
        {7, 8, INF, 0, INF, INF, INF},
        {INF, 10, INF, 11, 0, INF, 9},
        {12, INF, 13, INF, INF, 0, INF},
        {-3, 14, INF, -1, INF, INF, 0}
    };

    matrices[3] =
    {
        {0, INF, 1, INF, 15, INF, INF},
        {INF, 0, -1, 3, INF, 4, INF},
        {2, INF, 0, -2, INF, INF, 6},
        {7, 8, 5, 0, INF, INF, INF},
        {INF, 10, INF, 11, 0, 6, 9},
        {12, INF, 13, INF, 14, 0, INF},
        {15, INF, INF, -6, INF, -3, 0}
    };

    matrices[4] =
    {
        {0, INF, 1, INF, 3, INF, 4},
        {2, 0, INF, 5, INF, INF, INF},
        {-2, INF, 0, INF, INF, -2, 6},
        {INF, 8, INF, 0, INF, INF, INF},
        {INF, INF, INF, 7, 0, INF, 9},
        {11, INF, 12, INF, INF, 0, INF},
        {INF, -4, INF, -1, INF, 10, 0}
    };

    matrices[5] =
    {
        {0, 1, 2, 7, INF, 12, INF},
        {INF, 0, -1, 5, INF, INF, INF},
        {INF, INF, 0, 3, INF, INF, 6},
        {INF, 8, -4, 0, INF, INF, INF},
        {INF, 10, INF, 11, 0, INF, 6},
        {INF, INF, 13, INF, 14, 0, INF},
        {-5, 15, INF, -6, INF, 16, 0}
    };

    matrices[6] =
    {
        {0, 2, -5, INF, INF, INF, 4},
        {1, 0, INF, 5, INF, INF, INF},
        {3, INF, 0, INF, INF, -2, 6},
        {7, 8, INF, 0, INF, INF, -4},
        {INF, -1, INF, 11, 0, INF, 9},
        {10, INF, 12, INF, 8, 0, 8},
        {-3, INF, INF, INF, INF, INF, 0}
    };

    matrices[7] =
    {
        {0, INF, INF, INF, INF, INF, INF},
        {INF, 0, 5, INF, INF, INF, INF},
        {2, INF, 0, INF, INF, -2, 6},
        {7, 8, INF, 0, INF, INF, INF},
        {INF, 10, INF, INF, 0, INF, 6},
        {12, INF, 13, INF, INF, 0, INF},
        {-5, 15, INF, -6, INF, INF, 0}
    };

    matrices[8] =
    {
        {0, INF, 1, INF, 3, INF, 4},
        {INF, 0, INF, INF, INF, INF, INF},
        {2, INF, 0, INF, INF, -2, 6},
        {7, 8, INF, 0, INF, INF, INF},
        {INF, 10, INF, 11, 0, INF, 9},
        {INF, INF, INF, INF, INF, 0, INF},
        {-3, 14, INF, -1, INF, INF, 0}
    };

    matrices[9] =
    {
        {0, INF, 1, INF, 3, INF, 4},
        {INF, 0, 2, 5, INF, 7, INF},
        {INF, 12, 0, INF, INF, -2, 6},
        {INF, 8, INF, 0, 13, INF, INF},
        {INF, 10, INF, 11, 0, -3, 9},
        {INF, INF, INF, INF, INF, 0, INF},
        {INF, 14, INF, -1, INF, INF, 0}
    };

    matrices[10] =
    {
        {0, INF, INF, INF, 3, INF, 4},
        {INF, 0, -1, INF, INF, INF, INF},
        {2, 5, 0, INF, INF, -2, 6},
        {7, INF, 12, 0, INF, 11, INF},
        {INF, 1, INF, 10, 0, INF, 9},
        {INF, INF, INF, -4, INF, 0, INF},
        {8, INF, -3, 10, INF, INF, 0}
    };

    return matrices;
}

vector<vector<int>> generateRandomGraph(int N)
{
    vector<vector<int>> graph(N, vector<int>(N, INF));
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> prob_dis(1, 100);
    uniform_int_distribution<int> weight_dis(1, 50);

    for (int i = 0; i < N; ++i)
    {
        graph[i][i] = 0;
        for (int j = 0; j < N; ++j)
        {
            if (i != j && prob_dis(gen) <= 70) 
            {
                graph[i][j] = weight_dis(gen);
            }
        }
    }
    return graph;
}

void task1_Polynom()
{
    cout << "\n--- Завдання 1: Обчислення поліному (Варіант 4) ---\n";
    cout << "Введіть розмірність масивів A і B (від 10000 до 1000000): ";
    int N = getValidInput(10000, 1000000);

    vector<double> A(N), B(N), C_seq(N), C_par1(N), C_par2(N);

    srand(static_cast<unsigned int>(time(nullptr))); 
    for (int i = 0; i < N; ++i)
    {
        A[i] = 1.0 + (static_cast<double>(rand()) / RAND_MAX) * (10000.0 - 1.0);
        B[i] = 1.0 + (static_cast<double>(rand()) / RAND_MAX) * (10000.0 - 1.0);
    }

    double start_seq = omp_get_wtime();
    for (int i = 0; i < N; ++i)
    {
        C_seq[i] = countPolynom(A[i], B[i]);
    }
    double end_seq = omp_get_wtime();
    cout << fixed << setprecision(10);
    cout << "\nПослідовний час: " << (end_seq - start_seq) << " с\n";


    omp_set_num_threads(2);
    double start_par1 = omp_get_wtime();
#pragma omp parallel for
    for (int i = 0; i < N; ++i)
    {
        C_par1[i] = countPolynom(A[i], B[i]);
    }
    double end_par1 = omp_get_wtime();
    cout << "Паралельний час (2 потоки): " << (end_par1 - start_par1) << " с\n";

    omp_set_num_threads(4);
    double start_par2 = omp_get_wtime();
#pragma omp parallel for
    for (int i = 0; i < N; ++i)
    {
        C_par2[i] = countPolynom(A[i], B[i]);
    }
    double end_par2 = omp_get_wtime();
    cout << "Паралельний час (4 потоки): " << (end_par2 - start_par2) << " с\n";

    cout << fixed << setprecision(6);
    cout << "\nВхідні дані та результати обчислення поліному:\n";
    cout << "Перші 3 елементи:\n";
    for (int i = 0; i < 3; ++i)
    {
        cout << "i = " << i << ": A[" << i << "] = " << A[i]
            << ", B[" << i << "] = " << B[i]
            << " -> C[" << i << "] = " << C_seq[i] << "\n";
    }
    cout << "...\nОстанні 3 елементи:\n";
    for (int i = N - 3; i < N; ++i)
    {
        cout << "i = " << i << ": A[" << i << "] = " << A[i]
            << ", B[" << i << "] = " << B[i]
            << " -> C[" << i << "] = " << C_seq[i] << "\n";
    }
}

void runParallelFloyd(const vector<vector<int>>& init_dist, const vector<vector<int>>& init_next,
    int num_threads, vector<vector<int>>& dist_out, vector<vector<int>>& next_out)
{
    int V = static_cast<int>(init_dist.size());
    dist_out = init_dist;
    next_out = init_next;

    omp_set_num_threads(num_threads);
    vector<double> thread_times(num_threads, 0.0);

    double start_par = omp_get_wtime();
#pragma omp parallel
    {
        int tid = omp_get_thread_num();
        for (int k = 0; k < V; ++k)
        {
            double t_start = omp_get_wtime();
#pragma omp for
            for (int i = 0; i < V; ++i)
            {
                for (int j = 0; j < V; ++j)
                {
                    if (dist_out[i][k] != INF && dist_out[k][j] != INF &&
                        dist_out[i][k] + dist_out[k][j] < dist_out[i][j])
                    {
                        dist_out[i][j] = dist_out[i][k] + dist_out[k][j];
                        next_out[i][j] = next_out[i][k];
                    }
                }
            }
            double t_end = omp_get_wtime();
            thread_times[tid] += (t_end - t_start);
        }
    }
    double end_par = omp_get_wtime();

    cout << fixed << setprecision(10);
    cout << "\nЗагальний час виконання паралельної версії (" << num_threads << " потоків): "
        << (end_par - start_par) << " с\n";
    for (int i = 0; i < num_threads; ++i)
    {
        cout << "  Час роботи потоку " << i << ": " << thread_times[i] << " с\n";
    }
}

void printPath(int u, int v, const vector<vector<int>>& dist, const vector<vector<int>>& next)
{
    if (dist[u][v] == INF)
    {
        cout << "Шляху між вершинами " << u + 1 << " та " << v + 1 << " не існує.\n";
        return;
    }

    cout << "Мінімальна відстань від " << u + 1 << " до " << v + 1 << ": " << dist[u][v] << "\n";
    cout << "Найкоротший шлях: " << u + 1;
    int curr = u;
    int steps = 0;
    int V = static_cast<int>(dist.size());

    while (curr != v && steps <= V)
    {
        curr = next[curr][v];
        if (curr == -1) break;
        cout << " -> " << curr + 1;
        steps++;
    }
    cout << "\n";
}

void task2_FloydWarshall()
{
    cout << "\n--- Завдання 2: Алгоритм Флойда-Уоршелла ---\n";
    cout << "Оберіть спосіб задання матриці відстаней:\n";
    cout << "1. Обрати готову тестову матрицю з Додатку 2 (1-10)\n";
    cout << "2. Згенерувати випадкову матрицю розміром N x N\n";
    cout << "Ваш вибір: ";
    int mode = getValidInput(1, 2);

    vector<vector<int>> graph;
    if (mode == 1)
    {
        cout << "Оберіть тестову матрицю (1-10): ";
        int test_choice = getValidInput(1, 10);
        map<int, vector<vector<int>>> all_matrices = getTestMatrices();
        graph = all_matrices[test_choice];
    }
    else
    {
        cout << "Введіть кількість вершин графу N (від 2 до 2000): ";
        int N = getValidInput(2, 2000);
        graph = generateRandomGraph(N);
        cout << "Згенеровано матрицю розміром " << N << " x " << N << ".\n";
    }

    int V = static_cast<int>(graph.size());
    vector<vector<int>> init_dist = graph;
    vector<vector<int>> init_next(V, vector<int>(V, -1));

    for (int i = 0; i < V; ++i)
    {
        for (int j = 0; j < V; ++j)
        {
            if (graph[i][j] != INF && i != j) init_next[i][j] = j;
        }
    }

    vector<vector<int>> dist_seq = init_dist;
    vector<vector<int>> next_seq = init_next;

    double start_seq = omp_get_wtime();
    for (int k = 0; k < V; ++k)
    {
        for (int i = 0; i < V; ++i)
        {
            for (int j = 0; j < V; ++j)
            {
                if (dist_seq[i][k] != INF && dist_seq[k][j] != INF &&
                    dist_seq[i][k] + dist_seq[k][j] < dist_seq[i][j])
                {
                    dist_seq[i][j] = dist_seq[i][k] + dist_seq[k][j];
                    next_seq[i][j] = next_seq[i][k];
                }
            }
        }
    }
    double end_seq = omp_get_wtime();
    cout << fixed << setprecision(10);
    cout << "\nЧас роботи основного (послідовного) потоку: " << (end_seq - start_seq) << " с\n";

    int max_t = omp_get_num_procs();
    cout << "Введіть 1-шу кількість потоків для паралельної версії (від 1 до " << max_t << "): ";
    int threads_1 = getValidInput(1, max_t);

    cout << "Введіть 2-гу кількість потоків для паралельної версії (від 1 до " << max_t << "): ";
    int threads_2 = getValidInput(1, max_t);

    vector<vector<int>> dist_par1, next_par1;
    vector<vector<int>> dist_par2, next_par2;

    runParallelFloyd(init_dist, init_next, threads_1, dist_par1, next_par1);
    runParallelFloyd(init_dist, init_next, threads_2, dist_par2, next_par2);

    bool show_matrices = true;
    if (V > 20)
    {
        cout << "\nРозмірність матриці велика (" << V << " x " << V << "). Вивести повні матриці на екран? (1 - Так, 0 - Ні): ";
        show_matrices = (getValidInput(0, 1) == 1);
    }

    if (show_matrices)
    {
        cout << "\nМатриця мінімальних відстаней:\n";
        for (int i = 0; i < V; ++i)
        {
            for (int j = 0; j < V; ++j)
            {
                if (dist_par2[i][j] == INF) cout << setw(5) << "INF";
                else cout << setw(5) << dist_par2[i][j];
            }
            cout << "\n";
        }

        cout << "\nМатриця найкоротших шляхів:\n";
        for (int i = 0; i < V; ++i)
        {
            for (int j = 0; j < V; ++j)
            {
                if (next_par2[i][j] == -1) cout << setw(5) << "-";
                else cout << setw(5) << next_par2[i][j] + 1;
            }
            cout << "\n";
        }
    }

    int sub_choice;
    do
    {
        cout << "\nБажаєте знайти найкоротший шлях між конкретною парою вершин? (1 - Так, 0 - Ні): ";
        sub_choice = getValidInput(0, 1);
        if (sub_choice == 1)
        {
            cout << "Введіть початкову вершину (1-" << V << "): ";
            int u = getValidInput(1, V) - 1;
            cout << "Введіть кінцеву вершину (1-" << V << "): ";
            int v = getValidInput(1, V) - 1;
            printPath(u, v, dist_par2, next_par2);
        }
    } while (sub_choice != 0);
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int choice;
    do
    {
        cout << "\n=== ГОЛОВНЕ МЕНЮ ===\n";
        cout << "1. Завдання 1 (Обчислення поліному)\n";
        cout << "2. Завдання 2 (Алгоритм Флойда-Уоршелла)\n";
        cout << "0. Вихід\n";
        cout << "Ваш вибір: ";
        choice = getValidInput(0, 2);

        if (choice == 1) task1_Polynom();
        else if (choice == 2) task2_FloydWarshall();

    } while (choice != 0);

    return 0;
}