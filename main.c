#include<stdio.h>
struct Student
{
    int roll;
    char name[50];
    int age;
    char course[30];
};
int main(){
    struct Student s[80];
    int count=0;
    int choice;
    int i;
    FILE *fp;
    fp = fopen("student.txt","r");
    if(fp != NULL)
    {
        while(count<80 &&
        fscanf(fp,"%d %49s %d %29s",
        &s[count].roll,
        s[count].name,
        &s[count].age,
        s[count].course)==4)
        {
            count++;
        }
        fclose(fp);
    }

    do
    {
    printf("\n====== STUDENT MANAGEMENT SYSTEM =======\n");
        printf("\n1. Add Student\n");
        printf("\n2. View Student\n");
        printf("\n3. Search Student\n");
        printf("\n4. Update Student\n");
        printf("\n5. Delete Student\n");
        printf("\n6. Exit\n");

        printf("\n\nEnter your choice:");
        scanf("%d",&choice);

        switch(choice)
        {
           case 1:
           if(count<80)
           {
            printf("\nEnter Roll Number:");
            scanf("%d",&s[count].roll);

            printf("\nEnter Name:");
            scanf("%49s",s[count].name);

            printf("\nEnter Age:");
            scanf("%d",&s[count].age);

            printf("Enter Course:");
            scanf("%29s",s[count].course);

            fp=fopen("student.txt","a");
            if(fp == NULL)
            {
                printf("\nFile Cannot Be Opened!");
                break;
            }
            fprintf(fp,"%d %s %d %s\n",
            s[count].roll,
            s[count].name,
            s[count].age,
            s[count].course);
            fflush(fp);
            fclose(fp);

            count++;

            printf("\nStudent Added Successfully!");
           }
           else{
            printf("\nStudent limit Reached!");
           }
           break;

           case 2:
                printf("\n=====STUDENT RECORDS =====\n");
                if(count == 0)
                {
                    printf("\nNo Student Records Found!");
                }
                for(i=0; i<count; i++){
                    printf("\nRoll Number:%d",s[i].roll);
                    printf("\nName:%s",s[i].name);
                    printf("\nAge:%d",s[i].age);
                    printf("\nCourse:%s\n",s[i].course);
                }
                break;
                
                case 3:
                {
                int searchRoll, found=0;
                printf("\nEnter Roll Number To Search:");
                scanf("%d",&searchRoll);                
                  
                for(i=0; i<count; i++)
                {
                    if(s[i].roll == searchRoll)
                    {
                        printf("\nStudent Found!");
                        printf("\nRoll Number:%d",s[i].roll);
                        printf("\nName:%s",s[i].name);
                        printf("\nAge:%d",s[i].age);
                        printf("\nCourse:%s\n",s[i].course);
                        found = 1;
                        break;
                    }
                }
                if(found == 0)
                {
                    printf("\nStudent Not Found!");
                }
                break;
            }
              case 4:
              {
                int updateRoll, found=0;
                printf("\nEnter Roll Number To Update: ");
                scanf("%d",&updateRoll);

                for(i=0; i<count; i++)
                {
                    if(s[i].roll == updateRoll)
                    {
                        printf("\nStudent Found!");

                        printf("\nEnter New Name:");
                        scanf("%49s",s[i].name);

                        printf("\nEnter New Age:");
                        scanf("%d",&s[i].age);

                        printf("\nEnter New Course:");
                        scanf("%29s",s[i].course);

                        printf("\nStudent Updated Successfully!");

                        found = 1;
                        fp = fopen("student.txt","w");
                        if(fp!=NULL)
                        {
                            int k;
                            for(k=0; k<count; k++)
                            {
                                fprintf(fp,"%d %s %d %s\n",
                                s[k].roll,
                                s[k].name,
                                s[k].age,
                                s[k].course);
                            }
                            fclose(fp);
                        }
                        else{
                            printf("\nFile Cannot Be Opened!");
                        }

                        break;
                    }
                }
              }
              break;

              case 5:
              {
                int deletRoll,found =0;
                 printf("\nEnter Roll Number To Delete: ");
                 scanf("%d",&deletRoll);

                 for(i=0; i<count; i++)
                 {
                    if(s[i].roll == deletRoll)
                    {
                        for(int j=i; j<count-1; j++)
                        {
                           s[j]=s[j+1];
                        }
                        count--;
                        fp =fopen("student.txt","w");
                        if(fp !=NULL)
                        {
                            int k;
                           for(k=0; k<count; k++)
                           {
                            fprintf(fp,"%d %s %d %s\n",
                            s[k].roll,
                            s[k].name,
                            s[k].age,
                            s[k].course);
                           }
                           fclose(fp);
                        }
                        else{
                            printf("\nFile Cannot Be Opened!");
                        }
                        printf("\nStudent deleted Successfully!");
                        found=1;
                        break;
                    }
                 }
                 if(found == 0)
                 {
                    printf("\nStudent Not Found!");
                 }
              break;
            }
            
            case 6:
                printf("\nThank You!\n");
                break;
            default:
                printf("\nInvalid Choice!\n");
                break;
            }//switch band
        }while(choice!=6);

      return 0;
    }