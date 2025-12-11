#include <map>
#include <string>
#include <vector>
#include <pthread.h>
#include <algorithm>

using namespace std;

struct DataPoint {
    string type;
    int value;
};

// Thread argument
struct ThreadData {
    const vector<DataPoint>* data;
    int start;
    int end;
    map<string, int> local_histogram;
};

// Thread function
void* computeHistogram(void* arg) {
    ThreadData* td = (ThreadData*)arg;

    for (int i = td->start; i < td->end; i++) {
        const DataPoint& dp = (*td->data)[i];
        td->local_histogram[dp.type] += dp.value;
    }

    return nullptr;
}

map<string, int> buildHistogramPthreads(const vector<DataPoint>& data, int num_threads) {
    pthread_t* threads = new pthread_t[num_threads];
    ThreadData* thread_data = new ThreadData[num_threads];
    int chunk_size = data.size() / num_threads;

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].data = &data;
        thread_data[i].start = i * chunk_size;
        thread_data[i].end = (i == num_threads - 1) ? data.size() : (i + 1) * chunk_size;

        pthread_create(&threads[i], nullptr, computeHistogram, &thread_data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) pthread_join(threads[i], nullptr);

    // Merge local histograms
    map<string, int> global_histogram;
    for (int i = 0; i < num_threads; i++) for (const auto& pair : thread_data[i].local_histogram) global_histogram[pair.first] += pair.second;

    delete[] threads;
    delete[] thread_data;

    return global_histogram;
}
