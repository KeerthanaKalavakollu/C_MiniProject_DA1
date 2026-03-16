#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_SEATS 50

struct Show
{
    int showID;
    char movieName[50];
    int price;
};

struct Booking
{
    int bookingID;
    char customerName[50];
    int showID;
    int seats[10];
    int seatCount;
    int totalAmount;
};

struct Show shows[3] = {
    {1,"Avengers",150},
    {2,"Interstellar",200},
    {3,"SpiderMan",180}
};

int seatStatus[TOTAL_SEATS+1] = {0};
int bookingCounter = 1000;

void displayShows()
{
    printf("\nAvailable Shows:\n");
    for(int i=0;i<3;i++)
    {
        printf("%d. %s (Rs.%d)\n",shows[i].showID,shows[i].movieName,shows[i].price);
    }
}

void displaySeats()
{
    printf("\nSeat Layout (X = Booked)\n");

    for(int i=1;i<=TOTAL_SEATS;i++)
    {
        if(seatStatus[i]==0)
            printf("%2d ",i);
        else
            printf(" X ");

        if(i%10==0)
            printf("\n");
    }
}

void saveBooking(struct Booking b)
{
    FILE *fp;

    fp=fopen("bookings.dat","ab");

    if(fp==NULL)
    {
        printf("File error\n");
        return;
    }

    fwrite(&b,sizeof(b),1,fp);

    fclose(fp);
}

void bookTicket()
{
    struct Booking b;

    int showChoice;
    int seat;

    displayShows();

    printf("\nEnter Show ID: ");
    scanf("%d",&showChoice);

    if(showChoice<1 || showChoice>3)
    {
        printf("Invalid show selection\n");
        return;
    }

    printf("Enter Customer Name: ");
    scanf("%s",b.customerName);

    displaySeats();

    printf("How many seats to book (max 10): ");
    scanf("%d",&b.seatCount);

    if(b.seatCount<=0 || b.seatCount>10)
    {
        printf("Invalid seat count\n");
        return;
    }

    for(int i=0;i<b.seatCount;i++)
    {
        printf("Enter seat number %d: ",i+1);
        scanf("%d",&seat);

        if(seat<1 || seat>50)
        {
            printf("Invalid seat number\n");
            i--;
            continue;
        }

        if(seatStatus[seat]==1)
        {
            printf("Seat already booked\n");
            i--;
            continue;
        }

        seatStatus[seat]=1;
        b.seats[i]=seat;
    }

    b.showID=showChoice;

    b.totalAmount = shows[showChoice-1].price * b.seatCount;

    b.bookingID = bookingCounter++;

    saveBooking(b);

    printf("\n----- BOOKING RECEIPT -----\n");
    printf("Booking ID: %d\n",b.bookingID);
    printf("Customer: %s\n",b.customerName);
    printf("Movie: %s\n",shows[showChoice-1].movieName);

    printf("Seats: ");
    for(int i=0;i<b.seatCount;i++)
        printf("%d ",b.seats[i]);

    printf("\nTotal Amount: Rs.%d\n",b.totalAmount);
}

void viewBooking()
{
    FILE *fp;
    struct Booking b;

    int id;
    int found=0;

    printf("Enter Booking ID: ");
    scanf("%d",&id);

    fp=fopen("bookings.dat","rb");

    if(fp==NULL)
    {
        printf("No bookings found\n");
        return;
    }

    while(fread(&b,sizeof(b),1,fp))
    {
        if(b.bookingID==id)
        {
            printf("\nBooking Found\n");

            printf("Customer: %s\n",b.customerName);
            printf("Show ID: %d\n",b.showID);

            printf("Seats: ");
            for(int i=0;i<b.seatCount;i++)
                printf("%d ",b.seats[i]);

            printf("\nTotal Amount: Rs.%d\n",b.totalAmount);

            found=1;
            break;
        }
    }

    if(!found)
        printf("Booking not found\n");

    fclose(fp);
}

void occupancyReport()
{
    int booked=0;

    for(int i=1;i<=TOTAL_SEATS;i++)
    {
        if(seatStatus[i]==1)
            booked++;
    }

    int available = TOTAL_SEATS - booked;

    float occupancy = ((float)booked / TOTAL_SEATS)*100;

    printf("\n---- OCCUPANCY REPORT ----\n");
    printf("Total Seats: %d\n",TOTAL_SEATS);
    printf("Booked Seats: %d\n",booked);
    printf("Available Seats: %d\n",available);
    printf("Occupancy: %.2f%%\n",occupancy);
}

int main()
{
    int choice;

    while(1)
    {
        printf("\n---- MOVIE TICKET BOOKING SYSTEM ----\n");
        printf("1. Display Shows\n");
        printf("2. Book Ticket\n");
        printf("3. View Booking\n");
        printf("4. Occupancy Report\n");
        printf("5. Exit\n");

        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                displayShows();
                break;

            case 2:
                bookTicket();
                break;

            case 3:
                viewBooking();
                break;

            case 4:
                occupancyReport();
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}