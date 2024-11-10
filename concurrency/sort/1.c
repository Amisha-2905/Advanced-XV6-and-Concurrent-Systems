#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_THREADS 4
#define THRESHOLD 42

typedef struct file
{
    char name[129];
    int id;
    char timestamp[25];
} file;

typedef struct
{
    int position;
    file *output;
    file *filess;
    int n;
} sort_data;

typedef struct
{
    file *files;
    int *count;
    int start;
    int end;
    int min_id;
} count_data;

typedef struct thread_data
{
    file *files;
    int start;
    int end;
    int (*compare)(const void *, const void *);
} thread_data;

int compare_by_name(const void *a, const void *b)
{
    file *fileA = (file *)a;
    file *fileB = (file *)b;
    return strcmp(fileA->name, fileB->name);
}

int compare_by_timestamp(const void *a, const void *b)
{
    file *fileA = (file *)a;
    file *fileB = (file *)b;
    return strcmp(fileA->timestamp, fileB->timestamp);
}

int compare_by_id(const void *a, const void *b)
{
    file *fileA = (file *)a;
    file *fileB = (file *)b;
    return fileA->id - fileB->id;
}

void merge(file *files, int start, int mid, int end, int (*compare)(const void *, const void *))
{
    int n1 = mid - start + 1;
    int n2 = end - mid;
    file *left = malloc(n1 * sizeof(file));
    file *right = malloc(n2 * sizeof(file));

    for (int i = 0; i < n1; i++)
    {
        left[i] = files[start + i];
    }
    for (int i = 0; i < n2; i++)
    {
        right[i] = files[mid + 1 + i];
    }
    int i = 0, j = 0, k = start;
    while (i < n1 && j < n2)
    {
        if (compare(&left[i], &right[j]) <= 0)
        {
            files[k++] = left[i++];
        }
        else
        {
            files[k++] = right[j++];
        }
    }
    while (i < n1)
    {
        files[k++] = left[i++];
    }
    while (j < n2)
    {
        files[k++] = right[j++];
    }
    free(left);
    free(right);
}

void *parallel_merge_sort(void *arg)
{
    thread_data *data = (thread_data *)arg;
    int start = data->start;
    int end = data->end;
    int (*compare)(const void *, const void *) = data->compare;

    if (start < end)
    {
        int mid = start + (end - start) / 2;

        pthread_t left_thread, right_thread;
        thread_data left_data = {data->files, start, mid, compare};
        thread_data right_data = {data->files, mid + 1, end, compare};

        pthread_create(&left_thread, NULL, parallel_merge_sort, &left_data);
        pthread_create(&right_thread, NULL, parallel_merge_sort, &right_data);

        pthread_join(left_thread, NULL);
        pthread_join(right_thread, NULL);

        merge(data->files, start, mid, end, compare);
    }
    pthread_exit(NULL);
}

void *count_chunk(void *arg)
{
    count_data *data = (count_data *)arg;
    for (int i = data->start; i <= data->end; i++)
    {
        int index = data->files[i].id - data->min_id;
        data->count[index] += 1;
    }
    pthread_exit(NULL);
}

void parallel_count_sort_by_id(file *files, int n)
{
    int min = INT_MAX;
    int max = 0;
    for (int i = 0; i < n; i++)
    {
        if (files[i].id < min)
        {
            min = files[i].id;
        }
        if (files[i].id > max)
        {
            max = files[i].id;
        }
    }
    int range = max - min + 1;

    int *count_array = calloc(range, sizeof(int));
    int *local_counts[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++)
    {
        local_counts[i] = calloc(range, sizeof(int));
    }

    pthread_t threads[MAX_THREADS];
    count_data count_thread[MAX_THREADS];
    int chunk_size = n / MAX_THREADS;
    for (int t = 0; t < MAX_THREADS; t++)
    {
        int start = t * chunk_size;
        int end;
        if (t == MAX_THREADS - 1)
        {
            end = n - 1;
        }
        else
        {
            end = start + chunk_size - 1;
        }
        count_thread[t].files = files;
        count_thread[t].count = local_counts[t];
        count_thread[t].start = start;
        count_thread[t].end = end;
        count_thread[t].min_id = min;
        pthread_create(&threads[t], NULL, count_chunk, &count_thread[t]);
    }
    for (int t = 0; t < MAX_THREADS; t++)
    {
        pthread_join(threads[t], NULL);
    }
    for (int i = 0; i < range; i++)
    {
        for (int t = 0; t < MAX_THREADS; t++)
        {
            count_array[i] += local_counts[t][i];
        }
    }
    for (int i = 1; i < range; i++)
    {
        count_array[i] += count_array[i - 1];
    }

    file *output = malloc(n * sizeof(file));
    for (int i = n - 1; i >= 0; i--)
    {
        int j = files[i].id - min;
        int pos = count_array[j] - 1;
        output[pos] = files[i];
        count_array[j] -= 1;
    }
    for (int i = 0; i < n; i++)
    {
        files[i] = output[i];
    }
    free(count_array);
    for (int i = 0; i < MAX_THREADS; i++)
    {
        free(local_counts[i]);
    }
    free(output);
}

void counting_sort_by_position(file *filess, file *output, int n, int position, char *field)
{
    int count[256] = {0};

    for (int i = 0; i < n; i++)
    {
        int index;
        if (strcmp(field, "name") == 0)
        {
            index = (unsigned char)filess[i].name[position];
        }
        else
        {
            index = (unsigned char)filess[i].timestamp[position];
        }
        count[index] += 1;
    }
    for (int i = 1; i < 256; i++)
        count[i] += count[i - 1];

    for (int i = n - 1; i >= 0; i--)
    {
        int index;
        if (strcmp(field, "name") == 0)
        {
            index = (unsigned char)filess[i].name[position];
        }
        else
        {
            index = (unsigned char)filess[i].timestamp[position];
        }
        output[count[index] - 1] = filess[i];
        count[index] -= 1;
    }
    for (int i = 0; i < n; i++)
    {
        filess[i] = output[i];
    }
}

void *parallel_counting_sort(void *arg)
{
    sort_data *data = (sort_data *)arg;
    counting_sort_by_position(data->filess, data->output, data->n, data->position, "name");
    pthread_exit(NULL);
}

void *parallel_counting_sort_timestamp(void *arg)
{
    sort_data *data = (sort_data *)arg;
    counting_sort_by_position(data->filess, data->output, data->n, data->position, "timestamp");
    pthread_exit(NULL);
}

void counting_sort_name_parallel(file *files, int n)
{
    pthread_t threads[MAX_THREADS];
    sort_data thread_data[MAX_THREADS];
    file *output = malloc(n * sizeof(file));

    for (int position = 127; position >= 0; position--)
    {
        int threadd;
        if (MAX_THREADS < 128)
        {
            threadd = MAX_THREADS;
        }
        else
        {
            threadd = 128;
        }
        int chunk = 128 / threadd;

        for (int t = 0; t < threadd; t++)
        {
            thread_data[t].position = position;
            thread_data[t].filess = files;
            thread_data[t].output = output;
            thread_data[t].n = n;
            pthread_create(&threads[t], NULL, parallel_counting_sort, &thread_data[t]);
        }
        for (int t = 0; t < threadd; t++)
        {
            pthread_join(threads[t], NULL);
        }
    }
    free(output);
}

void counting_sort_timestamp_parallel(file *files, int n)
{
    pthread_t threads[MAX_THREADS];
    sort_data thread_data[MAX_THREADS];
    file *output = malloc(n * sizeof(file));

    for (int position = 24; position >= 0; position--)
    {
        int threadd;
        if (MAX_THREADS < 25)
        {
            threadd = MAX_THREADS;
        }
        else
        {
            threadd = 25;
        }
        int chunk = 25 / threadd;

        for (int t = 0; t < threadd; t++)
        {
            thread_data[t].position = position;
            thread_data[t].filess = files;
            thread_data[t].output = output;
            thread_data[t].n = n;
            pthread_create(&threads[t], NULL, parallel_counting_sort_timestamp, &thread_data[t]);
        }
        for (int t = 0; t < threadd; t++)
        {
            pthread_join(threads[t], NULL);
        }
    }
    free(output);
}

int main()
{
    int n;
    scanf("%d", &n);
    file *files = malloc(n * sizeof(file));
    for (int i = 0; i < n; i++)
    {
        scanf("%s %d %s", files[i].name, &files[i].id, files[i].timestamp);
    }
    char column[20];
    scanf("%s", column);
    if (strcmp(column, "ID") == 0)
    {
        printf("ID\n");
        if (n <= THRESHOLD)
        {
            parallel_count_sort_by_id(files, n);
        }
        else
        {
            thread_data data;
            data.files = files;
            data.start = 0;
            data.end = n - 1;
            data.compare = compare_by_id;
            pthread_t thread;
            pthread_create(&thread, NULL, parallel_merge_sort, &data);
            pthread_join(thread, NULL);
        }
    }
    else if (strcmp(column, "Name") == 0)
    {
        printf("Name\n");
        if (n <= THRESHOLD)
        {
            counting_sort_name_parallel(files, n);
        }
        else
        {
            thread_data data;
            data.files = files;
            data.start = 0;
            data.end = n - 1;
            data.compare = compare_by_name;
            pthread_t thread;
            pthread_create(&thread, NULL, parallel_merge_sort, &data);
            pthread_join(thread, NULL);
        }
    }
    else if (strcmp(column, "Timestamp") == 0)
    {
        printf("Timestamp\n");
        if (n <= THRESHOLD)
        {
            counting_sort_timestamp_parallel(files, n);
        }
        else
        {
            thread_data data;
            data.files = files;
            data.start = 0;
            data.end = n - 1;
            data.compare = compare_by_timestamp;
            pthread_t thread;
            pthread_create(&thread, NULL, parallel_merge_sort, &data);
            pthread_join(thread, NULL);
        }
    }
    for (int i = 0; i < n; i++)
    {
        printf("%s %d %s\n", files[i].name, files[i].id, files[i].timestamp);
    }
    free(files);
    return 0;
}
