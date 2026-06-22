//Entrega Final
// Kaio Esdras Lopes de Souza - 14655167
// Marcus Vinicius Delatore Filho - 14670216

// Conexões LCD
sbit LCD_RS at LATD4_bit;
sbit LCD_EN at LATD5_bit;
sbit LCD_D4 at LATD0_bit;
sbit LCD_D5 at LATD1_bit;
sbit LCD_D6 at LATD2_bit;
sbit LCD_D7 at LATD3_bit;

sbit LCD_RS_Direction at TRISD4_bit;
sbit LCD_EN_Direction at TRISD5_bit;
sbit LCD_D4_Direction at TRISD0_bit;
sbit LCD_D5_Direction at TRISD1_bit;
sbit LCD_D6_Direction at TRISD2_bit;
sbit LCD_D7_Direction at TRISD3_bit;

// Variáveis globais voláteis para segurança na memória das interrupções
volatile int tempo_restante = 0;
volatile short modo_selecionado = 0;
volatile short contando = 0;
volatile int contador_auxiliar = 0;
volatile short atualiza_display = 1;

void interrupt() {
    // BOTÃO 1: Tempo Longo 60s (RB0 / INT0)
    if (INT0IF_bit) {
        // Confirma a leitura física do pino para ignorar ruído do simulador
        if (!contando && RB0_bit == 0) {
            modo_selecionado = 2;
            tempo_restante = 60;
            atualiza_display = 1;
        }
        INT0IF_bit = 0;
    }

    // BOTÃO 2: Tempo Curto 10s (RB1 / INT1)
    if (INT1IF_bit) {
        if (!contando && RB1_bit == 0) {
            modo_selecionado = 1;
            tempo_restante = 10;
            atualiza_display = 1;
        }
        INT1IF_bit = 0;
    }

    // BOTÃO 3: Start (RB2 / INT2)
    if (INT2IF_bit) {
        if (modo_selecionado > 0 && !contando && RB2_bit == 0) {
            contando = 1;
            contador_auxiliar = 0;
            atualiza_display = 1;

            if (modo_selecionado == 1) {
                TMR1H = 0x0B; TMR1L = 0xDC;
                T1CON = 0x31;
                TMR1IE_bit = 1;
            } else if (modo_selecionado == 2) {
                TMR0H = 0x0B; TMR0L = 0xDC;
                T0CON = 0x84;
                TMR0IE_bit = 1;
            }
        }
        INT2IF_bit = 0;
    }

    // Timer0 (1 segundo)
    if (TMR0IF_bit && TMR0IE_bit) {
        TMR0H = 0x0B; TMR0L = 0xDC;
        if (tempo_restante > 0) tempo_restante--;
        atualiza_display = 1;
        TMR0IF_bit = 0;
    }

    // Timer1 (250ms)
    if (TMR1IF_bit && TMR1IE_bit) {
        TMR1H = 0x0B; TMR1L = 0xDC;
        contador_auxiliar++;
        atualiza_display = 1;
        if (contador_auxiliar >= 4) {
            contador_auxiliar = 0;
            if (tempo_restante > 0) tempo_restante--;
        }
        TMR1IF_bit = 0;
    }
}

void main() {
    unsigned int leitura_adc;
    unsigned long temp_calc;
    char txt_temp[10];
    char txt_tempo[10];

    // Desativa comparadores
    CMCON = 0x07;

    TRISA = 0xFF;
    TRISB = 0xFF;
    TRISC.RC0 = 0;
    PORTC.RC0 = 0;

    // Interrupções em borda de descida
    INTEDG0_bit = 0;
    INTEDG1_bit = 0;
    INTEDG2_bit = 0;

    INT0IF_bit = 0;
    INT1IF_bit = 0;
    INT2IF_bit = 0;

    // Habilita interrupções de botões
    INT0IE_bit = 1;
    INT1IE_bit = 1;
    INT2IE_bit = 1;

    GIE_bit = 1;
    PEIE_bit = 1;

    // Timers começam desligados
    TMR0IE_bit = 0;
    TMR1IE_bit = 0;

    Lcd_Init();
    Lcd_Cmd(_LCD_CLEAR);
    Lcd_Cmd(_LCD_CURSOR_OFF);

    // Inicialização do ADC
    ADC_Init();
    ADCON1 = 0x1B;

    while(1) {
        if (atualiza_display) {
            atualiza_display = 0;

            if (contando) {
                // Leitura do ADC utilizando ADC_Get_Sample
                leitura_adc = ADC_Get_Sample(0);
                temp_calc = ((unsigned long)leitura_adc * 1000) / 1023;

                // Liga LED se superior a 50ºC
                if (temp_calc > 500) PORTC.RC0 = 1;
                else PORTC.RC0 = 0;

                // Formatação matemática sem utilização de float
                if (temp_calc >= 1000) {
                    txt_temp[0] = '1'; txt_temp[1] = '0'; txt_temp[2] = '0';
                    txt_temp[3] = '.'; txt_temp[4] = '0'; txt_temp[5] = 223; txt_temp[6] = 'C'; txt_temp[7] = '\0';
                } else {
                    txt_temp[0] = (temp_calc / 100) + '0';
                    txt_temp[1] = ((temp_calc / 10) % 10) + '0';
                    txt_temp[2] = '.';
                    txt_temp[3] = (temp_calc % 10) + '0';
                    txt_temp[4] = 223;
                    txt_temp[5] = 'C';
                    txt_temp[6] = '\0';
                }

                txt_tempo[0] = (tempo_restante / 10) + '0';
                txt_tempo[1] = (tempo_restante % 10) + '0';
                txt_tempo[2] = 's';
                txt_tempo[3] = '\0';
            }

            // Desativa as interrupções globais temporariamente para a tela não bugar
            GIE_bit = 0;

            if (!contando) {
                Lcd_Out(1, 1, "Selecione tempo ");
                if (modo_selecionado == 1) Lcd_Out(2, 1, "Curto: 10s      ");
                else if (modo_selecionado == 2) Lcd_Out(2, 1, "Longo: 60s      ");
                else Lcd_Out(2, 1, "                ");
            } else {
                Lcd_Out(1, 1, "Temp: ");
                Lcd_Out(1, 7, txt_temp);
                Lcd_Out(1, 14, "   "); // Substitui caracteres anteriores

                Lcd_Out(2, 1, "Faltam: ");
                Lcd_Out(2, 9, txt_tempo);
                Lcd_Out(2, 12, "     "); // Substitui caracteres anteriores
            }

            // Religa as interrupções de hardware
            GIE_bit = 1;

            // Fim da medição
            if (contando && tempo_restante <= 0) {
                contando = 0;
                modo_selecionado = 0;
                TMR0IE_bit = 0;
                TMR1IE_bit = 0;
                T0CON = 0x00;
                T1CON = 0x00;
                PORTC.RC0 = 0;
                atualiza_display = 1;
            }
        }
    }
}