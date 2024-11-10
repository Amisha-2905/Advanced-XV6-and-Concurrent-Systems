#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

typedef struct user
{
    int user_id;
    int file;
    char operation[10];
    int arrival_time;
} user;

typedef struct File
{
    sem_t read_count;
    sem_t write_count;
    int read_counter;
    int write_counter;
    bool exist;
} File;

time_t start_time;
int concurrency;
int tolerance;
int num_files;
int r, w, d;
File *files;

void *handle_request(void *arg)
{
    user *request = (user *)arg;
    sleep(request->arrival_time);
    time_t request_time;
    time(&request_time);
    int current = (int)(request_time - start_time);
    printf("\033[1;33mUser %d has made request for performing %s on file %d at %d seconds\033[0m\n", request->user_id, request->operation, request->file, current);
    sleep(1);
    while (1)
    {
        time_t now;
        time(&now);
        int time_waited = (int)(now - request_time);
        if (time_waited >= tolerance)
        {
            current = (int)(now - start_time);
            printf("\033[1;31mUser %d canceled the request due to no response at %d seconds\033[0m\n", request->user_id, current);
            free(request);
            return NULL;
        }
        int file = request->file;
        if (file < 0 || file > num_files || files[file].exist == false)
        {
            current = (int)(now - start_time);
            printf("\033[1;37mLAZY has declined the request of User %d at %d seconds because an invalid/deleted file was requested.\033[0m\n", request->user_id, current);
            free(request);
            return NULL;
        }
        if (strcmp(request->operation, "READ") == 0)
        {
            files[file].read_counter++;
            if (sem_trywait(&files[file].read_count) == 0 && (files[file].read_counter + files[file].write_counter) <= concurrency)
            {
                current = (int)(now - start_time);
                printf("\033[1;35mLAZY has taken up the request of User %d at %d seconds\033[0m\n", request->user_id, current);
                sleep(r);
                sem_post(&files[file].read_count);
                time(&now);
                current = (int)(now - start_time);
                printf("\033[1;32mThe request for User %d was completed at %d seconds\033[0m\n", request->user_id, current);
                // printf("Read_before: %d for user %d at file %d\n", files[file].read_counter, request->user_id, file);
                files[file].read_counter--;
                // printf("Read_after: %d for user %d at file %d\n", files[file].read_counter, request->user_id, file);
                free(request);
                return NULL;
            }
            files[file].read_counter--;
        }
        else if (strcmp(request->operation, "WRITE") == 0)
        {
            files[file].write_counter++;
            if (sem_trywait(&files[file].write_count) == 0 && (files[file].read_counter + files[file].write_counter) <= concurrency)
            {
                current = (int)(now - start_time);
                printf("\033[1;35mLAZY has taken up the request of User %d at %d seconds\033[0m\n", request->user_id, current);
                sleep(w);
                sem_post(&files[file].write_count);
                time(&now);
                current = (int)(now - start_time);
                printf("\033[1;32mThe request for User %d was completed at %d seconds\033[0m\n", request->user_id, current);
                // printf("Write_before: %d for user %d at file %d\n", files[file].write_counter, request->user_id, file);
                files[file].write_counter--;
                // printf("Write_after: %d for user %d at file %d\n", files[file].write_counter, request->user_id, file);
                free(request);
                return NULL;
            }
            files[file].write_counter--;
        }
        else if (strcmp(request->operation, "DELETE") == 0)
        {
            if ((files[file].read_counter + files[file].write_counter) == 0)
            {
                current = (int)(now - start_time);
                printf("\033[1;35mLAZY has taken up the request of User %d at %d seconds\033[0m\n", request->user_id, current);
                files[file].exist = false;
                sleep(d);
                time(&now);
                current = (int)(now - start_time);
                printf("\033[1;32mThe request for User %d was completed at %d seconds\033[0m\n", request->user_id, current);
                free(request);
                return NULL;
            }
        }
        else
        {
            printf("Invalid command made by User %d\n", request->user_id);
            free(request);
            return NULL;
        }
        sleep(1);
    }
}

bool is_integer(const char *str) {
    char *endptr;
    long val = strtol(str, &endptr, 10);
    if (str == endptr) {
        return false;
    }
    if (*endptr != '\0') {
        return false;
    }
    return true;
}

int main()
{
    user *requests = NULL;
    int count = 0;
    int request_capacity = 10;
    requests = (user *)malloc(request_capacity * sizeof(user));
    if (requests == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }
    scanf("%d", &r);           // read time
    scanf("%d", &w);           // write time
    scanf("%d", &d);           // delete time
    scanf("%d", &num_files);   // number of files
    scanf("%d", &concurrency); // concurrency limit on file
    scanf("%d", &tolerance);   // tolerance
    // printf("%d %d %d %d %d %d\n",r,w,d,n,c,t);
    files = (File *)malloc((num_files + 1) * sizeof(File));
    files[0].exist = false;
    for (int i = 1; i <= num_files; i++)
    {
        sem_init(&files[i].read_count, 0, concurrency);
        sem_init(&files[i].write_count, 0, 1);
        files[i].read_counter = 0;
        files[i].write_counter = 0;
        files[i].exist = true;
    }
    while (1)
    {
        char operation[10];
        int user_id, file, arrival_time;
        scanf("%s", operation) != 1;
        if (strcmp(operation, "STOP") == 0)
        {
            break;
        }
        else if (!is_integer(operation))
        {
            continue;
        }
        user_id = atoi(operation);
        scanf("%d %s %d", &file, operation, &arrival_time);
        if (count >= request_capacity)
        {
            request_capacity *= 2;
            requests = (user *)realloc(requests, request_capacity * sizeof(user));
            if (requests == NULL)
            {
                printf("Memory reallocation failed!\n");
                return 1;
            }
        }
        requests[count].user_id = user_id;
        requests[count].file = file;
        strcpy(requests[count].operation, operation);
        requests[count].arrival_time = arrival_time;
        count++;
    }

    time(&start_time);
    printf("LAZY has woken up!\n");
    pthread_t threads[count];
    for (int i = 0; i < count; i++)
    {
        user *request = malloc(sizeof(user));
        *request = requests[i];
        pthread_create(&threads[i], NULL, handle_request, (void *)request);
    }

    for (int i = 0; i < count; i++)
    {
        pthread_join(threads[i], NULL);
    }
    printf("LAZY has no more pending requests and is going back to sleep!\n");
    free(requests);
    return 0;
}
