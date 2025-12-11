#include <map>
#include <string>
#include <vector>
#include <mpi.h>
#include <pthread.h>
#include <cstring>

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

map<string, int> buildHistogramMPIPthreads(const vector<DataPoint>& data, int num_threads) {
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Distribute data among processes
    int chunk_size = data.size() / size;
    int start = rank * chunk_size;
    int end = (rank == size - 1) ? data.size() : (rank + 1) * chunk_size;

    // Local histogram
    pthread_t* threads = new pthread_t[num_threads];
    ThreadData* thread_data = new ThreadData[num_threads];

    int local_size = end - start;
    int local_chunk = local_size / num_threads;

    // Create threads
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].data = &data;
        thread_data[i].start = start + i * local_chunk;
        thread_data[i].end = (i == num_threads - 1) ? end : start + (i + 1) * local_chunk;

        pthread_create(&threads[i], nullptr, computeHistogram, &thread_data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) pthread_join(threads[i], nullptr);

    // Merge local histograms
    map<string, int> local_histogram;
    for (int i = 0; i < num_threads; i++) for (const auto& pair : thread_data[i].local_histogram) local_histogram[pair.first] += pair.second;

    delete[] threads;
    delete[] thread_data;

    map<string, int> global_histogram;
    if (rank == 0) {
		// Master receives histograms
        global_histogram = local_histogram;

        for (int i = 1; i < size; i++) {
            int count;
            MPI_Recv(&count, 1, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            for (int j = 0; j < count; j++) {
                char key[256];
                int value;

                MPI_Recv(key, 256, MPI_CHAR, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                MPI_Recv(&value, 1, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

                global_histogram[string(key)] += value;
            }
        }
    } else {
		// Worker sends histograms
        int count = local_histogram.size();
        MPI_Send(&count, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);

        for (const auto& p : local_histogram) {
            char key[256];
            strncpy(key, p.first.c_str(), 255);
            key[255] = '\0';

            MPI_Send(key, 256, MPI_CHAR, 0, 0, MPI_COMM_WORLD);
            MPI_Send(&p.second, 1, MPI_INT, 0, 0, MPI_COMM_WORLD);
        }
    }

    return global_histogram;
}