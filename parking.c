#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_2W 50
#define MAX_4W 30

struct node
{
    int slot;
    char plate[10]; // Vehicle number plate string (e.g., "MH02AB1234")
    struct node *next;
};

// Start pointers for both sections
struct node *start2W = NULL;
struct node *start4W = NULL;

// Function Prototypes
void displayMenu();
int allocateParking(int category);
void vehicleentry();
void vehicleexit();
void searchvehicle();
void displayParkedVehicles();
void displayAvailableSlots();


void displayMenu()
{
    printf("\n----------Welcome to the Parking Management Interface!----------\n");
    printf("Please select an option from the Below Menu:\n");
    printf("1. Vehicle Entry\n");
    printf("2. Vehicle Exit\n");
    printf("3. Search Vehicle\n");
    printf("4. Display Parked Vehicles\n");
    printf("5. Display Available Slots\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
}

// 2. allocateParking()
// Returns slot number if available, or -1 if category is full.
int allocateParking(int category)
{
    struct node *head = NULL;
    int max_slots = 0;

    if (category == 1)
    {
        head = start2W;
        max_slots = MAX_2W;
    }
    else if (category == 2)
    {
        head = start4W;
        max_slots = MAX_4W;
    }
    else
    {
        return -1;
    }

    // Find the lowest unoccupied slot number
    for (int slot_num = 1; slot_num <= max_slots; slot_num++)
    {
        int occupied = 0;
        struct node *ptr = head;
        while (ptr != NULL)
        {
            if (ptr->slot == slot_num)
            {
                occupied = 1;
                break;
            }
            ptr = ptr->next;
        }

        if (!occupied)
        {
            return slot_num; 
        }
    }

    return -1; // Parking for this category is full
} 

// vehicleentry() -> Front-facing workflow for new entries
void vehicleentry()
{
    int type;
    char plate[10];
    struct node *ptr, *newnode;

    printf("\nSelect Vehicle Type:\n");
    printf("1. Two-Wheeler\n");
    printf("2. Four-Wheeler\n");
    printf("Enter choice (1 or 2): ");
    if (scanf("%d", &type) != 1 || (type != 1 && type != 2))
    {
        printf("Invalid vehicle category!\n");
        return;
    }

    printf("Enter Vehicle Number Plate: ");
    scanf("%9s", plate);

    // Duplicate check across Two-Wheelers
    ptr = start2W;
    while (ptr != NULL)
    {
        if (strcmp(ptr->plate, plate) == 0)
        {
            printf("Error: Vehicle with plate %s is already parked in Two-Wheeler section!\n", plate);
            return;
        }
        ptr = ptr->next;
    }

    // Duplicate check across Four-Wheelers
    ptr = start4W;
    while (ptr != NULL)
    {
        if (strcmp(ptr->plate, plate) == 0)
        {
            printf("Error: Vehicle with plate %s is already parked in Four-Wheeler section!\n", plate);
            return;
        }
        ptr = ptr->next;
    }

    // Delegate slot allocation based strictly on category
    int free_slot = allocateParking(type);

    if (free_slot == -1)
    {
        if (type == 1)
            printf("Two-wheeler parking is full!\n");
        else
            printf("Four-wheeler parking is full!\n");
        return;
    }

    // Allocate new node
    newnode = (struct node*)malloc(sizeof(struct node));
    if (newnode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    strcpy(newnode->plate, plate);
    newnode->slot = free_slot;

    // Insert at beginning of the respective list
    if (type == 1)
    {
        newnode->next = start2W;
        start2W = newnode;
        printf("Two-wheeler [%s] parked successfully at Slot %d!\n", newnode->plate, newnode->slot);
    }
    else
    {
        newnode->next = start4W;
        start4W = newnode;
        printf("Four-wheeler [%s] parked successfully at Slot %d!\n", newnode->plate, newnode->slot);
    }
}

// vehicleexit() -> Finds, unlinks, and frees the vehicle node
void vehicleexit()
{
    char plate[10];
    struct node *ptr, *prev;

    // Special Case: Entire parking is empty
    if (start2W == NULL && start4W == NULL)
    {
        printf("\n[ERROR] Parking lot is already completely empty. No vehicles to exit!\n");
        return;
    }

    printf("\nEnter Vehicle Number Plate to exit: ");
    scanf("%9s", plate);

    // 1. Search in Two-Wheeler section
    ptr = start2W;
    prev = NULL;
    while (ptr != NULL)
    {
        if (strcmp(ptr->plate, plate) == 0)
        {
            int freed_slot = ptr->slot;
            if (prev == NULL)
            {
                start2W = ptr->next;
            }
            else
            {
                prev->next = ptr->next; 
            }
            free(ptr);
            printf("\n[SUCCESS] Two-wheeler [%s] has exited successfully.\n", plate);
            printf("[UPDATE] Two-Wheeler Slot %d is now available.\n", freed_slot);
            return;
        }
        prev = ptr;
        ptr = ptr->next;
    }

    // 2. Search in Four-Wheeler section
    ptr = start4W;
    prev = NULL;
    while (ptr != NULL)
    {
        if (strcmp(ptr->plate, plate) == 0)
        {
            int freed_slot = ptr->slot;
            if (prev == NULL)
            {
                start4W = ptr->next; // Deleting head node
            }
            else
            {
                prev->next = ptr->next; // Deleting middle/tail node
            }
            free(ptr);
            printf("\n[SUCCESS] Four-wheeler [%s] has exited successfully.\n", plate);
            printf("[UPDATE] Four-Wheeler Slot %d is now available.\n", freed_slot);
            return;
        }
        prev = ptr;
        ptr = ptr->next;
    }

    // Special Case: Vehicle number plate not found or already exited
    printf("\n[ERROR] Vehicle with plate [%s] not found! It may have already exited or was never parked.\n", plate);
}

void searchvehicle()
{
    char plate[10];
    int category;
    struct node *ptr;

    printf("\n1. Two-Wheeler");
    printf("\n2. Four-Wheeler");
    printf("\nEnter Vehicle Category: ");
    scanf("%d", &category);

    if (category == 1)
    {
        ptr = start2W;
    }
    else if (category == 2)
    {
        ptr = start4W;
    }
    else
    {
        printf("Invalid vehicle category!\n");
        return;
    }

    if (ptr == NULL)
    {
        printf("No vehicles found in this category!\n");
        return;
    }

    printf("\nEnter Vehicle Number Plate to search: ");
    scanf("%15s", plate);

    while (ptr != NULL)
    {
        if (strcmp(ptr->plate, plate) == 0)
        {
            printf("\nVehicle Found!\n");

            if (category == 1)
                printf("Category: Two-Wheeler | ");
            else
                printf("Category: Four-Wheeler | ");

            printf("Slot: %d | Plate: %s\n",
                   ptr->slot, ptr->plate);
            return;
        }

        ptr = ptr->next;
    }

    printf("Vehicle with plate [%s] not found in the parking lot.\n", plate);
}

void displayParkedVehicles()
{
    struct node *ptr;
    int count2W = 0;
    int count4W = 0;

    // Check if both sections are empty
    if (start2W == NULL && start4W == NULL)
    {
        printf("\n[INFO] No vehicles parked in either section.\n");
        return;
    }

    printf("\n================ TWO-WHEELER SECTION ================\n");
    if (start2W == NULL)
    {
        printf("No two-wheelers currently parked.\n");
    }
    else
    {
        printf("Slot\tPlate Number\n");
        ptr = start2W;
        while (ptr != NULL)
        {
            printf("%d\t%s\n", ptr->slot, ptr->plate);
            count2W++;
            ptr = ptr->next;
        }
        if (count2W == MAX_2W)
        {
            printf("[STATUS] Two-wheeler section is COMPLETELY FULL (%d/%d).\n", count2W, MAX_2W);
        }
        else
        {
            printf("[STATUS] Total two-wheelers parked: %d/%d\n", count2W, MAX_2W);
        }
    }

    printf("\n================ FOUR-WHEELER SECTION ================\n");
    if (start4W == NULL)
    {
        printf("No four-wheelers currently parked.\n");
    }
    else
    {
        printf("Slot\tPlate Number\n");
        ptr = start4W;
        while (ptr != NULL)
        {
            printf("%d\t%s\n", ptr->slot, ptr->plate);
            count4W++;
            ptr = ptr->next;
        }
        if (count4W == MAX_4W)
        {
            printf("[STATUS] Four-wheeler section is COMPLETELY FULL (%d/%d).\n", count4W, MAX_4W);
        }
        else
        {
            printf("[STATUS] Total four-wheelers parked: %d/%d\n", count4W, MAX_4W);
        }
    }

    // Summary alert if both sections are completely full
    if (count2W == MAX_2W && count4W == MAX_4W)
    {
        printf("\n>>> ALERT: Both sections are completely full! <<<\n");
    }
    printf("=====================================================\n");
}


// displayAvailableSlots() -> Shows count and specific open slots
void displayAvailableSlots()
{
    struct node *ptr;
    int occ2W = 0, occ4W = 0;
    int t, f;

    // Count occupied slots in Two-Wheeler section
    ptr = start2W;
    while (ptr != NULL)
    {
        occ2W++;
        ptr = ptr->next;
    }

    // Count occupied slots in Four-Wheeler section
    ptr = start4W;
    while (ptr != NULL)
    {
        occ4W++;
        ptr = ptr->next;
    }

    // Available slots = Total capacity - Occupied slots
    t = MAX_2W - occ2W;
    f = MAX_4W - occ4W;

    printf("\n\n===== AVAILABLE PARKING SLOTS =====");
    printf("\nTwo Wheeler Available Slots: %d", t);
    printf("\nFour Wheeler Available Slots: %d", f);
    printf("\nTotal Available Slots: %d\n", t + f);

    // List free slot numbers for Two-Wheelers
    printf("Open Two-Wheeler Slot Numbers: ");
    if (t == 0)
    {
        printf("None");
    }
    else
    {
        for (int s = 1; s <= MAX_2W; s++)
        {
            int occupied = 0;
            ptr = start2W;
            while (ptr != NULL)
            {
                if (ptr->slot == s)
                {
                    occupied = 1;
                    break;
                }
                ptr = ptr->next;
            }
            if (!occupied) printf("[%d] ", s);
        }
    }

    // List free slot numbers for Four-Wheelers
    printf("\nOpen Four-Wheeler Slot Numbers: ");
    if (f == 0)
    {
        printf("None");
    }
    else
    {
        for (int s = 1; s <= MAX_4W; s++)
        {
            int occupied = 0;
            ptr = start4W;
            while (ptr != NULL)
            {
                if (ptr->slot == s)
                {
                    occupied = 1;
                    break;
                }
                ptr = ptr->next;
            }
            if (!occupied) printf("[%d] ", s);
        }
    }
    printf("\n");

    // Check all special cases
    if (t == MAX_2W && f == MAX_4W)
    {
        printf("\nBoth Parking Sections Are Completely Empty!\n");
    }
    else if (t == MAX_2W)
    {
        printf("\nAll Two Wheeler Slots Are Empty!\n");
    }
    else if (f == MAX_4W)
    {
        printf("\nAll Four Wheeler Slots Are Empty!\n");
    }
    else if (t == 0 && f == 0)
    {
        printf("\nBoth Parking Sections Are FULL!\n");
    }
    else if (t == 0)
    {
        printf("\nTwo Wheeler Parking Section Is FULL!");
        printf("\nOnly Four Wheeler Slots Are Available.\n");
    }
    else if (f == 0)
    {
        printf("\nFour Wheeler Parking Section Is FULL!");
        printf("\nOnly Two Wheeler Slots Are Available.\n");
    }
}

int main()
{

    int choice;
    do
    {
        displayMenu();
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                vehicleentry();
                break;
            case 2:
                vehicleexit();
                break;
            case 3:
                searchvehicle();
                break;
            case 4:
                displayParkedVehicles();
                break;
            case 5:
                displayAvailableSlots();
                break;
            case 6:
                printf("Exiting the program. Thank You!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}