# SEL0433 - Aplicação de Microprocessadores
## Projeto 2: Aferidor de Temperatura de Forno Industrial

**Autores:**
* Kaio Esdras Lopes de Souza - 14655167
* Marcus Vinicius Delatore Filho - 14670216

### 1. Introdução e Descrição do Projeto
Este repositório contém a entrega final do Projeto 2 da disciplina SEL0433. O objetivo do projeto foi desenvolver um firmware em linguagem C para o microcontrolador PIC18F4550 capaz de monitorar a temperatura e o tempo de um forno industrial. 

O sistema foi simulado no software SimulIDE e programado utilizando a IDE MikroC PRO for PIC. As principais funcionalidades implementadas incluem:
* **Seleção de Tempo:** Dois botões permitem selecionar uma aferição de curta duração (10 segundos) ou longa duração (60 segundos), utilizando os recursos de interrupção externa (INT0 e INT1).
* **Contagem Regressiva:** Implementada utilizando os temporizadores TMR0 (base de tempo de 1s para o tempo longo) e TMR1 (base de tempo de 250ms para o tempo curto).
* **Medição de Temperatura:** O módulo ADC do PIC18F foi configurado (com Vref externa de 1V) para ler a tensão de um potenciômetro emulando o sensor LM35 na faixa de $0^{\circ}C$ a $100^{\circ}C$. 
* **Indicador Visual:** Um LED acende automaticamente caso a temperatura lida ultrapasse $50^{\circ}C$.
* **Display LCD:** Exibe o modo selecionado, a contagem regressiva em tempo real e a temperatura formatada em graus Celsius sem o uso de variáveis tipo `float` para otimização de memória.

### 2. Resultados e Discussão
A simulação funcional atendeu a todos os requisitos propostos. A compilação do código ocorreu sem erros no MikroC. 

Durante os testes no SimulIDE, notou-se que o potenciômetro apresentou uma sensibilidade alta durante a variação da leitura analógica. Apesar disso, a conversão matemática da temperatura e o funcionamento integrado dos temporizadores se comportaram exatamente conforme o esperado, apresentando valores coerentes no display. Ocorreram apenas pequenos atrasos (bugs visuais) na atualização de caracteres do display LCD, que foram mitigados no código desabilitando temporariamente as chaves de interrupção global (`GIE_bit`) no momento da escrita na tela.

### 3. Imagens de Compilação e Execução

**Seleção de Tempo (Standby):**
![Seleção de Tempo](Projeto2.png)

**Simulação em Execução (Contagem e Temperatura):**
![Simulação Funcionando](Projeto2_funcionando.png)

**Compilação no MikroC:**
![Código Compilado](Código_compilado.jpg)
