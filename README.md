# relogino_ir

O projeto Relogino IR é um sistema integrado baseado em Arduino que combina três funções principais: relógio digital ajustável, termômetro com sensor NTC e controle remoto de dispositivos elétricos por infravermelho.

A ideia surgiu da união entre dois projetos distintos — um relógio com termômetro NTC e um controle de relé via Bluetooth — que foram adaptados para um único circuito, utilizando agora um receptor IR e um controle remoto universal. O resultado é um painel compacto que exibe a hora e a temperatura em tempo real e permite o controle de dois relés para acionar equipamentos domésticos como lâmpadas, ventiladores, luminárias entre outros aparelhos eletrônicos CC ou AC.

## Funcionalidades

Exibição de hora e temperatura no display LCD 16x2

Ajuste de hora e minutos pelos botões do shield ou pelo controle remoto

Leitura de temperatura ambiente em tempo real através de um termistor NTC de 10k

Controle de dois canais do módulo relé via controle remoto

Acionamento do LED de lanterna no shield pelo controle IR ou botão SELECT

Atualização automática do relógio a cada minuto usando a função millis()

## Hardware utilizado

Arduino Uno

LCD Keypad Shield (display 16x2 com 5 botões)

Termistor NTC 10k

Resistência de 10k (divisor para o termistor)

Módulo receptor IR (ex: VS1838B)

Módulo de relés de 2 canais

Jumpers e protoboard

## Ligações principais

Componente           Pino no Arduino	                  Descrição
LCD Shield	         Pinos padrão (8, 9, 4, 5, 6, 7)	  Controle do display
Botões do Shield	 A0                                   Leitura analógica dos cinco botões
Termistor NTC	     A5	                                  Leitura da temperatura
Receptor IR	         A4	                                  Recepção dos comandos do controle remoto
Relé	             A2, A3                               Canal 1, 2 (ex: ventilador)
LED Lanterna	     10	                                  Controle da luz do display

## Bibliotecas utilizadas

LiquidCrystal.h — Controle do display LCD

Thermistor.h e NTC_Thermistor.h — Leitura da temperatura pelo sensor NTC

IRremote.hpp — Recepção e decodificação dos sinais infravermelhos

## Funcionamento geral

O sistema inicializa o display e configura os pinos de entrada e saída para o termistor, os relés e o receptor IR. O relógio é atualizado automaticamente a cada 60 segundos, e o tempo pode ser ajustado manualmente pelos botões físicos do shield ou remotamente.

O controle remoto também permite ligar ou desligar a lanterna do display e alternar o estado de cada relé. Os comandos IR são lidos e interpretados pela biblioteca IRremote, e cada botão tem um código hexadecimal definido no programa.

O termistor faz a leitura contínua da temperatura ambiente e exibe o valor em graus Celsius no display. Todo o funcionamento é mantido com base no temporizador interno do Arduino, sem necessidade de módulo RTC externo.

## Estrutura do código

O programa é dividido em funções principais:

loop() — Atualiza o relógio, exibe as informações no display e lê os comandos dos botões e do controle remoto.

mostrarLCD() — Atualiza o display com hora, temperatura e status.

lerBotao() — Interpreta a leitura analógica do shield e identifica qual botão foi pressionado.

controle_remoto() — Lê e executa os comandos recebidos pelo controle IR.

## Projeto complementar

Os códigos hexadecimais dos botões utilizados no controle remoto podem variar conforme o modelo do controle.
Para identificar e mapear corretamente os códigos do seu controle, utilize o projeto *scanner_ir*, que realiza a leitura automática e exibe os valores via Serial Monitor. Esse projeto serve como ferramenta auxiliar para personalizar o Relogino IR com qualquer controle infravermelho disponível.

## Possibilidades de expansão

O código pode ser facilmente adaptado para:

Uso de módulo RTC (como DS1307 ou DS3231) para maior precisão.

Controle de mais canais de relé ou integração com sensores adicionais.

Exibição de outras informações no display, como status de conexão ou umidade ambiente.

## Observações

O projeto foi desenvolvido com foco em simplicidade e reprodutibilidade. Todos os componentes utilizados são de baixo custo e podem ser encontrados em kits básicos de Arduino. É uma boa base para experimentos de automação doméstica e integração entre sensores, atuadores e controle remoto por infravermelho.