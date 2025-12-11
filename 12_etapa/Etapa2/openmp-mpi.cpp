#include <map>
#include <string>
#include <vector>
#include <mpi.h>
#include <omp.h>
#include <cstring>

using namespace std;

struct DataPoint {
    string type;
    int value;
};

map<string, int> buildHistogramOpenMPMPI(const vector<DataPoint>& data, int num_threads) {
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Distribute data among processes
    int chunk_size = data.size() / size;
    int start = rank * chunk_size;
    int end = (rank == size - 1) ? data.size() : (rank + 1) * chunk_size;

    // Local histogram
    map<string, int> local_histogram;
    omp_set_num_threads(num_threads);

    #pragma omp parallel
    {
        map<string, int> thread_histogram;

        #pragma omp for
        for (int i = start; i < end; i++) thread_histogram[data[i].type] += data[i].value;

        #pragma omp critical
        {
            for (const auto& pair : thread_histogram) local_histogram[pair.first] += pair.second;
        }
    }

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