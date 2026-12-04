
#include <stdio.h>

struct process
{
    int all[6], max[6], need[6], finished, request[6];
} p[10];

int avail[6], sseq[10], ss = 0;
int n, pid, nor, work[6];

int safeseq(void);

int main()
{
    int ch, i, j, ch1;
    int violationcheck = 0, waitcheck = 0;

    do
    {
        printf("\n1.Input\n2.New Request\n3.Safe State or Not");
        printf("\n4.Print\n5.Exit\nEnter your choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                printf("\nEnter the number of processes: ");
                scanf("%d", &n);

                printf("\nEnter the number of resources: ");
                scanf("%d", &nor);

                printf("\nEnter the available resources:\n");

                for(j = 0; j < nor; j++)
                {
                    printf("For Resource Type %d: ", j);
                    scanf("%d", &avail[j]);
                }

                for(i = 0; i < n; i++)
                {
                    p[i].finished = 0;

                    for(j = 0; j < nor; j++)
                    {
                        p[i].max[j] = 0;
                        p[i].all[j] = 0;
                        p[i].need[j] = 0;
                        p[i].request[j] = 0;
                    }
                }

                for(i = 0; i < n; i++)
                {
                    printf("\nEnter Max and Allocated Resources for P%d:\n", i);

                    for(j = 0; j < nor; j++)
                    {
                        printf("Enter the Max of Resource %d: ", j);
                        scanf("%d", &p[i].max[j]);

                        printf("Allocation of Resource %d: ", j);
                        scanf("%d", &p[i].all[j]);

                        if(p[i].all[j] > p[i].max[j])
                        {
                            printf("Allocation should be less than or equal to Max\n");
                            j--;
                        }
                        else
                        {
                            p[i].need[j] = p[i].max[j] - p[i].all[j];
                        }
                    }
                }
                break;

            case 2:
                violationcheck = 0;
                waitcheck = 0;

                printf("\nRequesting Process ID: ");
                scanf("%d", &pid);

                if(pid < 0 || pid >= n)
                {
                    printf("\nInvalid Process ID\n");
                    break;
                }

                for(j = 0; j < nor; j++)
                {
                    printf("\nNumber of Request for Resource %d: ", j);
                    scanf("%d", &p[pid].request[j]);

                    if(p[pid].request[j] > p[pid].need[j] ||
                       p[pid].request[j] < 0)
                        violationcheck = 1;

                    if(p[pid].request[j] > avail[j])
                        waitcheck = 1;
                }

                if(violationcheck == 1)
                {
                    printf("\nThe Process Exceeds its Max needs: Terminated\n");
                }
                else if(waitcheck == 1)
                {
                    printf("\nLack of Resources: Process State - Wait\n");
                }
                else
                {
                    for(j = 0; j < nor; j++)
                    {
                        avail[j] -= p[pid].request[j];
                        p[pid].all[j] += p[pid].request[j];
                        p[pid].need[j] -= p[pid].request[j];
                    }

                    ch1 = safeseq();

                    if(ch1 == 0)
                    {
                        for(j = 0; j < nor; j++)
                        {
                            avail[j] += p[pid].request[j];
                            p[pid].all[j] -= p[pid].request[j];
                            p[pid].need[j] += p[pid].request[j];
                        }

                        printf("\nRequest cannot be granted. System is unsafe.\n");
                    }
                    else
                    {
                        printf("\nRequest committed.\n");
                    }
                }
                break;

            case 3:
                if(safeseq() == 1)
                    printf("\nThe System is in Safe State\n");
                else
                    printf("\nThe System is not in Safe State\n");
                break;

            case 4:
                printf("\nNumber of Processes: %d\n", n);
                printf("\nNumber of Resources: %d\n", nor);

                printf("\nPid\tMax\t\tAllocated\tNeed\n");

                for(i = 0; i < n; i++)
                {
                    printf("P%d\t", i);

                    for(j = 0; j < nor; j++)
                        printf("%d ", p[i].max[j]);

                    printf("\t\t");

                    for(j = 0; j < nor; j++)
                        printf("%d ", p[i].all[j]);

                    printf("\t\t");

                    for(j = 0; j < nor; j++)
                        printf("%d ", p[i].need[j]);

                    printf("\n");
                }

                printf("\nAvailable:\n");

                for(i = 0; i < nor; i++)
                    printf("%d ", avail[i]);

                printf("\n");
                break;

            case 5:
                printf("\nExiting...\n");
                break;

            default:
                printf("\nInvalid Choice\n");
        }

    } while(ch != 5);

    return 0;
}

int safeseq(void)
{
    int tj, tk, i, j, k;

    ss = 0;

    for(j = 0; j < nor; j++)
        work[j] = avail[j];

    for(j = 0; j < n; j++)
        p[j].finished = 0;

    for(tk = 0; tk < n; tk++)
    {
        for(j = 0; j < n; j++)
        {
            if(p[j].finished == 0)
            {
                int check1 = 0;

                for(k = 0; k < nor; k++)
                {
                    if(p[j].need[k] <= work[k])
                        check1++;
                }

                if(check1 == nor)
                {
                    for(k = 0; k < nor; k++)
                        work[k] += p[j].all[k];

                    p[j].finished = 1;
                    sseq[ss] = j;
                    ss++;
                }
            }
        }
    }

    for(i = 0; i < n; i++)
    {
        if(p[i].finished == 0)
        {
            printf("\nThe System is not in Safe State\n");
            return 0;
        }
    }

    printf("\nSafe Sequence: ");

    for(tj = 0; tj < n; tj++)
        printf("P%d ", sseq[tj]);

    printf("\n");

    return 1;
}
