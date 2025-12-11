#include <map>
#include <string>
#include <vector>
#include <omp.h>

using namespace std;

struct DataPoint {
    string type;
    int value;
};

map<string, int> buildHistogramOpenMP(const vector<DataPoint>& data, int num_threads) {
    map<string, int> histogram;
    omp_set_num_threads(num_threads);

    // Local histograms
    #pragma omp parallel
    {
        map<string, int> local_histogram;

        // Process data chunk
        #pragma omp for
        for (size_t i = 0; i < data.size(); i++) local_histogram[data[i].type] += data[i].value;

        // Merge local histograms into global histogram
        #pragma omp critical
        {
            for (const auto& pair : local_histogram) histogram[pair.first] += pair.second;
        }
    }

    return histogram;
}
