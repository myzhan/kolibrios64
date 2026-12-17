; The language index follows common/setup-languages.inc. Each record starts
; with the offset from Monday, then 36 NUL-terminated UTF-8 strings.
CAL_WORDS = 36
macro cal_text x,y,color,index
        mov     edi,x
        mov     esi,y
        mov     edx,color
        mov     rcx,[words+(index)*8]
        call    draw_text
end macro

read_language:
        mov     edi,SYSTEM_SETUP
        mov     esi,SETUP_GET
        mov     eax,SYS_SYSTEM
        syscall
        movzx   eax,al
        cmp     eax,SETUP_LANGUAGE_COUNT
        jb      .valid
        xor     eax,eax
.valid:
        lea     rsi,[languages]
        mov     rsi,[rsi+rax*8]
        lodsb
        mov     [week_offset],al
        lea     rdi,[words]
        mov     ecx,CAL_WORDS
.word:
        mov     rax,rsi
        stosq
.next:
        lodsb
        test    al,al
        jnz     .next
        loop    .word
        ret

languages dq .en,.fi,.de,.ru,.fr,.et,.es,.it
.en db 1
    db 'January',0,'February',0,'March',0,'April',0,'May',0,'June',0
    db 'July',0,'August',0,'September',0,'October',0,'November',0,'December',0
    db 'Sun',0,'Mon',0,'Tue',0,'Wed',0,'Thu',0,'Fri',0,'Sat',0
    db 'Prev month',0,'Next month',0,'Today',0,'New style',0,'Flat style',0
    db 'Set date',0,'Edit time',0,'Apply',0,'Cancel',0
    db 'Set the system date to the selected day?',0
    db 'TAB Focus  ARROWS Move  CTRL+F1..F12 Month  HOME Today  ESC Close',0
    db 'ENTER Apply changes     ESC Cancel',0,'System clock updated.',0
    db 'The system clock accepts years 1900 to 2199.',0
    db 'Could not access the system clock.',0,'Time unavailable',0,'Date unavailable',0
.fi db 1
    db 'Tammikuu',0,'Helmikuu',0,'Maaliskuu',0,'Huhtikuu',0,'Toukokuu',0,'Kesäkuu',0
    db 'Heinäkuu',0,'Elokuu',0,'Syyskuu',0,'Lokakuu',0,'Marraskuu',0,'Joulukuu',0
    db 'Su',0,'Ma',0,'Ti',0,'Ke',0,'To',0,'Pe',0,'La',0
    db 'Edellinen',0,'Seuraava',0,'Tänään',0,'Uusi tyyli',0,'Litteä',0
    db 'Aseta pvm',0,'Aseta aika',0,'Käytä',0,'Peru',0
    db 'Asetetaanko valittu päivämäärä?',0
    db 'TAB Kohde  NUOLET Siirry  CTRL+F1..F12 Kuukausi  HOME Tänään  ESC Sulje',0
    db 'ENTER Käytä muutoksia     ESC Peru',0,'Kello päivitetty.',0
    db 'Sallitut vuodet ovat 1900-2199.',0
    db 'Kelloa ei voi käyttää.',0,'Ei aikaa',0,'Ei päivämäärää',0
.de db 1
    db 'Januar',0,'Februar',0,'März',0,'April',0,'Mai',0,'Juni',0
    db 'Juli',0,'August',0,'September',0,'Oktober',0,'November',0,'Dezember',0
    db 'So',0,'Mo',0,'Di',0,'Mi',0,'Do',0,'Fr',0,'Sa',0
    db 'Vormonat',0,'Folgemonat',0,'Heute',0,'Neuer Stil',0,'Flach',0
    db 'Datum',0,'Uhr stellen',0,'Setzen',0,'Abbruch',0
    db 'Systemdatum auf den gewählten Tag setzen?',0
    db 'TAB Feld  PFEILE Auswahl  STRG+F1..F12 Monat  POS1 Heute  ESC Ende',0
    db 'ENTER Übernehmen     ESC Abbrechen',0,'Systemuhr aktualisiert.',0
    db 'Zulässige Jahre sind 1900 bis 2199.',0
    db 'Zugriff auf die Uhr fehlgeschlagen.',0,'Keine Uhrzeit',0,'Kein Datum',0
.ru db 0
    db 'Январь',0,'Февраль',0,'Март',0,'Апрель',0,'Май',0,'Июнь',0
    db 'Июль',0,'Август',0,'Сентябрь',0,'Октябрь',0,'Ноябрь',0,'Декабрь',0
    db 'Пн',0,'Вт',0,'Ср',0,'Чт',0,'Пт',0,'Сб',0,'Вс',0
    db 'Пред. месяц',0,'След. месяц',0,'Сегодня',0,'Новый стиль',0,'Плоский',0
    db 'Дата',0,'Время',0,'Задать',0,'Отмена',0
    db 'Установить выбранную дату?',0
    db 'TAB Поле  СТРЕЛКИ Выбор  CTRL+F1..F12 Месяц  HOME Сегодня  ESC Выход',0
    db 'ENTER Применить     ESC Отмена',0,'Системные часы обновлены.',0
    db 'Допустимы годы с 1900 по 2199.',0
    db 'Нет доступа к системным часам.',0,'Нет времени',0,'Нет даты',0
.fr db 1
    db 'Janvier',0,'Février',0,'Mars',0,'Avril',0,'Mai',0,'Juin',0
    db 'Juillet',0,'Août',0,'Septembre',0,'Octobre',0,'Novembre',0,'Décembre',0
    db 'Dim',0,'Lun',0,'Mar',0,'Mer',0,'Jeu',0,'Ven',0,'Sam',0
    db 'Mois préc.',0,'Mois suivant',0,"Aujourd'hui",0,'Relief',0,'Plat',0
    db 'Date',0,'Heure',0,'Valider',0,'Annuler',0
    db 'Appliquer cette date au système ?',0
    db "TAB Champ  FLÈCHES  CTRL+F1..F12 Mois  HOME Aujourd'hui  ESC Quitter",0
    db 'ENTER Valider     ESC Annuler',0,'Horloge mise à jour.',0
    db 'Années autorisées de 1900 à 2199.',0
    db 'Horloge inaccessible.',0,'Heure indisponible',0,'Date indisponible',0
.et db 0
    db 'Jaanuar',0,'Veebruar',0,'Märts',0,'Aprill',0,'Mai',0,'Juuni',0
    db 'Juuli',0,'August',0,'September',0,'Oktoober',0,'November',0,'Detsember',0
    db 'Esm',0,'Tei',0,'Kol',0,'Nel',0,'Ree',0,'Lau',0,'Püh',0
    db 'Eelmine kuu',0,'Järgmine kuu',0,'Täna',0,'Uus stiil',0,'Lame',0
    db 'Kuupäev',0,'Kellaaeg',0,'Muuda',0,'Loobu',0
    db 'Kas määrata valitud kuupäev?',0
    db 'TAB Väli  NOOLED Vali  CTRL+F1..F12 Kuu  HOME Täna  ESC Sulge',0
    db 'ENTER Kinnita     ESC Loobu',0,'Kell on uuendatud.',0
    db 'Lubatud on aastad 1900 kuni 2199.',0
    db 'Kell pole saadaval.',0,'Aeg puudub',0,'Kuupäev puudub',0
.es db 0
    db 'Enero',0,'Febrero',0,'Marzo',0,'Abril',0,'Mayo',0,'Junio',0
    db 'Julio',0,'Agosto',0,'Septiembre',0,'Octubre',0,'Noviembre',0,'Diciembre',0
    db 'Lun',0,'Mar',0,'Mié',0,'Jue',0,'Vie',0,'Sáb',0,'Dom',0
    db 'Mes anterior',0,'Mes próximo',0,'Hoy',0,'Relieve',0,'Plano',0
    db 'Fecha',0,'Hora',0,'Fijar',0,'Anular',0
    db '¿Usar la fecha seleccionada en el sistema?',0
    db 'TAB Campo  FLECHAS Mover  CTRL+F1..F12 Mes  HOME Hoy  ESC Salir',0
    db 'ENTER Aplicar     ESC Cancelar',0,'Reloj actualizado.',0
    db 'Se admiten años de 1900 a 2199.',0
    db 'No se puede acceder al reloj.',0,'Hora no disponible',0,'Fecha no disponible',0
.it db 1
    db 'Gennaio',0,'Febbraio',0,'Marzo',0,'Aprile',0,'Maggio',0,'Giugno',0
    db 'Luglio',0,'Agosto',0,'Settembre',0,'Ottobre',0,'Novembre',0,'Dicembre',0
    db 'Dom',0,'Lun',0,'Mar',0,'Mer',0,'Gio',0,'Ven',0,'Sab',0
    db 'Mese prec.',0,'Mese succ.',0,'Oggi',0,'Rilievo',0,'Piatto',0
    db 'Data',0,'Ora',0,'Salva',0,'Annulla',0
    db 'Impostare la data selezionata?',0
    db 'TAB Campo  FRECCE Sposta  CTRL+F1..F12 Mese  HOME Oggi  ESC Esci',0
    db 'ENTER Salva     ESC Annulla',0,'Orologio aggiornato.',0
    db 'Anni validi da 1900 a 2199.',0
    db 'Orologio non accessibile.',0,'Ora non disponibile',0,'Data non disponibile',0
