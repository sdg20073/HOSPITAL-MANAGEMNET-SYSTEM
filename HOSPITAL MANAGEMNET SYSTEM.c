#include<stdio.h>
#include<stdlib.h>
#include<string.h>


struct doctor
{
    int id;
    char name[30];
    char specialization[30];
    char phone[15];
} doc;


struct patient
{
    int id;
    char name[30];
    char disease[30];
    char phone[15];
} pat;


struct booking
{
    char patientPhone[15];
    char doctorPhone[15];
} bk;

//  DOCTOR FUNCTIONS

void insertDoctor()
{
    FILE *fp = fopen("DoctorRecord", "w");

    printf("Enter Doctor ID        : ");
    scanf("%d", &doc.id);

    printf("Enter Doctor Name      : ");
    scanf("%s", doc.name);

    printf("Enter Specialization   : ");
    scanf("%s", doc.specialization);

    printf("Enter Phone Number     : ");
    scanf("%s", doc.phone);

    fwrite(&doc, sizeof(doc), 1, fp);
    fclose(fp);

    printf("\nDoctor record inserted successfully\n");
}

void displayDoctor()
{
    FILE *fp = fopen("DoctorRecord", "r");

    printf("\nID\tName\tSpecialization\tPhone\n\n");

    while(fread(&doc, sizeof(doc), 1, fp))
    {
        printf("%d\t%s\t%s\t\t%s\n",
        doc.id, doc.name, doc.specialization, doc.phone);
    }

    fclose(fp);
}

void searchDoctor()
{
    FILE *fp;
    char ph[15];

    printf("Enter phone number to search: ");
    scanf("%s", ph);

    fp = fopen("DoctorRecord", "r");

    while(fread(&doc, sizeof(doc), 1, fp))
    {
        if(strcmp(doc.phone, ph) == 0)
        {
            printf("\nDoctor Found:\n");
            printf("ID: %d\nName: %s\nSpecialization: %s\nPhone: %s\n",
            doc.id, doc.name, doc.specialization, doc.phone);
            fclose(fp);
            return;
        }
    }

    printf("Doctor not found\n");
    fclose(fp);
}

void deleteDoctor()
{
    FILE *fpo, *fpt;
    char ph[15];

    printf("Enter Phone Number to delete: ");
    scanf("%s", ph);

    fpo = fopen("DoctorRecord", "r");
    fpt = fopen("TempFile", "w");

    while(fread(&doc, sizeof(doc), 1, fpo))
    {
        if(strcmp(doc.phone, ph) != 0)
        {
            fwrite(&doc, sizeof(doc), 1, fpt);
        }
    }

    fclose(fpo);
    fclose(fpt);

    fpo = fopen("DoctorRecord", "w");
    fpt = fopen("TempFile", "r");

    while(fread(&doc, sizeof(doc), 1, fpt))
    {
        fwrite(&doc, sizeof(doc), 1, fpo);
    }

    fclose(fpo);
    fclose(fpt);

    printf("Doctor record deleted\n");
}

//  PATIENT FUNCTIONS 

void insertPatient()
{
    FILE *fp = fopen("PatientRecord", "w");

    printf("Enter Patient ID     : ");
    scanf("%d", &pat.id);

    printf("Enter Patient Name   : ");
    scanf("%s", pat.name);

    printf("Enter Disease        : ");
    scanf("%s", pat.disease);

    printf("Enter Phone Number   : ");
    scanf("%s", pat.phone);

    fwrite(&pat, sizeof(pat), 1, fp);
    fclose(fp);

    printf("\nPatient record inserted successfully\n");
}

void displayPatient()
{
    FILE *fp = fopen("PatientRecord", "r");

    printf("\nID\tName\tDisease\t\tPhone\n\n");

    while(fread(&pat, sizeof(pat), 1, fp))
    {
        printf("%d\t%s\t%s\t\t%s\n",
        pat.id, pat.name, pat.disease, pat.phone);
    }

    fclose(fp);
}

void searchPatient()
{
    FILE *fp;
    char ph[15];

    printf("Enter phone number to search: ");
    scanf("%s", ph);

    fp = fopen("PatientRecord", "r");

    while(fread(&pat, sizeof(pat), 1, fp))
    {
        if(strcmp(pat.phone, ph) == 0)
        {
            printf("\nPatient Found:\n");
            printf("ID: %d\nName: %s\nDisease: %s\nPhone: %s\n",
            pat.id, pat.name, pat.disease, pat.phone);
            fclose(fp);
            return;
        }
    }

    printf("Patient not found\n");
    fclose(fp);
}

void deletePatient()
{
    FILE *fpo, *fpt;
    char ph[15];

    printf("Enter Phone Number to delete: ");
    scanf("%s", ph);

    fpo = fopen("PatientRecord", "r");
    fpt = fopen("TempFile", "w");

    while(fread(&pat, sizeof(pat), 1, fpo))
    {
        if(strcmp(pat.phone, ph) != 0)
        {
            fwrite(&pat, sizeof(pat), 1, fpt);
        }
    }

    fclose(fpo);
    fclose(fpt);

    fpo = fopen("PatientRecord", "w");
    fpt = fopen("TempFile", "r");

    while(fread(&pat, sizeof(pat), 1, fpt))
    {
        fwrite(&pat, sizeof(pat), 1, fpo);
    }

    fclose(fpo);
    fclose(fpt);

    printf("Patient record deleted\n");
}

//  BOOKING FUNCTIONS 

void bookAppointment()
{
    FILE *fp = fopen("BookingRecord", "r");

    char pph[15], dph[15];
    int foundPatient = 0, foundDoctor = 0;

    printf("Enter Patient Phone : ");
    scanf("%s", pph);

    printf("Enter Doctor Phone  : ");
    scanf("%s", dph);

    FILE *fp1 = fopen("PatientRecord", "r");
    while(fread(&pat, sizeof(pat), 1, fp1))
    {
        if(strcmp(pat.phone, pph) == 0)
        {
            foundPatient = 1;
            break;
        }
    }
    fclose(fp1);

    FILE *fp2 = fopen("DoctorRecord", "r");
    while(fread(&doc, sizeof(doc), 1, fp2))
    {
        if(strcmp(doc.phone, dph) == 0)
        {
            foundDoctor = 1;
            break;
        }
    }
    fclose(fp2);

    if(foundPatient && foundDoctor)
    {
        strcpy(bk.patientPhone, pph);
        strcpy(bk.doctorPhone, dph);

        fwrite(&bk, sizeof(bk), 1, fp);
        printf("\nAppointment booked successfully\n");
    }
    else
    {
        printf("\nBooking failed! Check phone numbers\n");
    }

    fclose(fp);
}

void displayBooking()
{
    FILE *fp = fopen("BookingRecord", "r");

    printf("\nPatient Phone\tDoctor Phone\n\n");

    while(fread(&bk, sizeof(bk), 1, fp))
    {
        printf("%s\t\t%s\n", bk.patientPhone, bk.doctorPhone);
    }

    fclose(fp);
}

//  MAIN 

int main()
{
    int ch;

    do
    {
        printf("\n====== HOSPITAL MANAGEMENT SYSTEM ======\n");

        printf("\n1. Insert Doctor");
        printf("\n2. Display Doctors");
        printf("\n3. Search Doctor");
        printf("\n4. Delete Doctor");

        printf("\n5. Insert Patient");
        printf("\n6. Display Patients");
        printf("\n7. Search Patient");
        printf("\n8. Delete Patient");

        printf("\n9. Book Appointment");
        printf("\n10. Display Bookings");

        printf("\n11. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1: insertDoctor(); break;
            case 2: displayDoctor(); break;
            case 3: searchDoctor(); break;
            case 4: deleteDoctor(); break;

            case 5: insertPatient(); break;
            case 6: displayPatient(); break;
            case 7: searchPatient(); break;
            case 8: deletePatient(); break;

            case 9: bookAppointment(); break;
            case 10: displayBooking(); break;

            case 11: exit(0);

            default: printf("Invalid choice\n");
        }

    } while(ch != 11);

    return 0;
}
