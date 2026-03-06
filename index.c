#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define FILENAME "bill_records.txt"
#define MAX_RECORDS 100
#define NAME_LEN 50

typedef struct{
int day;
int month;
int year;
}Date;

typedef struct{

int customer_id;
char name[NAME_LEN];
int units;

float subtotal;
float surcharge;
float penalty;
float total;

int payment_status;

Date bill_date;
Date due_date;

}Bill;

Bill records[MAX_RECORDS];
int record_count=0;


/* FUNCTIONS */

void menu(int role);
void addBill();
void calculateBill(Bill *b);
void showCalculation(Bill b);
void displayBill(Bill b);
void saveFile(Bill b);
void loadFile();
void viewBills();
void searchCustomer();
void monthComparison();
void barChart();


void clearBuffer()
{
int c;
while((c=getchar())!='\n' && c!=EOF);
}


int validateName(char *name)
{
int i;

for(i=0;name[i]!='\0';i++)
if(!isalpha(name[i]) && name[i]!=' ')
return 0;

return 1;
}


/* MAIN */

int main()
{

int choice;
int role;

loadFile();

while(1)
{

printf("\n========== MAIN MENU ==========");
printf("\n1.Admin");
printf("\n2.Customer");
printf("\n3.Exit");
printf("\nEnter Choice: ");
scanf("%d",&role);

if(role==3)
{
printf("\nThank You For Using System\n");
break;
}

do{

menu(role);

if(role==1)
printf("\n5.Go To Main Menu");

if(role==2)
printf("\n6.Go To Main Menu");

printf("\nEnter Choice: ");
scanf("%d",&choice);


if(role==1)   // USER
{

switch(choice)
{

case 1: addBill(); break;

case 2: viewBills(); break;

case 3: searchCustomer(); break;

case 4:
printf("\nThank You For Using System\n");
exit(0);

case 5:
break;

default:
printf("\nInvalid Choice\n");

}

}

else if(role==2)   // CUSTOMER
{

switch(choice)
{

case 1: viewBills(); break;

case 2: searchCustomer(); break;

case 3: monthComparison(); break;

case 4: barChart(); break;

case 5:
printf("\nThank You For Using System\n");
exit(0);

case 6:
break;

default:
printf("\nInvalid Choice\n");

}

}

}while((role==1 && choice!=5) || (role==2 && choice!=6));

}

return 0;
}



/* MENU */

void menu(int role)
{

printf("\n=========== ELECTRICITY BILL SYSTEM ===========");

if(role==1)
{

printf("\n1.Add New Bill");
printf("\n2.View All Bills");
printf("\n3.Search Customer by ID");
printf("\n4.Exit");

}

else if(role==2)
{

printf("\n1.View All Bills");
printf("\n2.Search Customer by ID");
printf("\n3.Month Wise Comparison");
printf("\n4.Units Bar Chart");
printf("\n5.Exit");

}

}



/* ADD BILL */

void addBill()
{

Bill b;

printf("\nCustomer ID: ");
scanf("%d",&b.customer_id);

clearBuffer();

printf("Customer Name: ");
fgets(b.name,50,stdin);

b.name[strcspn(b.name,"\n")]=0;

if(!validateName(b.name))
{
printf("Invalid Name\n");
return;
}

printf("Units Consumed: ");
scanf("%d",&b.units);

printf("Bill Date (dd mm yyyy): ");
scanf("%d%d%d",
&b.bill_date.day,
&b.bill_date.month,
&b.bill_date.year);

printf("Due Date (dd mm yyyy): ");
scanf("%d%d%d",
&b.due_date.day,
&b.due_date.month,
&b.due_date.year);

printf("Payment Done? (1 Yes / 0 No): ");
scanf("%d",&b.payment_status);

calculateBill(&b);

showCalculation(b);

displayBill(b);

records[record_count++]=b;

saveFile(b);

}



/* BILL CALCULATION */

void calculateBill(Bill *b)
{

int u=b->units;

float subtotal=0;

if(u<=100)
subtotal=u*1.5;

else if(u<=200)
subtotal=100*1.5+(u-100)*2;

else if(u<=300)
subtotal=100*1.5+100*2+(u-200)*3;

else
subtotal=100*1.5+100*2+100*3+(u-300)*4;

b->subtotal=subtotal;

b->surcharge=(subtotal>400)?subtotal*0.1:0;

b->penalty=(b->payment_status==0)?50:0;

b->total=subtotal+b->surcharge+b->penalty;

}



/* SHOW SLAB CALCULATION */

void showCalculation(Bill b)
{

int u=b.units;

printf("\n====== BILL CALCULATION ======\n");

if(u<=100)
printf("%d *1.5 = %.2f\n",u,u*1.5);

else if(u<=200)
{

printf("100*1.5=150\n");
printf("%d*2=%.2f\n",u-100,(u-100)*2);

}

else if(u<=300)
{

printf("100*1.5=150\n");
printf("100*2=200\n");
printf("%d*3=%.2f\n",u-200,(u-200)*3);

}

else
{

printf("100*1.5=150\n");
printf("100*2=200\n");
printf("100*3=300\n");
printf("%d*4=%.2f\n",u-300,(u-300)*4);

}

printf("Subtotal=%.2f\n",b.subtotal);
printf("Surcharge=%.2f\n",b.surcharge);
printf("Penalty=%.2f\n",b.penalty);
printf("Total=%.2f\n",b.total);

}



/* DISPLAY BILL */

void displayBill(Bill b)
{

printf("\n=========== ELECTRICITY BILL ===========");

printf("\nCustomer ID : %d",b.customer_id);
printf("\nName        : %s",b.name);
printf("\nUnits       : %d",b.units);

printf("\nBill Date   : %02d/%02d/%d",
b.bill_date.day,
b.bill_date.month,
b.bill_date.year);

printf("\nDue Date    : %02d/%02d/%d",
b.due_date.day,
b.due_date.month,
b.due_date.year);

printf("\nSubtotal    : %.2f",b.subtotal);
printf("\nSurcharge   : %.2f",b.surcharge);
printf("\nPenalty     : %.2f",b.penalty);
printf("\nTotal Bill  : %.2f",b.total);

if(b.payment_status)
printf("\nStatus      : PAID");
else
printf("\nStatus      : PENDING");

printf("\n========================================\n");

}



/* SAVE FILE */

void saveFile(Bill b)
{

FILE *fp;

fp=fopen(FILENAME,"a");

if(fp==NULL)
return;

fprintf(fp,"%d %s %d %f %f %f %f %d %d %d %d %d %d %d\n",

b.customer_id,
b.name,
b.units,
b.subtotal,
b.surcharge,
b.penalty,
b.total,
b.payment_status,
b.bill_date.day,
b.bill_date.month,
b.bill_date.year,
b.due_date.day,
b.due_date.month,
b.due_date.year);

fclose(fp);

}



/* LOAD FILE */

void loadFile()
{

FILE *fp;
Bill b;

fp=fopen(FILENAME,"r");

if(fp==NULL)
return;

while(fscanf(fp,"%d %s %d %f %f %f %f %d %d %d %d %d %d %d",

&b.customer_id,
b.name,
&b.units,
&b.subtotal,
&b.surcharge,
&b.penalty,
&b.total,
&b.payment_status,
&b.bill_date.day,
&b.bill_date.month,
&b.bill_date.year,
&b.due_date.day,
&b.due_date.month,
&b.due_date.year)!=EOF)

{
records[record_count++]=b;
}

fclose(fp);

}



/* VIEW ALL BILLS */

void viewBills()
{

int i;

for(i=0;i<record_count;i++)
displayBill(records[i]);

}



/* SEARCH CUSTOMER */

void searchCustomer()
{

int id,i,found=0;

printf("\nEnter Customer ID: ");
scanf("%d",&id);

for(i=0;i<record_count;i++)
{

if(records[i].customer_id==id)
{

displayBill(records[i]);
found=1;

}

}

if(!found)
printf("\nCustomer Not Found\n");

}



/* MONTH COMPARISON */

void monthComparison()
{

int id,i,j,found=0;

printf("\nEnter Customer ID:");
scanf("%d",&id);

printf("\n====== MONTH WISE COMPARISON ======\n");

for(i=0;i<record_count;i++)
{

if(records[i].customer_id==id)
{

printf("\nMonth %d Units %d : ",
records[i].bill_date.month,
records[i].units);

for(j=0;j<records[i].units/10;j++)
printf("*");

found=1;

}

}

if(!found)
printf("\nNo Data Found");

printf("\n====================================\n");

}



/* BAR CHART */

void barChart()
{

int i,j;

printf("\n====== UNITS BAR CHART ======\n");

for(i=0;i<record_count;i++)
{

printf("ID %d : ",records[i].customer_id);

for(j=0;j<records[i].units/10;j++)
printf("*");

printf("\n");

}

}
