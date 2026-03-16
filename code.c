#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERVICES 10
#define TAX_RATE 0.18
#define MAX_SUBSERVICES 10
#define MAX_CATEGORIES 10

// Structures

typedef struct {
    char name[50];
    float price;
} SubService;

typedef struct {
    char categoryName[50];
    SubService subServices[MAX_SUBSERVICES];
    int subServiceCount;
} ServiceCategory;

typedef struct {
    char name[50];
    int age;
    char gender;
    char contact[15];
    char appointmentDate[11];
    char appointmentTime[6];
    int selectedCategoryIndex[MAX_SERVICES];
    int selectedSubServiceIndex[MAX_SERVICES];
    int serviceCount;
    char paymentMode[20];
    float totalAmount;
    float tax;
    float finalAmount;
} Booking;

// Female Services
ServiceCategory femaleServices[] = {
    {"Hairservices", {{"HairCut",500.0},{"HairColouring",600.0},{"Hairstyling",500.0},{"Hairtreatments",1000.0},{"HairExtensions",600.0}}, 5},
    {"Skin and Facial treatments", {{"Cleansing Facial",700.0},{"Anti-aging facials",800.0},{"Skin brightening treatments",600.0},{"Laser skin treatments",600.0}}, 4},
    {"Makeup Services", {{"Daily MakeUp",300.0},{"Party or Evening Makeup",1000.0},{"Bridalmakeup",20000.0}}, 3},
    {"Hair Removal", {{"Waxing",1500.0},{"Threading",100.0},{"Laser Hair removal",15000.0}}, 3},
    {"Nail Care", {{"Manicure and Pedicures",1000.0},{"NailArt",1500.0}}, 2},
    {"BodyCare", {{"Body scrubs and polishing",2000.0},{"Body wraps",2500.0},{"Tanning or de-tanning treatments",2000.0}}, 3}
};

// Male Services
ServiceCategory maleServices[] = {
    {"Hairservices", {{"HairCut",500.0},{"HairColouring",600.0},{"Hairstyling",500.0},{"Hairtreatments",1000.0},{"HairExtensions",600.0}}, 5},
    {"Skin and Facial treatments", {{"Cleansing Facial",700.0},{"Anti-aging facials",800.0},{"Skin brightening treatments",600.0},{"Laser skin treatments",600.0}}, 4},
    {"BodyCare", {{"Body scrubs and polishing",2000.0},{"Body wraps",2500.0},{"Tanning or de-tanning treatments",2000.0}}, 3},
    {"Hair Removal", {{"Waxing",1500.0},{"BeardTrimming",600.0},{"Laser Hair removal",15000.0}}, 3}
};

// Display all services
int displayServices(ServiceCategory services[], int categoryCount) {
    int index = 1;
    for (int i = 0; i < categoryCount; i++) {
        printf("\n--- %d. %s ---\n", i,services[i].categoryName);
        for (int j = 0; j < services[i].subServiceCount; j++) {
            printf("%d. %s - ₹%.2f\n", index, services[i].subServices[j].name, services[i].subServices[j].price);
            index++;
        }
    }
    return index - 1;
}

void generateBill(Booking *b, ServiceCategory services[], int categoryCount) {
    float subtotal = 0;
    printf("\n--- BILL ---\n");
    printf("Customer Name : %s\n", b->name);
    printf("Age           : %d\n", b->age);
    printf("Gender        : %c\n", b->gender);
    printf("Contact       : %s\n", b->contact);
    printf("Appointment   : %s at %s\n", b->appointmentDate, b->appointmentTime);
    printf("Selected Services:\n");

    for (int i = 0; i < b->serviceCount; i++) {
        int catIdx = b->selectedCategoryIndex[i];
        int subIdx = b->selectedSubServiceIndex[i];
        printf("  %s - %s - ₹%.2f\n", services[catIdx].categoryName, services[catIdx].subServices[subIdx].name, services[catIdx].subServices[subIdx].price);
        subtotal += services[catIdx].subServices[subIdx].price;
    }

    b->tax = subtotal * TAX_RATE;
    b->totalAmount = subtotal;
    b->finalAmount = subtotal + b->tax;

    printf("Subtotal      : ₹%.2f\n", b->totalAmount);
    printf("Tax (18%%)     : ₹%.2f\n", b->tax);
    printf("Total Amount  : ₹%.2f\n", b->finalAmount);
    printf("Payment Mode  : %s\n", b->paymentMode);
    printf("-----------------------------\n");
}

int main() {
    int t;
    printf("No.of appointments needed");
    scanf("%d",&t);
    do{
        Booking booking;
    booking.serviceCount = 0;

    printf("Enter Customer Name: ");
    scanf("%s",booking.name);

    printf("Enter Age: ");
    scanf("%d", &booking.age);

    printf("Enter Gender (M/F): ");
    scanf(" %c", &booking.gender);

    printf("Enter Contact Number: ");
    scanf("%s", booking.contact);

    printf("Enter Appointment Date (DD/MM/YYYY): ");
    scanf("%s", booking.appointmentDate);

    printf("Enter Appointment Time (HH:MM): ");
    scanf("%s", booking.appointmentTime);

    ServiceCategory *services;
    int categoryCount;

    if (booking.gender == 'F' || booking.gender == 'f') {
        services = femaleServices;
        categoryCount = sizeof(femaleServices) / sizeof(ServiceCategory);
    } else if (booking.gender == 'M' || booking.gender == 'm') {
        services = maleServices;
        categoryCount = sizeof(maleServices) / sizeof(ServiceCategory);
    } else {
        printf("Invalid gender entered.\n");
        return 1;
    }

    printf("\nAvailable Services:\n");
    for (int i = 0; i < categoryCount; i++) {
        printf("\n--- %s ---\n", services[i].categoryName);
        for (int j = 0; j < services[i].subServiceCount; j++) {
            printf("%d. %s - Rs.%.2f\n", j, services[i].subServices[j].name, services[i].subServices[j].price);
        }
    }

    int catIdx, subIdx;
    printf("\nSelect services as CategoryIndex SubServiceIndex (e.g., 0 1). Enter -1 -1 to finish.\n");
    while (1) {
        printf("Select: ");
        scanf("%d %d", &catIdx, &subIdx);
        if (catIdx == -1 && subIdx == -1) break;
        if (catIdx >= 0 && catIdx < categoryCount && subIdx >= 0 && subIdx < services[catIdx].subServiceCount) {
            booking.selectedCategoryIndex[booking.serviceCount] = catIdx;
            booking.selectedSubServiceIndex[booking.serviceCount] = subIdx;
            booking.serviceCount++;
        } else {
            printf("Invalid selection. Try again.\n");
        }
        if (booking.serviceCount >= MAX_SERVICES) break;
    }

    printf("Enter Payment Mode (Cash/Card/UPI): ");
    scanf("%s", booking.paymentMode);

    generateBill(&booking, services, categoryCount);


    }while(t--);
    
    return 0;
}
