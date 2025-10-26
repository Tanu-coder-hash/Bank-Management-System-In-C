#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct Account
{
    int accno;
    char name[50];
    float balance;
} acc;

void create_acc();
void view_acc();
void deposit_money();
void withdraw_money();
void display();

int main()
{
    int choice;
    while(1)
    {
        printf("\n====BANK MANAGEMENT SYSTEM===\n");
        printf("1.Create Account\n");
        printf("2.View Account\n");
        printf("3.Deposit money\n");
        printf("4.Withdraw money\n");
        printf("5.Display all the accounts\n");
        printf("6.Exit\n");
        printf("Enter the choice=");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                create_acc();
                break;
            case 2:
                view_acc();
                break;
            case 3:
                deposit_money();
                break;
            case 4:
                withdraw_money();
                break;
            case 5:
                display();
                break;
            case 6:
                printf("Exiting\n");
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}

void create_acc()
{
    FILE *fp=fopen("accounts.txt","a");
    acc a;
    printf("Enter the account number=");
    scanf("%d",&a.accno);

    while(getchar() != '\n'); // clear input buffer

    printf("Enter Name: ");
    fgets(a.name, sizeof(a.name), stdin);
    a.name[strcspn(a.name, "\n")] = 0; // remove trailing newline

    // replace spaces with underscores to store in file
    for(int i=0; a.name[i]; i++){
        if(a.name[i]==' ') a.name[i]='_';
    }

    printf("Enter the Initial balance=");
    scanf("%f",&a.balance);

    fprintf(fp,"%d %s %.2f\n",a.accno,a.name,a.balance);
    fclose(fp);
    printf("Account created successfully\n");
}

void view_acc()
{
    FILE *fp=fopen("accounts.txt","r");
    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    acc a;
    int num, found=0;
    char line[100];

    printf("Enter the account number to view=");
    scanf("%d",&num);

    while(fgets(line, sizeof(line), fp))
    {
        if(sscanf(line, "%d %s %f", &a.accno, a.name, &a.balance) == 3)
        {
            if(a.accno==num)
            {
                // convert underscores back to spaces
                for(int i=0; a.name[i]; i++){
                    if(a.name[i]=='_') a.name[i]=' ';
                }
                printf("\nAccount no:%d\nName:%s\nBalance:%.2f\n",a.accno,a.name,a.balance);
                found=1;
                break;
            }
        }
    }

    if(!found)
        printf("Account not found\n");

    fclose(fp);
}

void deposit_money()
{
    FILE *fp=fopen("accounts.txt","r");
    FILE *temp=fopen("temp.txt","w");
    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    acc a;
    int num, found=0;
    float amt;
    char line[100];

    printf("Enter the account number=");
    scanf("%d",&num);
    printf("Enter the amount to deposit=");
    scanf("%f",&amt);

    while(fgets(line, sizeof(line), fp))
    {
        if(sscanf(line, "%d %s %f", &a.accno, a.name, &a.balance) == 3)
        {
            if(a.accno==num)
            {
                a.balance += amt;
                found=1;
            }
            fprintf(temp,"%d %s %.2f\n",a.accno,a.name,a.balance);
        }
    }

    fclose(fp);
    fclose(temp);
    remove("accounts.txt");
    rename("temp.txt","accounts.txt");

    if(found)
        printf("Amount Deposited successfully\n");
    else
        printf("Account not found\n");
}

void withdraw_money()
{
    FILE *fp=fopen("accounts.txt","r");
    FILE *temp=fopen("temp.txt","w");
    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    acc a;
    int num, found=0;
    float amt;
    char line[100];

    printf("Enter the account number=");
    scanf("%d",&num);
    printf("Enter the amount to be withdrawed=");
    scanf("%f",&amt);

    while(fgets(line, sizeof(line), fp))
    {
        if(sscanf(line, "%d %s %f", &a.accno, a.name, &a.balance) == 3)
        {
            if(a.accno==num)
            {
                if(a.balance>=amt)
                {
                    a.balance-=amt;
                    printf("Amount withdrawed successfully\n");
                }
                else
                {
                    printf("Insufficient balance\n");
                }
                found=1;
            }
            fprintf(temp,"%d %s %.2f\n",a.accno,a.name,a.balance);
        }
    }

    fclose(fp);
    fclose(temp);
    remove("accounts.txt");
    rename("temp.txt","accounts.txt");

    if(!found)
        printf("Account not found\n");
}

void display()
{
    FILE *fp=fopen("accounts.txt","r");
    if(fp == NULL)
    {
        printf("No accounts found!\n");
        return;
    }

    acc a;
    char line[100];
    printf("\nAccount list\n");
    printf("Accno\tName\tBalance\n");

    while(fgets(line, sizeof(line), fp))
    {
        if(sscanf(line, "%d %s %f", &a.accno, a.name, &a.balance) == 3)
        {
            // convert underscores back to spaces
            for(int i=0; a.name[i]; i++){
                if(a.name[i]=='_') a.name[i]=' ';
            }
            printf("%d\t%s\t%.2f\n",a.accno,a.name,a.balance);
        }
    }

    fclose(fp);
}
