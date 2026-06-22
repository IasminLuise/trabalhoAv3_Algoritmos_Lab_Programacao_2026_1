#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <locale.h>
#include <unistd.h>
#include <ctype.h>

#define max 50

int op=0, sop=0, ida=0, idc=0, idt=0, idm=0, cont;
char resp, nome1[30], nome2[30];
_Bool enc=false, enc_fk=false;

struct aluno{
    char pk_cpf[15];
    char nome[max];
    char admissao[11];
    char dtNasc[11];
    char escolaridade[max];
};

struct curso{
    char pk_codCurso[15];
    char nome[max];
    int cargaHoraria;
    char modalidade[20];
};

struct turma{
    char pk_codTurma[15];
    char nomeTurma[max];
    int qtdAlunos;
    char turno[20];
};

struct matricula{
    int pk_ra;
    char fk_cpf[15];
    char fk_codTurma[15];
    char fk_codCurso[15];
};

struct aluno a;
struct curso c;
struct turma t;
struct matricula m;

struct aluno tbaluno[max];
struct curso tbcurso[max];
struct turma tbturma[max];
struct matricula tbmatricula[max];

/* ========== MENUS ========== */

void subMenu(){
    printf("***********************************\n");
    printf("*            SUBMENU              *\n");
    printf("***********************************\n");
    printf(" 1 - ALUNO \n");
    printf(" 2 - CURSO \n");
    printf(" 3 - TURMA \n");
    printf(" 4 - MATRICULA \n");
    printf(" 5 - RETORNAR \n");
    printf("***********************************\n\n");
}

void menu(){
    printf("***********************************\n");
    printf("*        MENU PRINCIPAL           *\n");
    printf("***********************************\n");
    printf(" 1 - CADASTRAR \n");
    printf(" 2 - CONSULTAR \n");
    printf(" 3 - ALTERAR \n");
    printf(" 4 - EXCLUIR \n");
    printf(" 5 - ORDENAR \n");
    printf(" 6 - IMPRIMIR \n");
    printf(" 7 - FINALIZAR \n");
    printf("***********************************\n\n");
}

void submenuOrdenar(){
    printf("***********************************\n");
    printf("*           ORDENAR               *\n");
    printf("***********************************\n");
    printf(" 1 - CRESCENTE \n");
    printf(" 2 - DECRESCENTE \n");
    printf(" 3 - RETORNAR \n");
    printf("***********************************\n\n");
}

void submenuOpcaoOrdenar(int opcao){
    switch(opcao){
        case 1:
            strcpy(nome1,"CPF");
            strcpy(nome2,"Nome");
            break;
        case 2:
            strcpy(nome1,"Codigo do Curso");
            strcpy(nome2,"Nome do curso");
            break;
        case 3:
            strcpy(nome1,"Código da Turma");
            strcpy(nome2,"Nome da Turma");
            break;
        case 4:
            strcpy(nome1,"Registro do aluno");
            strcpy(nome2,"CPF do aluno");
            break;
        default:
            if ((opcao<1)||(opcao>4)){
                system("clear");
                printf("Opçã o inválida!");
                sleep(3);
            }
            break;
    }
    printf("***********************************\n");
    printf("             ORDENAR               \n");
    printf("***********************************\n");
    printf(" 1 - %s \n",nome1);
    printf(" 2 - %s \n",nome2);
    printf(" 3 - RETORNAR \n");
    printf("***********************************\n\n");
}

/* ========== FUNÇÕES DE BUSCA ========== */

_Bool buscar_aluno_pk_cpf(char cpf[15]){
    _Bool enc=false;
    int i=0;
    while((i<ida)&&(enc==false)){
        if (strcmp(tbaluno[i].pk_cpf,cpf)==0){
            enc=true;
        }else{
            i++;
        }
    }
    return enc;
}

_Bool buscar_curso_pk_codCurso(char codCurso[15]){
    _Bool enc=false;
    int i=0;
    while((i<idc)&&(enc==false)){
        if (strcmp(tbcurso[i].pk_codCurso,codCurso)==0){
            enc=true;
        }else{
            i++;
        }
    }
    return enc;
}

_Bool buscar_turma_pk_codTurma(char codTurma[15]){
    _Bool enc=false;
    int i=0;
    while((i<idt)&&(enc==false)){
        if (strcmp(tbturma[i].pk_codTurma,codTurma)==0){
            enc=true;
        }else{
            i++;
        }
    }
    return enc;
}

_Bool buscar_matricula_pk_ra(int ra){
    _Bool enc=false;
    int i=0;
    while((i<idm)&&(enc==false)){
        if (tbmatricula[i].pk_ra==ra){
            enc=true;
        }else{
            i++;
        }
    }
    return enc;
}

/*--------------------------VALIDAÇÕES—-----------------------------*/

_Bool validarCPF(char cpf[15]){
    if(strlen(cpf)!=14)
        return false;

    if(cpf[3]!='.' || cpf[7]!='.' || cpf[11]!='-')
        return false;

    for(int i=0;i<14;i++){
        if(i==3 || i==7 || i==11)
            continue;

        if(!isdigit(cpf[i]))
            return false;
    }

    return true;
}

_Bool validarData(char data[11]){
    if(strlen(data)!=10)
        return false;

    if(data[2]!='/' || data[5]!='/')
        return false;

    for(int i=0;i<10;i++){
        if(i==2 || i==5)
            continue;

        if(!isdigit(data[i]))
            return false;
    }

    return true;
}


/* ========== ORDENAR ========== */

void ordenar(int ident, int entidade, int subop){
    int id=0;
    switch(entidade){
        case 1:
            id = ida;
            break;
        case 2:
            id = idc;
            break;
        case 3:
            id = idt;
            break;
        case 4:
            id = idm;
            break;
    }
    if (ident==1){
        for(int i=0;i<id-1;i++){
            for(int y=i+1;y<id;y++){
                if (entidade==1){
                    switch(subop) {
                        case 1:
                            if(strcmp(tbaluno[i].pk_cpf, tbaluno[y].pk_cpf) > 0){
                                a=tbaluno[i];
                                tbaluno[i]=tbaluno[y];
                                tbaluno[y]=a;
                            }
                            break;
                        case 2:
                            if(strcmp(tbaluno[i].nome, tbaluno[y].nome) > 0){
                                a=tbaluno[i];
                                tbaluno[i]=tbaluno[y];
                                tbaluno[y]=a;
                            }
                            break;
                    }
                }else if (entidade==2){
                    switch(subop) {
                        case 1:
                            if(strcmp(tbcurso[i].pk_codCurso, tbcurso[y].pk_codCurso) > 0){
                                c=tbcurso[i];
                                tbcurso[i]=tbcurso[y];
                                tbcurso[y]=c;
                            }
                            break;
                        case 2:
                            if(strcmp(tbcurso[i].nome, tbcurso[y].nome) > 0){
                                c=tbcurso[i];
                                tbcurso[i]=tbcurso[y];
                                tbcurso[y]=c;
                            }
                            break;
                    }
                }else if (entidade==3){
                    switch(subop) {
                        case 1:
                            if(strcmp(tbturma[i].pk_codTurma, tbturma[y].pk_codTurma) > 0){
                                t=tbturma[i];
                                tbturma[i]=tbturma[y];
                                tbturma[y]=t;
                            }
                            break;
                        case 2:
                            if(strcmp(tbturma[i].nomeTurma, tbturma[y].nomeTurma) > 0){
                                t=tbturma[i];
                                tbturma[i]=tbturma[y];
                                tbturma[y]=t;
                            }
                            break;
                    }
                }else if (entidade==4){
                    switch(subop) {
                        case 1:
                            if(tbmatricula[i].pk_ra>tbmatricula[y].pk_ra){
                                m=tbmatricula[i];
                                tbmatricula[i]=tbmatricula[y];
                                tbmatricula[y]=m;
                            }
                            break;
                        case 2:
                            if(strcmp(tbmatricula[i].fk_cpf, tbmatricula[y].fk_cpf) > 0){
                                m=tbmatricula[i];
                                tbmatricula[i]=tbmatricula[y];
                                tbmatricula[y]=m;
                            }
                            break;
                    }
                }
            }
        }
    }else if (ident==2){
        for(int i=0;i<id-1;i++){
            for(int y=i+1;y<id;y++){
                if (entidade==1){
                    switch(subop) {
                        case 1:
                            if(strcmp(tbaluno[i].pk_cpf, tbaluno[y].pk_cpf) < 0){
                                a=tbaluno[i];
                                tbaluno[i]=tbaluno[y];
                                tbaluno[y]=a;
                            }
                            break;
                        case 2:
                            if(strcmp(tbaluno[i].nome, tbaluno[y].nome) < 0){
                                a=tbaluno[i];
                                tbaluno[i]=tbaluno[y];
                                tbaluno[y]=a;
                            }
                            break;
                    }
                }else if (entidade==2){
                    switch(subop) {
                        case 1:
                            if(strcmp(tbcurso[i].pk_codCurso, tbcurso[y].pk_codCurso) < 0){
                                c=tbcurso[i];
                                tbcurso[i]=tbcurso[y];
                                tbcurso[y]=c;
                            }
                            break;
                        case 2:
                            if(strcmp(tbcurso[i].nome, tbcurso[y].nome) < 0){
                                c=tbcurso[i];
                                tbcurso[i]=tbcurso[y];
                                tbcurso[y]=c;
                            }
                            break;
                    }
                }else if (entidade==3){
                    switch(subop) {
                        case 1:
                            if(strcmp(tbturma[i].pk_codTurma, tbturma[y].pk_codTurma) < 0){
                                t=tbturma[i];
                                tbturma[i]=tbturma[y];
                                tbturma[y]=t;
                            }
                            break;
                        case 2:
                            if(strcmp(tbturma[i].nomeTurma, tbturma[y].nomeTurma) < 0){
                                t=tbturma[i];
                                tbturma[i]=tbturma[y];
                                tbturma[y]=t;
                            }
                            break;
                    }
                }else if (entidade==4){
                    switch(subop) {
                        case 1:
                            if(tbmatricula[i].pk_ra<tbmatricula[y].pk_ra){
                                m=tbmatricula[i];
                                tbmatricula[i]=tbmatricula[y];
                                tbmatricula[y]=m;
                            }
                            break;
                        case 2:
                            if(strcmp(tbmatricula[i].fk_cpf, tbmatricula[y].fk_cpf) < 0){
                                m=tbmatricula[i];
                                tbmatricula[i]=tbmatricula[y];
                                tbmatricula[y]=m;
                            }
                            break;
                    }
                }
            }
        }
    }
}

/* ========== IMPRIMIR ========== */

void imprimir(int entidade){
    system("clear");
    switch(entidade){
        case 1:
            if (ida>0){
                for (int i=0;i<ida;i++){
                    printf("CPF: %s ",tbaluno[i].pk_cpf);
                    printf("\nNome: %s ",tbaluno[i].nome);
                    printf("\nAdmissão: %s ",tbaluno[i].admissao);
                    printf("\nData de Nascimento: %s ",tbaluno[i].dtNasc);
                    printf("\nEscolaridade: %s \n\n",tbaluno[i].escolaridade);
                }
            }else{
                printf("Cadastre primeiro o(s) aluno(s)!\n");
            }
            break;
        case 2:
            if (idc>0){
                for (int i=0;i<idc;i++){
                    printf("Código do Curso: %s ",tbcurso[i].pk_codCurso);
                    printf("\nNome: %s ",tbcurso[i].nome);
                    printf("\nCarga Horária: %d ",tbcurso[i].cargaHoraria);
                    printf("\nModalidade: %s \n\n",tbcurso[i].modalidade);
                }
            }else{
                printf("Cadastre primeiro o(s) curso(s)!\n");
            }
            break;
        case 3:
            if (idt>0){
                for (int i=0;i<idt;i++){
                    printf("Código da Turma: %s ",tbturma[i].pk_codTurma);
                    printf("\nNome da Turma: %s ",tbturma[i].nomeTurma);
                    printf("\nQuantidade de Alunos: %d ",tbturma[i].qtdAlunos);
                    printf("\nTurno: %s \n\n",tbturma[i].turno);
                }
            }else{
                printf("Cadastre primeiro a(s) turma(s)!\n");
            }
            break;
        case 4:
            if (idm>0){
                for (int i=0;i<idm;i++){
                    printf("Registro do Aluno: %d ",tbmatricula[i].pk_ra);
                    printf("\nCPF do Aluno: %s ",tbmatricula[i].fk_cpf);
                    printf("\nCódigo da Turma: %s ",tbmatricula[i].fk_codTurma);
                    printf("\nCódigo do Curso: %s \n\n",tbmatricula[i].fk_codCurso);
                }
            }else{
                printf("Cadastre primeiro a(s) matricula(s)!\n");
            }
            break;
    }
}

/*------------------------RELATORIOS—------------------------*/

void relatorioGeral(){

    printf("\n\n========== ALUNOS ==========\n\n");
    imprimir(1);

    printf("\n\n========== CURSOS ==========\n\n");
    imprimir(2);

    printf("\n\n========== TURMAS ==========\n\n");
    imprimir(3);

    printf("\n\n========== MATRICULAS ==========\n\n");
    imprimir(4);
    
    printf("\n========================================\n");
    printf("TOTAL DE ALUNOS: %d\n", ida);
    printf("TOTAL DE CURSOS: %d\n", idc);
    printf("TOTAL DE TURMAS: %d\n", idt);
    printf("TOTAL DE MATRICULAS: %d\n", idm);
    printf("========================================\n");

}

/* ========== MAIN ========== */

void main()
{
    setlocale(LC_ALL, "");
    do{
        system("clear");
        menu();
        printf("Escolha a opção desejada: ");
        scanf("%d",&op);
        system("clear");
        switch(op){

            /* ---------- CADASTRAR ---------- */
            case 1:
                subMenu();
                printf("Escolha a opção desejada: ");
                scanf("%d",&sop);
                system("clear");
                switch(sop){
                    case 1:
                        do{
                            if(ida >= max){
                                            printf("Limite máximo de alunos atingido!\n");
                                            sleep(3);
                                            break;
                                        }
                            do{
                               	do{
                                        system("clear");
                                        printf("Exemplo: 000.000.000-00\nCPF: ");
                                        scanf(" %s",a.pk_cpf);
                                        a.pk_cpf[strcspn(a.pk_cpf,"\n")] ='\0';
                                    
                                        if(validarCPF(a.pk_cpf)==false){
                                            printf("CPF inválido!\n");
                                            sleep(3);
                                        }
                                    
                                    }while(validarCPF(a.pk_cpf)==false);

                                if (ida>0) enc=buscar_aluno_pk_cpf(a.pk_cpf);
                                if (enc==true) {
                                    printf("CPF já cadastrado!\n");
                                    sleep(3);
                                }
                            }while(enc==true);
                            printf("Nome do Aluno: ");
                            getchar();
                            fgets(a.nome,sizeof(a.nome),stdin);
                            a.nome[strcspn(a.nome,"\n")] ='\0';
                           do{
                                printf("Admissão (DD/MM/AAAA): ");
                                    			scanf("%s",a.admissao);
                                if(validarData(a.admissao)==false){
                                printf("Data inválida!\n");
                                sleep(3);
                                    }
                                     }while(validarData(a.admissao)==false);
                                                            a.admissao[strcspn(a.admissao,"\n")] ='\0';
                                                           do{
                                    printf("Data de Nascimento (DD/MM/AAAA): ");
                                    scanf("%s",a.dtNasc);
                                    if(validarData(a.dtNasc)==false){
                                        printf("Data inválida!\n");
                                        sleep(3);
                                    }
                                }while(validarData(a.dtNasc)==false);
                            a.dtNasc[strcspn(a.dtNasc,"\n")] ='\0';
                            printf("Escolaridade: ");
                            getchar();
                            fgets(a.escolaridade,sizeof(a.escolaridade),stdin);
                            a.escolaridade[strcspn(a.escolaridade,"\n")] ='\0';
                            tbaluno[ida]=a;
                            ida++;
                            printf("\nDeseja continuar cadastrando [s/n]: ");
                            scanf(" %c",&resp);
                        }while((ida<max) && (tolower(resp)=='s'));
                        break;
                    case 2:
                        do{
                           if(idc >= max){
                            printf("Limite máximo de cursos atingido!\n");
                            sleep(3);
                            break;
                        }
                            do{
                                system("clear");
                                printf("codCurso: ");
                                scanf(" %s",c.pk_codCurso);
                                c.pk_codCurso[strcspn(c.pk_codCurso,"\n")] ='\0';
                                if (idc>0) enc=buscar_curso_pk_codCurso(c.pk_codCurso);
                                if (enc==true) {
                                    printf("Código já cadastrado!\n");
                                    sleep(3);
                                }
                            }while(enc==true);
                            printf("Nome do Curso: ");
                            getchar();
                            fgets(c.nome,sizeof(c.nome),stdin);
                            c.nome[strcspn(c.nome,"\n")] ='\0';
                            printf("cargaHoraria: ");
                            scanf("%d",&c.cargaHoraria);
                            printf("Modalidade: ");
                            scanf("%s",c.modalidade);
                            tbcurso[idc]=c;
                            idc++;
                            printf("\nDeseja continuar cadastrando [s/n]: ");
                            scanf(" %c",&resp);
                        }while((idc<max) && (tolower(resp)=='s'));
                        break;
                    case 3:
                        do{
                           if(idt >= max){
                                        printf("Limite máximo de turmas atingido!\n");
                                        sleep(3);
                                        break;
                                    }
                            do{
                                system("clear");
                                printf("Código da Turma: ");
                                scanf(" %s",t.pk_codTurma);
                                t.pk_codTurma[strcspn(t.pk_codTurma,"\n")] ='\0';
                                if (idt>0) enc=buscar_turma_pk_codTurma(t.pk_codTurma);
                                if (enc==true) {
                                    printf("Código já cadastrado!\n");
                                    sleep(3);
                                }
                            }while(enc==true);
                            printf("Nome da Turma: ");
                            getchar();
                            fgets(t.nomeTurma,sizeof(t.nomeTurma),stdin);
                            t.nomeTurma[strcspn(t.nomeTurma,"\n")] ='\0';
                            printf("Quantidade de Alunos: ");
                            scanf("%d",&t.qtdAlunos);
                            printf("Turno: ");
                            scanf("%s",t.turno);
                            tbturma[idt]=t;
                            idt++;
                            printf("\nDeseja continuar cadastrando [s/n]: ");
                            scanf(" %c",&resp);
                        }while((idt<max) && (tolower(resp)=='s'));
                        break;
                    case 4:
                        if ((ida>0)&&(idc>0)&&(idt>0)){
                            do{
                                if(idm >= max){
                                    printf("Limite máximo de matrículas atingido!\n");
                                    sleep(3);
                                    break;
                                }
                                do{
                                    system("clear");
                                    printf("Registro do Aluno: ");
                                    scanf(" %d",&m.pk_ra);
                                    if (idm>0) enc=buscar_matricula_pk_ra(m.pk_ra);
                                    if (enc==true) {
                                        printf("Registro do aluno já foi cadastrado!\n");
                                        sleep(3);
                                    }
                                }while(enc==true);
                                enc_fk=false;
                                do{
                                    system("clear");
                                    printf("CPF: ");
                                    scanf(" %s",m.fk_cpf);
                                    if (ida>0) enc_fk=buscar_aluno_pk_cpf(m.fk_cpf);
                                    if (enc_fk==false) {
                                        printf("CPF não cadastrado!\n");
                                        sleep(3);
                                    }
                                }while(enc_fk==false);
                                enc_fk=false;
                                do{
                                    system("clear");
                                    printf("codTurma: ");
                                    scanf(" %s",m.fk_codTurma);
                                    m.fk_codTurma[strcspn(m.fk_codTurma,"\n")] ='\0';
                                    if (idt>0) enc_fk=buscar_turma_pk_codTurma(m.fk_codTurma);
                                    if (enc_fk==false) {
                                        printf("Código não cadastrado!\n");
                                        sleep(3);
                                    }
                                }while(enc_fk==false);
                                enc_fk=false;
                                do{
                                    system("clear");
                                    printf("codCurso: ");
                                    scanf(" %s",m.fk_codCurso);
                                    m.fk_codCurso[strcspn(m.fk_codCurso,"\n")] ='\0';
                                    if (idc>0) enc_fk=buscar_curso_pk_codCurso(m.fk_codCurso);
                                    if (enc_fk==false) {
                                        printf("Código não cadastrado!\n");
                                        sleep(3);
                                    }
                                }while(enc_fk==false);
                                tbmatricula[idm]=m;
                                idm++;
                                printf("\nDeseja continuar cadastrando [s/n]: ");
                                scanf(" %c",&resp);
                            }while((idt<max) && (tolower(resp)=='s'));
                        }else{
                            printf("Relação de dependência ainda consta sem cadastro\n");
                            sleep(3);
                        }
                        break;
                    default:
                        if (sop!=5) {
                            printf("Opção inválida!");
                            sleep(3);
                        }
                        break;
                }
                break;

            /* ---------- CONSULTAR ---------- */
            case 2:
                subMenu();
                printf("Escolha a opção desejada: ");
                scanf("%d",&sop);
                system("clear");
                switch(sop){
                    case 1:
                        if (ida>0){
                            printf("Exemplo: 000.000.000-00\nCPF: ");
                            scanf(" %s",a.pk_cpf);
                            a.pk_cpf[strcspn(a.pk_cpf,"\n")] ='\0';
                            enc=buscar_aluno_pk_cpf(a.pk_cpf);
                            system("clear");
                            if (enc==true){
                                int i=0;
                                while(strcmp(tbaluno[i].pk_cpf,a.pk_cpf)!=0) i++;
                                printf("CPF: %s ",tbaluno[i].pk_cpf);
                                printf("\nNome: %s ",tbaluno[i].nome);
                                printf("\nAdmissão: %s ",tbaluno[i].admissao);
                                printf("\nData de Nascimento: %s ",tbaluno[i].dtNasc);
                                printf("\nEscolaridade: %s \n",tbaluno[i].escolaridade);
                            }else{
                                printf("Aluno não encontrado!\n");
                            }
                        }else{
                            printf("Cadastre primeiro o(s) aluno(s)!\n");
                        }
                        sleep(4);
                        break;
                    case 2:
                        if (idc>0){
                            printf("codCurso: ");
                            scanf(" %s",c.pk_codCurso);
                            c.pk_codCurso[strcspn(c.pk_codCurso,"\n")] ='\0';
                            enc=buscar_curso_pk_codCurso(c.pk_codCurso);
                            system("clear");
                            if (enc==true){
                                int i=0;
                                while(strcmp(tbcurso[i].pk_codCurso,c.pk_codCurso)!=0) i++;
                                printf("Código do Curso: %s ",tbcurso[i].pk_codCurso);
                                printf("\nNome: %s ",tbcurso[i].nome);
                                printf("\nCarga Horária: %d ",tbcurso[i].cargaHoraria);
                                printf("\nModalidade: %s \n",tbcurso[i].modalidade);
                            }else{
                                printf("Curso não encontrado!\n");
                            }
                        }else{
                            printf("Cadastre primeiro o(s) curso(s)!\n");
                        }
                        sleep(4);
                        break;
                    case 3:
                        if (idt>0){
                            printf("Código da Turma: ");
                            scanf(" %s",t.pk_codTurma);
                            t.pk_codTurma[strcspn(t.pk_codTurma,"\n")] ='\0';
                            enc=buscar_turma_pk_codTurma(t.pk_codTurma);
                            system("clear");
                            if (enc==true){
                                int i=0;
                                while(strcmp(tbturma[i].pk_codTurma,t.pk_codTurma)!=0) i++;
                                printf("Código da Turma: %s ",tbturma[i].pk_codTurma);
                                printf("\nNome da Turma: %s ",tbturma[i].nomeTurma);
                                printf("\nQuantidade de Alunos: %d ",tbturma[i].qtdAlunos);
                                printf("\nTurno: %s \n",tbturma[i].turno);
                            }else{
                                printf("Turma não encontrada!\n");
                            }
                        }else{
                            printf("Cadastre primeiro a(s) turma(s)!\n");
                        }
                        sleep(4);
                        break;
                    case 4:
                        if (idm>0){
                            printf("Registro do Aluno: ");
                            scanf("%d",&m.pk_ra);
                            enc=buscar_matricula_pk_ra(m.pk_ra);
                            system("clear");
                            if (enc==true){
                                int i=0;
                                while(tbmatricula[i].pk_ra!=m.pk_ra) i++;
char nomeAluno[50]="";
char nomeCurso[50]="";
char nomeTurma[50]="";

for(int j=0;j<ida;j++){
    if(strcmp(tbaluno[j].pk_cpf,tbmatricula[i].fk_cpf)==0){
        strcpy(nomeAluno,tbaluno[j].nome);
        break;
    }
}

for(int j=0;j<idc;j++){
    if(strcmp(tbcurso[j].pk_codCurso,tbmatricula[i].fk_codCurso)==0){
        strcpy(nomeCurso,tbcurso[j].nome);
        break;
    }
}

for(int j=0;j<idt;j++){
    if(strcmp(tbturma[j].pk_codTurma,tbmatricula[i].fk_codTurma)==0){
        strcpy(nomeTurma,tbturma[j].nomeTurma);
        break;
    }
}

printf("Registro do Aluno: %d ",tbmatricula[i].pk_ra);
printf("\nCPF do Aluno: %s ",tbmatricula[i].fk_cpf);
printf("\nNome do Aluno: %s ",nomeAluno);

printf("\nCódigo da Turma: %s ",tbmatricula[i].fk_codTurma);
printf("\nNome da Turma: %s ",nomeTurma);

printf("\nCódigo do Curso: %s ",tbmatricula[i].fk_codCurso);
printf("\nNome do Curso: %s \n",nomeCurso);

                            }else{
                                printf("Matrícula não encontrada!\n");
                            }
                        }else{
                            printf("Cadastre primeiro a(s) matricula(s)!\n");
                        }
                        sleep(4);
                        break;
                    default:
                        if (sop!=5) {
                            printf("Opção inválida!");
                            sleep(3);
                        }
                        break;
                }
                break;

            /* ---------- ALTERAR ---------- */
            case 3:
                subMenu();
                printf("Escolha a opção desejada: ");
                scanf("%d",&sop);
                system("clear");
                switch(sop){
                    case 1:
                        if (ida>0){
                            do{
                                printf("Exemplo: 000.000.000-00\nCPF: ");
                                scanf(" %s",a.pk_cpf);
                                a.pk_cpf[strcspn(a.pk_cpf,"\n")] ='\0';
                                enc=buscar_aluno_pk_cpf(a.pk_cpf);
                                if (enc==false){
                                    printf("Aluno não encontrado!\n");
                                    sleep(3);
                                    system("clear");
                                }
                            }while(enc==false);
                            int i=0;
                            while(strcmp(tbaluno[i].pk_cpf,a.pk_cpf)!=0) i++;
                            system("clear");
                            printf("Aluno encontrado:\n");
                            printf("CPF: %s\n",tbaluno[i].pk_cpf);
                            printf("Nome: %s\n",tbaluno[i].nome);
                            printf("Admissão: %s\n",tbaluno[i].admissao);
                            printf("Data de Nascimento: %s\n",tbaluno[i].dtNasc);
                            printf("Escolaridade: %s\n\n",tbaluno[i].escolaridade);
                            printf("Novo Nome do Aluno: ");
                            getchar();
                            fgets(a.nome,sizeof(a.nome),stdin);
                            a.nome[strcspn(a.nome,"\n")] ='\0';
                            strcpy(tbaluno[i].nome,a.nome);
                            printf("Nova Admissão: ");
                            scanf("%s",a.admissao);
                            a.admissao[strcspn(a.admissao,"\n")] ='\0';
                            strcpy(tbaluno[i].admissao,a.admissao);
                            printf("Nova Data de Nascimento: ");
                            scanf("%s",a.dtNasc);
                            a.dtNasc[strcspn(a.dtNasc,"\n")] ='\0';
                            strcpy(tbaluno[i].dtNasc,a.dtNasc);
                            printf("Nova Escolaridade: ");
                            getchar();
                            fgets(a.escolaridade,sizeof(a.escolaridade),stdin);
                            a.escolaridade[strcspn(a.escolaridade,"\n")] ='\0';
                            strcpy(tbaluno[i].escolaridade,a.escolaridade);
                            printf("\nAluno alterado com sucesso!\n");
                            sleep(3);
                        }else{
                            printf("Cadastre primeiro o(s) aluno(s)!\n");
                            sleep(3);
                        }
                        break;
                    case 2:
                        if (idc>0){
                            do{
                                printf("codCurso: ");
                                scanf(" %s",c.pk_codCurso);
                                c.pk_codCurso[strcspn(c.pk_codCurso,"\n")] ='\0';
                                enc=buscar_curso_pk_codCurso(c.pk_codCurso);
                                if (enc==false){
                                    printf("Curso não encontrado!\n");
                                    sleep(3);
                                    system("clear");
                                }
                            }while(enc==false);
                            int i=0;
                            while(strcmp(tbcurso[i].pk_codCurso,c.pk_codCurso)!=0) i++;
                            system("clear");
                            printf("Curso encontrado:\n");
                            printf("Código do Curso: %s\n",tbcurso[i].pk_codCurso);
                            printf("Nome: %s\n",tbcurso[i].nome);
                            printf("Carga Horária: %d\n",tbcurso[i].cargaHoraria);
                            printf("Modalidade: %s\n\n",tbcurso[i].modalidade);
                            printf("Novo Nome do Curso: ");
                            getchar();
                            fgets(c.nome,sizeof(c.nome),stdin);
                            c.nome[strcspn(c.nome,"\n")] ='\0';
                            strcpy(tbcurso[i].nome,c.nome);
                            printf("Nova Carga Horária: ");
                            scanf("%d",&c.cargaHoraria);
                            tbcurso[i].cargaHoraria=c.cargaHoraria;
                            printf("Nova Modalidade: ");
                            scanf("%s",c.modalidade);
                            strcpy(tbcurso[i].modalidade,c.modalidade);
                            printf("\nCurso alterado com sucesso!\n");
                            sleep(3);
                        }else{
                            printf("Cadastre primeiro o(s) curso(s)!\n");
                            sleep(3);
                        }
                        break;
                    case 3:
                        if (idt>0){
                            do{
                                printf("Código da Turma: ");
                                scanf(" %s",t.pk_codTurma);
                                t.pk_codTurma[strcspn(t.pk_codTurma,"\n")] ='\0';
                                enc=buscar_turma_pk_codTurma(t.pk_codTurma);
                                if (enc==false){
                                    printf("Turma não encontrada!\n");
                                    sleep(3);
                                    system("clear");
                                }
                            }while(enc==false);
                            int i=0;
                            while(strcmp(tbturma[i].pk_codTurma,t.pk_codTurma)!=0) i++;
                            system("clear");
                            printf("Turma encontrada:\n");
                            printf("Código da Turma: %s\n",tbturma[i].pk_codTurma);
                            printf("Nome da Turma: %s\n",tbturma[i].nomeTurma);
                            printf("Quantidade de Alunos: %d\n",tbturma[i].qtdAlunos);
                            printf("Turno: %s\n\n",tbturma[i].turno);
                            printf("Novo Nome da Turma: ");
                            getchar();
                            fgets(t.nomeTurma,sizeof(t.nomeTurma),stdin);
                            t.nomeTurma[strcspn(t.nomeTurma,"\n")] ='\0';
                            strcpy(tbturma[i].nomeTurma,t.nomeTurma);
                            printf("Nova Quantidade de Alunos: ");
                            scanf("%d",&t.qtdAlunos);
                            tbturma[i].qtdAlunos=t.qtdAlunos;
                            printf("Novo Turno: ");
                            scanf("%s",t.turno);
                            strcpy(tbturma[i].turno,t.turno);
                            printf("\nTurma alterada com sucesso!\n");
                            sleep(3);
                        }else{
                            printf("Cadastre primeiro a(s) turma(s)!\n");
                            sleep(3);
                        }
                        break;
                    case 4:
                        if (idm>0){
                            do{
                                printf("Registro do Aluno: ");
                                scanf("%d",&m.pk_ra);
                                enc=buscar_matricula_pk_ra(m.pk_ra);
                                if (enc==false){
                                    printf("Matrícula não encontrada!\n");
                                    sleep(3);
                                    system("clear");
                                }
                            }while(enc==false);
                            int i=0;
                            while(tbmatricula[i].pk_ra!=m.pk_ra) i++;
                            system("clear");
                            printf("Matrícula encontrada:\n");
                            printf("Registro do Aluno: %d\n",tbmatricula[i].pk_ra);
                            printf("CPF do Aluno: %s\n",tbmatricula[i].fk_cpf);
                            printf("Código da Turma: %s\n",tbmatricula[i].fk_codTurma);
                            printf("Código do Curso: %s\n\n",tbmatricula[i].fk_codCurso);
                            do{
                                printf("Novo CPF do Aluno: ");
                                scanf(" %s",m.fk_cpf);
                                m.fk_cpf[strcspn(m.fk_cpf,"\n")] ='\0';
                                enc_fk=buscar_aluno_pk_cpf(m.fk_cpf);
                                if (enc_fk==false){
                                    printf("CPF não cadastrado!\n");
                                    sleep(3);
                                }
                            }while(enc_fk==false);
                            strcpy(tbmatricula[i].fk_cpf,m.fk_cpf);
                            do{
                                printf("Novo codTurma: ");
                                scanf(" %s",m.fk_codTurma);
                                m.fk_codTurma[strcspn(m.fk_codTurma,"\n")] ='\0';
                                enc_fk=buscar_turma_pk_codTurma(m.fk_codTurma);
                                if (enc_fk==false){
                                    printf("Código não cadastrado!\n");
                                    sleep(3);
                                }
                            }while(enc_fk==false);
                            tbmatricula[i].fk_codTurma[0]='\0';
                            strcpy(tbmatricula[i].fk_codTurma,m.fk_codTurma);
                            do{
                                printf("Novo codCurso: ");
                                scanf(" %s",m.fk_codCurso);
                                m.fk_codCurso[strcspn(m.fk_codCurso,"\n")] ='\0';
                                enc_fk=buscar_curso_pk_codCurso(m.fk_codCurso);
                                if (enc_fk==false){
                                    printf("Código não cadastrado!\n");
                                    sleep(3);
                                }
                            }while(enc_fk==false);
                            tbmatricula[i].fk_codCurso[0]='\0';
                            strcpy(tbmatricula[i].fk_codCurso,m.fk_codCurso);
                            printf("\nMatrícula alterada com sucesso!\n");
                            sleep(3);
                        }else{
                            printf("Cadastre primeiro a(s) matricula(s)!\n");
                            sleep(3);
                        }
                        break;
                    default:
                        if (sop!=5) {
                            printf("Opção inválida!");
                            sleep(3);
                        }
                        break;
                }
                break;

            /* ---------- EXCLUIR ---------- */
            case 4:
                subMenu();
                printf("Escolha a opção desejada: ");
                scanf("%d",&sop);
                system("clear");
                switch(sop){
                    case 1:
                        if (ida>0){
                            do{
                                printf("Exemplo: 000.000.000-00\nCPF: ");
                                scanf(" %s",a.pk_cpf);
                                a.pk_cpf[strcspn(a.pk_cpf,"\n")] ='\0';
                                enc=buscar_aluno_pk_cpf(a.pk_cpf);
                                if (enc==false){
                                    printf("Aluno não encontrado!\n");
                                    sleep(3);
                                    system("clear");
                                }
                            }while(enc==false);
                            _Bool temMatricula=false;
                            for(int j=0;j<idm;j++){
                                if(strcmp(tbmatricula[j].fk_cpf,a.pk_cpf)==0){
                                    temMatricula=true;
                                }
                            }
                            if (temMatricula==true){
                                printf("Não é possível excluir: aluno possui matrícula vinculada!\n");
                                sleep(3);
                            }else{
                                int i=0;
                                while(strcmp(tbaluno[i].pk_cpf,a.pk_cpf)!=0) i++;
                                for(int j=i;j<ida-1;j++){
                                    tbaluno[j]=tbaluno[j+1];
                                }
                                ida--;
                                printf("Aluno excluído com sucesso!\n");
                                sleep(3);
                            }
                        }else{
                            printf("Cadastre primeiro o(s) aluno(s)!\n");
                            sleep(3);
                        }
                        break;
                    case 2:
                        if (idc>0){
                            do{
                                printf("codCurso: ");
                                scanf(" %s",c.pk_codCurso);
                                c.pk_codCurso[strcspn(c.pk_codCurso,"\n")] ='\0';
                                enc=buscar_curso_pk_codCurso(c.pk_codCurso);
                                if (enc==false){
                                    printf("Curso não encontrado!\n");
                                    sleep(3);
                                    system("clear");
                                }
                            }while(enc==false);
                            _Bool temMatricula=false;
                            for(int j=0;j<idm;j++){
                                if(strcmp(tbmatricula[j].fk_codCurso,c.pk_codCurso)==0){
                                    temMatricula=true;
                                }
                            }
                            if (temMatricula==true){
                                printf("Não é possível excluir: curso possui matrícula vinculada!\n");
                                sleep(3);
                            }else{
                                int i=0;
                                while(strcmp(tbcurso[i].pk_codCurso,c.pk_codCurso)!=0) i++;
                                for(int j=i;j<idc-1;j++){
                                    tbcurso[j]=tbcurso[j+1];
                                }
                                idc--;
                                printf("Curso excluído com sucesso!\n");
                                sleep(3);
                            }
                        }else{
                            printf("Cadastre primeiro o(s) curso(s)!\n");
                            sleep(3);
                        }
                        break;
                    case 3:
                        if (idt>0){
                            do{
                                printf("Código da Turma: ");
                                scanf(" %s",t.pk_codTurma);
                                t.pk_codTurma[strcspn(t.pk_codTurma,"\n")] ='\0';
                                enc=buscar_turma_pk_codTurma(t.pk_codTurma);
                                if (enc==false){
                                    printf("Turma não encontrada!\n");
                                    sleep(3);
                                    system("clear");
                                }
                            }while(enc==false);
                            _Bool temMatricula=false;
                            for(int j=0;j<idm;j++){
                                if(strcmp(tbmatricula[j].fk_codTurma,t.pk_codTurma)==0){
                                    temMatricula=true;
                                }
                            }
                            if (temMatricula==true){
                                printf("Não é possível excluir: turma possui matrícula vinculada!\n");
                                sleep(3);
                            }else{
                                int i=0;
                                while(strcmp(tbturma[i].pk_codTurma,t.pk_codTurma)!=0) i++;
                                for(int j=i;j<idt-1;j++){
                                    tbturma[j]=tbturma[j+1];
                                }
                                idt--;
                                printf("Turma excluída com sucesso!\n");
                                sleep(3);
                            }
                        }else{
                            printf("Cadastre primeiro a(s) turma(s)!\n");
                            sleep(3);
                        }
                        break;
                    case 4:
                        if (idm>0){
                            do{
                                printf("Registro do Aluno: ");
                                scanf("%d",&m.pk_ra);
                                enc=buscar_matricula_pk_ra(m.pk_ra);
                                if (enc==false){
                                    printf("Matrícula não encontrada!\n");
                                    sleep(3);
                                    system("clear");
                                }
                            }while(enc==false);
                            int i=0;
                            while(tbmatricula[i].pk_ra!=m.pk_ra) i++;
                            for(int j=i;j<idm-1;j++){
                                tbmatricula[j]=tbmatricula[j+1];
                            }
                            idm--;
                            printf("Matrícula excluída com sucesso!\n");
                            sleep(3);
                        }else{
                            printf("Cadastre primeiro a(s) matricula(s)!\n");
                            sleep(3);
                        }
                        break;
                    default:
                        if (sop!=5) {
                            printf("Opção inválida!");
                            sleep(3);
                        }
                        break;
                }
                break;

            /* ---------- ORDENAR ---------- */
            case 5:
                system("clear");
                submenuOrdenar();
                printf("Escolha a opção desejada: ");
                scanf("%d",&sop);
                system("clear");
                int idop=sop;
                switch(idop){
                    case 1 ... 2:
                        subMenu();
                        printf("Escolha a opção desejada: ");
                        scanf("%d",&sop);
                        int entidade = sop;
                        switch(entidade){
                            case 1 ... 4:
                                submenuOpcaoOrdenar(entidade);
                                printf("Escolha a opção desejada: ");
                                scanf("%d",&sop);
                                if (sop>0 && sop<3){
                                    ordenar(idop,entidade,sop);
                                    printf("Lista ordenada com sucesso! \n");
                                }else{
                                    if (sop!=3) printf("Opção inválida!\n");
                                }
                                if (sop!=3) sleep(3);
                                break;
                        }
                        break;
                    default:
                        if (sop!=3) {
                            printf("Opção inválida!");
                            sleep(3);
                        }
                        break;
                }
                break;

            /* ---------- IMPRIMIR ---------- */
             case 6:
                        printf("***********************************\n");
                        printf("*           IMPRIMIR             *\n");
                        printf("***********************************\n");
                        printf(" 1 - ALUNO \n");
                        printf(" 2 - CURSO \n");
                        printf(" 3 - TURMA \n");
                        printf(" 4 - MATRICULA \n");
                        printf(" 5 - RELATORIO GERAL \n");
                        printf("***********************************\n\n");
                    
                        printf("Escolha a opção desejada: ");
                        scanf("%d",&sop);
                    
                        if ((sop>0)&&(sop<5)){
                            imprimir(sop);
                            sleep(5);
                        }
                        else if(sop==5){
                            relatorioGeral();
                            sleep(8);
                        }
                    
                        break;
                    
                            }
                        }while(op!=7);
                        system("clear");
                        printf("Sistema finalizado com sucesso!");
                    }
                    
