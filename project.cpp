#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

typedef struct {
    char roomId[5];
    int type;
    double price;
    int status;   
} Room;

typedef struct {
    int bookId;
    char roomId[5];
    char customerName[50];
    int days;
    double totalCost;
} Booking;

#define MAX_ROOM 100
#define MAX_BOOK 200

Room rooms[MAX_ROOM];
Booking bookings[MAX_BOOK];

int roomCount = 0;
int bookCount = 0;

int findRoom(char roomId[]) {
    for (int i = 0; i < roomCount; i++) {
        if (strcmp(rooms[i].roomId, roomId) == 0)
            return i;
    }
    return -1;
}

void createDemoData() {
    const char *ids[] = {
        "101","102","103","104","105",
        "201","202","203","204","205",
        "301","302","303","304","305"
    };

    double price[] = {
        300,350,280,500,450,
        320,400,290,330,350,
        480,450,500,420,410
    };

    int type[] = {
        1,2,1,2,1,
        2,1,2,1,2,
        1,1,2,1,2
    };

    roomCount = 15;

    for (int i = 0; i < roomCount; i++) {
        strcpy(rooms[i].roomId, ids[i]);
        rooms[i].price = price[i];
        rooms[i].type = type[i];
        rooms[i].status = 0;
    }

    printf("\nDa tao san 10 phong DEMO!\n");
}

void displayRooms() {
    clearScreen();
    printf("\n==================== DANH SACH PHONG (PHAN TRANG) ====================\n");

    if (roomCount == 0) {
        printf("Khong co phong nao!\n");
        return;
    }

    int perPage = 10;
    int page = 1;

    for (int i = 0; i < roomCount; i++) {

        if (i % perPage == 0) {
            printf("\n--------------------------- Trang %d ---------------------------\n", page++);
            printf("+--------+--------+------------+---------------+\n");
            printf("| RoomID |  Type  |   Price    |    Status     |\n");
            printf("+--------+--------+------------+---------------+\n");
        }

        const char *st = (rooms[i].status == 0) ? "Trong" :
                         (rooms[i].status == 1) ? "Dang o" : "Bao tri";

        printf("| %-6s | %-6d | %-10.2lf | %-13s |\n",
               rooms[i].roomId, rooms[i].type, rooms[i].price, st);

        if ((i + 1) % perPage == 0 || i == roomCount - 1)
            printf("+--------+--------+------------+---------------+\n");

        if ((i + 1) % perPage == 0 && (i + 1) < roomCount) {
            printf("\nNhan ENTER de xem trang tiep...");
            getchar(); getchar();
            clearScreen();
        }
    }
}

void addRoom() {
    clearScreen();
    Room r;

    printf("\n========= THEM PHONG MOI =========\n");
    printf("Nhap Room ID: ");
    scanf("%s", r.roomId);

    if (findRoom(r.roomId) != -1) {
        printf("Room ID da ton tai!\n");
        return;
    }

    printf("Loai (1 don, 2 doi): ");
    scanf("%d", &r.type);

    printf("Gia phong(>0): ");
    scanf("%lf", &r.price);

    r.status = 0;

    rooms[roomCount++] = r;

    printf("\nThem thanh cong!\n");
}

void updateRoom() {
    clearScreen();
    char id[5];

    printf("\n========= CAP NHAT PHONG =========\n");
    printf("Nhap Room ID: ");
    scanf("%s", id);

    int index = findRoom(id);
    if (index == -1) {
        printf("Khong tim thay phong!\n");
        return;
    }

    printf("Sua loai phong: ");
    scanf("%d", &rooms[index].type);

    printf("Sua gia phong: ");
    scanf("%lf", &rooms[index].price);

    printf("Cap nhat thanh cong!\n");
}

void lockRoom() {
    clearScreen();
    char id[5];

    printf("\n========= BAO TRI PHONG =========\n");
    printf("Nhap Room ID: ");
    scanf("%s", id);

    int index = findRoom(id);
    if (index == -1) {
        printf("Khong tim thay phong!\n");
        return;
    }

    if (rooms[index].status == 1) {
        printf("Phong dang co nguoi o!\n");
        return;
    }

    rooms[index].status = 2;
    printf("Phong da chuyen sang BAO TRI!\n");
}

void searchRoom() {
    clearScreen();

    int type;
    printf("\n========= TIM PHONG TRONG =========\n");
    printf("Nhap loai phong can tim (1 hoac 2): ");
    scanf("%d", &type);

    printf("\nKet qua tim kiem:\n");
    printf("+--------+--------+------------+---------------+\n");
    printf("| RoomID |  Type  |   Price    |    Status     |\n");
    printf("+--------+--------+------------+---------------+\n");

    int found = 0;

    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].type == type && rooms[i].status == 0) {
            printf("| %-6s | %-6d | %-10.2lf | Trong         |\n",
                   rooms[i].roomId, rooms[i].type, rooms[i].price);
            found = 1;
        }
    }

    if (!found)
        printf("|   Khong tim thay phong trong phu hop!        |\n");

    printf("+--------+--------+------------+---------------+\n");
}

void sortByPrice() {
    for (int i = 0; i < roomCount - 1; i++) {
        for (int j = i + 1; j < roomCount; j++) {
            if (rooms[i].price < rooms[j].price) {
                Room temp = rooms[i];
                rooms[i] = rooms[j];
                rooms[j] = temp;
            }
        }
    }

    printf("\nDa sap xep giam dan theo gia!\n");
}

void checkIn() {
    clearScreen();
    char id[5];

    printf("\n========= CHECK-IN =========\n");
    printf("Nhap Room ID: ");
    scanf("%s", id);

    int index = findRoom(id);
    if (index == -1) {
        printf("Khong tim thay phong!\n");
        return;
    }

    if (rooms[index].status != 0) {
        printf("Phong khong kha dung!\n");
        return;
    }

    Booking b;
    b.bookId = bookCount + 1;
    strcpy(b.roomId, id);

    printf("Nhap ten khach: ");
    getchar();
    fgets(b.customerName, 50, stdin);
    b.customerName[strcspn(b.customerName, "\n")] = '\0';

    printf("So ngay o: ");
    scanf("%d", &b.days);

    b.totalCost = b.days * rooms[index].price;

    rooms[index].status = 1;
    bookings[bookCount++] = b;

    printf("Check-in thanh cong!\n");
}

void history() {
    clearScreen();

    char id[5];
    printf("\n========= LICH SU THUE =========\n");
    printf("Nhap Room ID: ");
    scanf("%s", id);

    printf("\nDanh sach booking:\n");
    printf("+---------+--------+----------------------+--------+------------+\n");
    printf("| BookID  | RoomID |    Customer Name     | Days   | Total Cost |\n");
    printf("+---------+--------+----------------------+--------+------------+\n");

    int found = 0;

    for (int i = 0; i < bookCount; i++) {
        if (strcmp(bookings[i].roomId, id) == 0) {

            printf("| %-7d | %-6s | %-20s | %-6d | %-10.2lf |\n",
                   bookings[i].bookId,
                   bookings[i].roomId,
                   bookings[i].customerName,
                   bookings[i].days,
                   bookings[i].totalCost);

            found = 1;
        }
    }

    if (!found)
        printf("|        Khong co lich su thue nao!                     |\n");

    printf("+---------+--------+----------------------+--------+------------+\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n========== MENU QUAN LY KHACH SAN ==========\n");
        printf("1. Them phong (F01)\n");
        printf("2. Cap nhat phong (F02)\n");
        printf("3. Bao tri phong (F03)\n");
        printf("4. Hien thi danh sach (F04)\n");
        printf("5. Tim phong trong (F05)\n");
        printf("6. Sap xep theo gia (F06)\n");
        printf("7. Check-in (F07)\n");
        printf("8. Lich su thue (F08)\n");
        printf("9. Tao phong demo (F09)\n");
        printf("0. Thoat\n");
        printf("============================================\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addRoom(); 
			break;
            case 2: updateRoom(); 
			break;
            case 3: lockRoom(); 
			break;
            case 4: displayRooms(); 
			break;
            case 5: searchRoom(); 
			break;
            case 6: sortByPrice(); 
			break;
            case 7: checkIn(); 
			break;
            case 8: history(); 
			break;
			case 9: createDemoData();
			break;
            case 0: printf("Thoat...\n"); 
			return 0;
            default: printf("Lua chon sai!\n");
        }
    }

    return 0;
}

