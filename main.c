#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct infoAccount{
 char NameClient[30];
 char LastNameC[30];
 int NoAcc;//ex:No random 500-2216-30692626(size N)
 float sold;//solde initial
 int isBolcked;//0 compte blocked || 1 compte actif
 char accountOpeningDate[20];//date d'ouverture compte
}info;

//nombre de total de chiffre a generer 9
#define NumOfDigitsGener 9////no acc ex:500-2216-30692626(bank size(15));size:14,13,12,11,10 depassent 32b
#define OpeningAmount 500//montant d'ouverture
#define Currency "Gdes"//monnaie

char FileName[] = "AccountBank.txt";

int* NoAccRandom();
char* AccOpeningDate();
int readAllOfAccount();

void OpenAnAccount();
void Deposit();
void Withdrawal();
void Transfert();
void ModifyAnAccount();
void DeleteAnAccount();
void BlockAnAccount();
void DisplayAllAccount();
void WriteAllOfAccount();

int* NoAccRandom(int NumSz){
    srand(time(NULL));
    int* ArraNum = (int*)malloc(NumSz * sizeof(int));
    if(ArraNum == NULL){
        printf("erreur impossible d'allouer de memoire\n");//error output
        return NULL;
    }

    for(int i = 0;i < NumSz;i++){
        ArraNum[i]= rand() % 10;//0 to 9
    }
    return ArraNum;
}

char* getAccOpeningDate(){
    char DateAndTime[30];
    char* strDate;

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(DateAndTime,sizeof(DateAndTime),"%d-%m-%Y %H:%M:%S",t);
    strDate = (char*)malloc(strlen(DateAndTime) + 1);

    if(strDate == NULL){
        fprintf(stderr,"erreur date et Heure");
        return NULL;
    }
    strcpy(strDate,DateAndTime);
    return strDate;
}


 void OpenAnAccount(){
    printf("\n-------------Ouvrir compte----------\n");
    FILE *file_Acc;
    info new_Acc;

    printf("ENTRER VOTRE NOM:");
    scanf("%s", &new_Acc.NameClient);
    printf("ENTRER VOTRE PRENOM:");
    scanf("%s", &new_Acc.LastNameC);
    //liberer espace
    /*file_Acc = malloc(sizeof(*file_Acc));
    free(file_Acc);
    file_Acc = NULL;*/

    do{
    printf("this deposit of work must be greater than %d$ %s\n",OpeningAmount,Currency);
    printf("SOLD:");
    scanf("%f", &new_Acc.sold);
    }while(new_Acc.sold < OpeningAmount);

    new_Acc.isBolcked = 1; //actif

    //no account seri//convertir chaine -> nombre type int atoi() ou strtol(), type float atof() ou strtod()
    //sprintf convertir int to string,strcat concatenate the new string
    //max val que int recevoir = 2147483647 sur 32bits 2exp 31 -1
    char rs[40] = "";
    char buff[20];
    //char LastAdd[] = '0';
    int CountAcc = NumOfDigitsGener;
    int* fptr = NoAccRandom(CountAcc);
    if(fptr != NULL){
        //printf("\nNumero generer avec succes\n");
        //printf("Numero compte generer size:%d\n",CountAcc);
        for(int i = 0;i < CountAcc;i++){
            //printf("%d\n",fptr[i]);
            sprintf(buff, "%d", fptr[i]);
            strcat(rs,buff);
        }

        //check if numbrer generate size 8 carat
        /*if(strlen(rs) + strlen(LastAdd) < sizeof(rs)){
            strcat(rs,LastAdd);//add 0 at end
            printf("final string:%s\n",rs);
        }*/

        //printf("\nConv Int loop(i) to String:%s",rs);
        int conv = atoi(rs);
        new_Acc.NoAcc = conv;
        //printf("\nConv String to Int:%d",conv);
        //printf("\nNO Acc:%d\n",new_Acc.NoAcc);
        free(fptr);
        fptr = NULL;
    }else{
        printf("echec de la generation de numero de compte\n");
    }

    //affiche date et heure now
    char* ptr = NULL;
    ptr = getAccOpeningDate();

    if(ptr != NULL){
            //strncpy pour eviter les depassemnt de memoire
        strncpy(new_Acc.accountOpeningDate,ptr,sizeof(new_Acc.accountOpeningDate) - 1);
        new_Acc.accountOpeningDate[sizeof(new_Acc.accountOpeningDate) - 1] = '\0';
    }else{
        printf("erreur de lecture de la date");
    }

    free(ptr);
    ptr = NULL;

    printf("\nCLIENT:%s %s\nNO ACCOUNT:%d\nSOLD:%.2f %s\nDATE:%s",new_Acc.NameClient,new_Acc.LastNameC,new_Acc.NoAcc,new_Acc.sold,Currency,new_Acc.accountOpeningDate);
    //wb: pour ecriture dans un fichier binaire -> w,
    //rb: pour la lecture dans un fichier binaire,
    //ab:ajout des donnees binaire -> a
    //fwrite syntaxe:fwrite(a,size,count,fptr)
    //fread syntaxe:fread(a,size,count,ftpr)

    file_Acc = fopen(FileName, "ab");
    if(file_Acc == NULL){
        printf("Error");
        return;
    };

    fwrite(&new_Acc, sizeof(info),1,file_Acc);
    fclose(file_Acc);
    printf("\nAccount create with succes\n");
};

void Deposit(){
    printf("\n-------Depot d'argent-------\n");
    info Acc[200];//tab client
    int nbAcc = readAllOfAccount(Acc,150);
    int DepositAccNum;
    float amount;
    int isSucces;// binary 1 vrai||0faux
    printf("ENTRER LE NUMERO DE COMPTE:");
    scanf("%d",&DepositAccNum);
    printf("ENTRER LE MONTANT A DEPOSER:");
    scanf("%f",&amount);

    for(int i = 0; i < nbAcc;i++){
        if(Acc[i].NoAcc == DepositAccNum){
            if(Acc[i].isBolcked == 0){
                printf("Compte bloquer ne peut pas faire de depot\n");
                return;
            }
            Acc[i].sold += amount;
            isSucces = 1;
        }
    }

    if(isSucces == 1){
        printf("Depot reussi\n");
        WriteAllOfAccount(Acc,nbAcc);
    }else{
        printf("Compte non trouve\n");
    }
};

void Withdrawal(){
    printf("\n--- Retrait d'argent ---\n");
    info Acc[200];//tab client
    int nbAcc = readAllOfAccount(Acc,150);
    int AccWithdNum;
    float amountToWithd;
    int isSucces;// binary 1vrai||0 faux
    printf("ENTRER LE NUMERO DE COMPTE:");
    scanf("%d",&AccWithdNum);
    printf("ENTRER LE MONTANT A RETIRER:");
    scanf("%f",&amountToWithd);

    for(int i = 0; i < nbAcc;i++){
        if(Acc[i].NoAcc == AccWithdNum){
            if(Acc[i].isBolcked == 0){
                printf("Compte bloquer ne peut pas faire de retrait\n");
                return;
            }

            if(Acc[i].sold > amountToWithd && Acc[i].sold > OpeningAmount && !(Acc[i].sold < (amountToWithd - OpeningAmount))){
                    //&& !(Acc[i].sold >= (amountToWithd - OpeningAmount))
                    //1000 > 500 - 500
               Acc[i].sold -= amountToWithd;
               isSucces = 1;
            }
            else if(Acc[i].sold < amountToWithd){
                   // 1000 > 2000
                 isSucces = 0;
                 printf("Solde insuffisant.\n");

               }
            else {
                //1000 > (600 - 500)
                isSucces = 0;
            printf("le montant restant doit etre superieur ou egale a:%d %s\n",OpeningAmount,Currency);
            }
            break;
        }
    }

    if(isSucces == 1){
        printf("Retrait reussi\n");
        WriteAllOfAccount(Acc,nbAcc);
    }else if(isSucces == 0){
      printf("echec du retrait\n");
    }
    else{
        printf("Compte non trouve\n");
    }
};

void Transfert(){
    printf("\n--- Transfert d'argent ---\n");
    int NumC,RecipientNum;
    info Acc[200];//tab client
    int nbAcc = readAllOfAccount(Acc,150);
    float transfertAmount;
    int succes;
    printf("ENTRER VOTRE NUMERO DE COMPTE:");
    scanf("%d",&NumC);
    printf("ENTRER LE MONTANT A TRANSFERER:");
    scanf("%f",&transfertAmount);
    printf("ENTRER LE NUMERO DU COMPTE DU DESTINATAIRE:");
    scanf("%d",&RecipientNum);
    int i;
    int sender = -1,recipient = -1;

    for(i = 0;i < nbAcc;i++){
    if(Acc[i].NoAcc == NumC){
       sender = i;
    }
    if(Acc[i].NoAcc == RecipientNum){
       recipient = i;
    }
  }

  //printf("envoyeur index:%d\nreceveur index:%d\n",sender,recipient);

  //check if sender or recip is in the file bank
  if(sender == -1 || recipient == -1){
    printf("Compte '%d' est non trouve dans le bank\n",!Acc[sender].NoAcc ? NumC : RecipientNum);
    return;
  }

  //check if sender or recip is blocked is in the file bank
  if(Acc[sender].isBolcked == 0 || Acc[recipient].isBolcked == 0){
    printf("Ce comptes '%d' est bloquer\n",!Acc[sender].isBolcked ? NumC : RecipientNum);
    return;
  }

  //check if No sender is equal to No recip
  if(Acc[sender].NoAcc == Acc[recipient].NoAcc){
    printf("le Numero des 2 comptes sont identiques\n");
    return;
  }



  if(Acc[sender].sold > OpeningAmount && Acc[sender].sold > transfertAmount){
        //1000 > 500 && 1000 > 400
      if(Acc[sender].sold >= Acc[recipient].sold || (Acc[sender].sold - transfertAmount) >= OpeningAmount){
        //1000 - 400 >= 500
        succes = 1;
        Acc[sender].sold -= transfertAmount;
        Acc[recipient].sold += transfertAmount;
        printf("\n-------info du transfert---------\n");
        printf("Numero Compte Expediteur:%d\nNom Expediteur:%s %s\nNouveau Sold:%.2f %s\n",Acc[sender].NoAcc,Acc[sender].NameClient,Acc[sender].LastNameC,Acc[sender].sold,Currency);
        printf("           -------------           \n");
        printf("Numero Compte Receveur:%d\nNom Receveur:%s %s\nNouveau Sold:%.2f %s\n",Acc[recipient].NoAcc,Acc[recipient].NameClient,Acc[recipient].LastNameC,Acc[recipient].sold,Currency);

      }else{
        // 1000 > (600 - 500)
       succes = 0;
       printf("Le montant restant de l'expediteur doit etre superieur a:%d %s\n",OpeningAmount,Currency);
     }
  }else{
        //1000 - 2000
        succes = 0;
        printf("Le montant expediteur est insuffisant\n");
      }


  if(succes == 1){
    WriteAllOfAccount(Acc,nbAcc);
     printf("Transfert reussi\n");
  }else{
     printf("Echec du transfert\n");
  }
};


void ModifyAnAccount(){
  printf("\n--- Modification d'un compte ---\n");
  info Acc[200];//tab client
  int NumC;
  int isFound;//if is found = 0 account not found ; 1 yes found
  int nbAcc = readAllOfAccount(Acc,150);
  printf("ENTREZ LE NUMERO DE COMPTE A MODIFIER : ");
  scanf("%d",&NumC);
  //printf("\nombre de client:%d\n",nbAcc);
  for(int i = 0;i < nbAcc;i++){
    if(Acc[i].NoAcc == NumC){
       printf("ENTRER VOTRE NOUVEAU NOM ET PRENOM :");
       scanf("%s%s",Acc[i].NameClient,Acc[i].LastNameC);
       isFound = 1;
       break;
    }
  }
    if(isFound == 1){
       printf("Compte modifiees avec succes.\n");
       WriteAllOfAccount(Acc,nbAcc);
    }else{
        printf("Compte non trouve.\n");
    }
};

void DeleteAnAccount(){
  printf("\n--- Suppression d'un compte ---\n");
  info Acc[200];//tab client
  int AccNumDeleted;
  int isDeleted;//binary 1||0
  int nbAcc = readAllOfAccount(Acc,150);
  printf("ENTREZ LE NUMERO DE COMPTE A SUPPRIMER : ");
  scanf("%d", &AccNumDeleted);
  for(int i = 0;i < nbAcc;i++){
    if(Acc[i].NoAcc == AccNumDeleted){
     isDeleted = 1;
     for(int j = i;j < nbAcc - 1;j++){
        Acc[j] = Acc[j + 1];
     }
     nbAcc--;
     break;
    }
  }

  if(isDeleted == 1){
    printf("Compte supprimer avec succes\n");
    WriteAllOfAccount(Acc,nbAcc);
  }else{
    printf("Compte non trouve.\n");
  }
};

void BlockAnAccount(){
  printf("\n--- Blocage d'un compte ---\n");
  info Acc[200];//tab client
  int AccNumBlocked;
  int isBlked;//binary 1 actif||0 block
  int nbAcc = readAllOfAccount(Acc,150);
  printf("ENTREZ LE NUMERO DE COMPTE A BLOQUER : ");
  scanf("%d", &AccNumBlocked);
  for(int i = 0;i < nbAcc;i++){
    if(Acc[i].NoAcc == AccNumBlocked){
       if(Acc[i].isBolcked == 0){
        printf("Le compte est deja bloque.\n");
       }else{
           Acc[i].isBolcked = 0;
           printf("Compte bloque avec succes.\n");
       }
       isBlked = 0;
       break;
    }
  }
  if(isBlked == 0){
    WriteAllOfAccount(Acc,nbAcc);
  }else{
      printf("Compte non trouve\n");
  }
};

void DisplayAllAccount(){
  printf("\n--- Liste de tous les comptes ---\n");
  FILE *file_Acc;
  info Acc_now;

   file_Acc = fopen(FileName, "r");
    if(file_Acc == NULL){
        printf("Not found\n");
        return;
    };

    while (fread(&Acc_now, sizeof(info), 1, file_Acc)) {
        printf("-------------------------------\n");
        printf("NUMERO DE COMPTE : %d\n", Acc_now.NoAcc);
        printf("NOM CLIENT : %s %s\n", Acc_now.NameClient,Acc_now.LastNameC);
        printf("MONTANT : %.2f %s\n", Acc_now.sold,Currency);
        printf("STATUT : %s\n",Acc_now.isBolcked == 1 ? "actif" : "block");
        printf("DATE D'OUVERTURE DU COMPTE:%s\n",Acc_now.accountOpeningDate);
    }
    fclose(file_Acc);
};

int main()
{
    int choice;
     do{
        printf("-------------------Menu----------------\n");
        printf("1) Ouvrir un compte ou plusieur\n");
        printf("2) Faire des depots sur un compte\n");
        printf("3) Faire des retraits\n");
        printf("4) Faire le transfert de l'argent d'un compte a un autre\n");
        printf("5) Modifier les infos sur un compte\n");
        printf("6) Supprimer un compte\n");
        printf("7) Bloquer un compte\n");
        printf("8) Afficher la liste de compte\n");
        printf("0) Quitter\n");
        scanf("%d",&choice);

        switch (choice){
        case 1:
        OpenAnAccount();
        break;
        case 2:
        Deposit();
        break;
        case 3:
        Withdrawal();
        break;
        case 4:
        Transfert();
        break;
        case 5:
        ModifyAnAccount();
        break;
        case 6:
        DeleteAnAccount();
        break;
        case 7:
        BlockAnAccount();
        break;
        case 8:
        DisplayAllAccount();
        break;
        case 0:
            printf("Quitter.");
            break;
        default:
                printf("Choix invalide. Reessayez.\n");
       }

     }while(choice != 0);

    return 0;
}

int readAllOfAccount(info Acc[],int maxC){
    FILE *file_Acc;
    int numberOfAccount = 0;//nbr de compt < max compte
    file_Acc = fopen(FileName,"rb");
    if(file_Acc == NULL){
        printf("File empty!\n");
        return 0;
    };
    while(numberOfAccount < maxC && fread(&Acc[numberOfAccount], sizeof(info), 1, file_Acc)){
        numberOfAccount++;
    }
    fclose(file_Acc);
    return numberOfAccount;
}

void WriteAllOfAccount(info Acc[],int nbC){
    FILE *file_Acc;
    file_Acc = fopen(FileName,"wb");
    if(file_Acc == NULL){
        printf("Writing error!\n");
    };
    fwrite(Acc, sizeof(info),nbC,file_Acc);//Acc:array;nbC:nombre de fois pour reecrire le fichier
    fclose(file_Acc);
}
