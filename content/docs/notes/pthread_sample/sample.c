#define _GNU_SOURCE
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <err.h>
#include <errno.h>
#include <unistd.h>
#include <semaphore.h>
#include <time.h>

#define errc(eval, code, fmt, ...) do {		\
	errno = (code);				\
	err(eval, fmt, ##__VA_ARGS__);		\
} while (0)

struct thread_info {
	pthread_t tid;  // parent use only
	pthread_attr_t attr;
	void *(*func)(void *);
	int id;
	int num_threads;
	pid_t os_tid;   // initialized by thread
	sem_t ready;    // notify thread initialization complete
};

#define NUM_THREADS 3

static pthread_mutex_t mut = PTHREAD_MUTEX_INITIALIZER;

static void *thread_func(void *arg)
{
	struct thread_info *info = (struct thread_info *)arg;
	int id = info->id;

	/* setup */
	info->os_tid = gettid();
	sem_post(&info->ready);
	printf("thread %d: start as TID %d\n", id, info->os_tid);

	/* do work based on id */
	pthread_mutex_lock(&mut);
	printf("thread %d: locked\n", id);
	switch (id) {
	case 0:
		sleep(3);
		break;
	default:
		break;
	}
	pthread_mutex_unlock(&mut);
	printf("thread %d: unlocked\n", id);

	printf("thread %d: end\n", id);
	return NULL;
}

int main(void)
{
	struct thread_info *tinfo;
	int s;
	void *res;
	struct timespec start_time, end_time;
	double elapsed_time;

	/* setup */
	if (setvbuf(stdout, NULL, _IOLBF, 0))
		err(EXIT_FAILURE, "setvbuf");
	tinfo = calloc(NUM_THREADS, sizeof(*tinfo));
	if (!tinfo)
		err(EXIT_FAILURE, "calloc");
	for (int i = 0; i < NUM_THREADS; i++) {
		tinfo[i].func = thread_func;
		if (s = pthread_attr_init(&tinfo[i].attr))
			errc(EXIT_FAILURE, s, "pthread_attr_init");
		tinfo[i].id = i;
		tinfo[i].num_threads = NUM_THREADS;
		if (sem_init(&tinfo[i].ready, 0, 0) == -1)
			err(EXIT_FAILURE, "sem_init");
	}
	printf("main: start as TID %d\n", gettid());

	if (clock_gettime(CLOCK_MONOTONIC, &start_time) == -1)
		err(EXIT_FAILURE, "clock_gettime");

	/* create and join */
	for (int i = 0; i < NUM_THREADS; i++) {
		if (s = pthread_create(&tinfo[i].tid, &tinfo[i].attr,
				       tinfo[i].func, &tinfo[i]))
			errc(EXIT_FAILURE, s, "pthread_create");
	}
	printf("main: pthread_create OK\n");

	for (int i = 0; i < NUM_THREADS; i++) {
		if (sem_wait(&tinfo[i].ready) == -1)
			err(EXIT_FAILURE, "sem_wait");
	}
	printf("main: sem_wait OK\n");

	for (int i = 0; i < NUM_THREADS; i++) {
		if (s = pthread_join(tinfo[i].tid, &res))
			errc(EXIT_FAILURE, s, "pthread_join");
	}
	printf("main: pthread_join OK\n");

	if (clock_gettime(CLOCK_MONOTONIC, &end_time) == -1)
		err(EXIT_FAILURE, "clock_gettime");
	elapsed_time = (end_time.tv_sec - start_time.tv_sec)
		       + (end_time.tv_nsec - start_time.tv_nsec) / 1e9;
	printf("main: took %.6f sec\n", elapsed_time);

	return EXIT_SUCCESS;
}
