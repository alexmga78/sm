#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
#include <string>
#include <chrono>
#ifdef USE_MPI
#include <mpi.h>
#endif

using namespace std;

// Parsed CSV data entry
struct DataPoint {
    string type;
    int value;
};

vector<DataPoint> readCSV(const string& filename) {
    vector<DataPoint> data;
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return data;
    }

    string line;
	// header
	getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);
        string type, valueStr;

        if (getline(ss, type, ',') && getline(ss, valueStr)) {
            DataPoint dp;
            dp.type = type;
            dp.value = stoi(valueStr);
            data.push_back(dp);
        }
    }

    file.close();
    return data;
}

void printHistogram(const map<string, int>& histogram) {
    for (const auto& pair : histogram) cout << pair.first << ": " << pair.second << endl;
}

#ifdef USE_OPENMP
extern map<string, int> buildHistogramOpenMP(const vector<DataPoint>& data, int num_threads);
#endif

#ifdef USE_MPI
extern map<string, int> buildHistogramMPI(const vector<DataPoint>& data);
#endif

// Serial implementation
map<string, int> buildHistogramSerial(const vector<DataPoint>& data) {
    map<string, int> histogram;
    for (const auto& dp : data) histogram[dp.type] += dp.value;
    return histogram;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        cerr << "Usage: " << argv[0] << " <input_file> <num_threads>" << endl;
        return 1;
    }

    string filename = argv[1];
    int num_threads = stoi(argv[2]);

    // For MPI, initialize early to get rank
    int rank = 0;
#ifdef USE_MPI
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
#endif

    vector<DataPoint> data = readCSV(filename);

    if (data.empty()) {
        if (rank == 0) cerr << "Error: No data read from file" << endl;
#ifdef USE_MPI
        MPI_Finalize();
#endif
        return 1;
    }

    if (rank == 0) cout << "Loaded " << data.size() << " data points" << endl;

    map<string, int> histogram;
    auto start = chrono::high_resolution_clock::now();

#ifdef USE_OPENMP
    histogram = buildHistogramOpenMP(data, num_threads);
#elif defined(USE_MPI)
    histogram = buildHistogramMPI(data);
#else
    // Serial fallback
    histogram = buildHistogramSerial(data);
#endif

    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration<double, std::milli>(end - start);

    if (rank == 0) {
        printHistogram(histogram);
        cout << "\nExecution time: " << duration.count() << " ms" << endl;
    }

#ifdef USE_MPI
    MPI_Finalize();
#endif

    return 0;
}
