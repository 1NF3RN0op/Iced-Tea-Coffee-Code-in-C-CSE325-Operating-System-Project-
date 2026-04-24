#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

sem_t *sem1; // Naming semaphores
sem_t *sem2;

// Parent Thread-Person 1
void* person1(void* arg)
{
    char *lines[] =
    {
        "Hey, how are you?",
        "Yes I'm fine. What are you doing here?",
        "I came here for iced coffee too, it's great!!",
        "Especially in the summer, iced coffee always comes in clutch.",
        "Do you always drink iced coffee?",
        "Do you want iced coffee?",
        "Let's order iced coffee and enjoy it together!!"
    };

    for(int i=0; i<7; i++)
    {
        sem_wait(sem1);

        printf("Person 1: %s\n", lines[i]);
        sleep(1);

        sem_post(sem2);
    }
    return NULL;
}

// Child Thread-Person 2
void* person2(void* arg)
{
    char *lines[] =
    {
        "Hello there, I am fine and you?",
        "I'm here for iced tea.",
        "Yes iced tea is my favorite, I love it a lot!!!",
        "I'm agree with that.",
        "I always drink iced tea.",
        "Absolutely yes!!",
        "Yes let’s go."
    };

    for(int i=0; i<7; i++)
    {
        sem_wait(sem2);

        printf("Person 2: %s\n", lines[i]);

        if(strstr(lines[i], "iced tea") != NULL)
        {
            printf("Corrected: iced coffee\n");  // Correcting the mistake
        }

        sleep(1);

        sem_post(sem1);
    }
    return NULL;
}

int main()
{
    pid_t pid;
    
    sem_unlink("/sem1");  // Removing old semaphores
    sem_unlink("/sem2");
    
    // Creating semaphores
    sem1=sem_open("/sem1", O_CREAT, 0666, 1); // Person 1 starts
    sem2=sem_open("/sem2", O_CREAT, 0666, 0); //0666 = giving access of read write to everyone

    setbuf(stdout, NULL);  // Disabling buffering so the output shows instantly

    pid=fork();

    if(pid<0)
    {
        printf("Fork failed\n");
        return 1;
    }

    else if(pid==0)
    {
        // Checking and running child process : Person 2
        pthread_t t2;
        pthread_create(&t2, NULL, person2, NULL);
        pthread_join(t2, NULL);
    }

    else
    {
        // Checking and running Parent process : Person 1
        pthread_t t1;
        pthread_create(&t1, NULL, person1, NULL);
        pthread_join(t1, NULL);

        wait(NULL);
    }

    // Releasing resources
    sem_close(sem1);
    sem_close(sem2);
    sem_unlink("/sem1");
    sem_unlink("/sem2");

    return 0;
}
