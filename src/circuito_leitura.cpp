#include <Servo.h> // Biblioteca para controlar o servo motor

// --- MAPEAMENTO DE PINOS DO ARDUINO ---
const byte botaoPin = 2;          // Botao liga/desliga do sistema (com pull-up interno)
const byte inclinacaoPin = 3;     // Sensor de inclinacao (com pull-up interno)
const byte ledRPin = 5;           // Pino PWM do canal Vermelho (R) do LED RGB
const byte ledBPin = 6;           // Pino PWM do canal Azul (B) do LED RGB
const byte movimentoPin = 7;      // Sensor de movimento (ex.: PIR)
const byte servoPin = 8;          // Pino de sinal do servo motor (porta-objetos)
const byte ledGPin = 9;           // Pino PWM do canal Verde (G) do LED RGB
const byte buzzerPin = 10;        // Pino do buzzer para alertas sonoros
const byte fotoresistorPin = A2;  // Entrada analogica do LDR (sensor de luminosidade)
const byte potenciometroPin = A3; // Entrada analogica do potenciometro fisico

// --- CONSTANTES DE CONFIGURACAO E REGRAS DO JOGO ---
const byte ajusteExtraPin = A1;     // Reservado para ajuste extra (nao utilizado no codigo atual)
const int MAX_JOGADORES = 10;       // Limite maximo de jogadores no ranking da sessao
const int PONTOS_POR_LIVRO = 100;   // Pontos base ganhos por livro lido
const int BONUS_META_LIVROS = 5;    // Quantidade minima de livros para ganhar bonus de pontos

// --- ESTRUTURAS DO RANKING E PONTUACAO ---
String rankingNomes[MAX_JOGADORES];   // Nomes dos jogadores registrados
int rankingLivros[MAX_JOGADORES];   // Quantidade de livros de cada jogador
int rankingPontos[MAX_JOGADORES];   // Pontuacao total de cada jogador
int totalJogadoresSessao = 0;       // Contador de jogadores ja inseridos no ranking
int pontosAtual = 0;                // Pontos acumulados pelo jogador na rodada atual

// --- CALIBRACAO E FILTRO DE SENSORES ANALOGICOS ---
bool sistemaCalibrado = false;      // Indica se os valores base ja foram medidos
int baselineLuz = 0;                // Valor base de luminosidade medido na calibracao
int baselinePot = 0;                // Valor base do potenciometro medido na calibracao
float luzFiltrada = 0.0;            // Valor suavizado do fotoresistor (filtro passa-baixa)
float potFiltrada = 0.0;            // Valor suavizado do potenciometro (filtro passa-baixa)
const float ALPHA_FILTRO = 0.25;    // Peso da leitura nova no filtro (0.25 = mais suavizacao)

// --- CONTROLE VIA SERIAL / SIMULACAO DE BLUETOOTH ---
bool usarBluetooth = false;         // true = usa limite enviado pela Serial; false = potenciometro fisico
int limiteBluetooth = 0;            // Limite de luminosidade definido via comando 'P'

// --- ESTADO GERAL DO SISTEMA ---
bool sistemaLigado = false;        // Controla se o sistema esta ativo ou em espera
int estadoAnteriorBotao = HIGH;     // Guarda ultima leitura do botao para detectar clique

Servo portaObjetos;                 // Objeto que representa o servo motor da porta-objetos

// --- VARIAVEIS DA RODADA E RECORDE ---
int numeroJogadores = 0;            // Quantidade de leitores restantes na rodada
int livrosAtual = 0;                // Livros registrados pelo jogador atual
bool rodadaAtiva = false;           // Indica se o loop de leitura do jogador esta rodando

String jogadorAtual = "";           // Nome do leitor da vez
String melhorJogador = "-";         // Nome do lider atual em livros
int melhorPontuacao = 0;            // Maior quantidade de livros registrada na sessao

unsigned long ultimoAvisoLuz = 0;   // Timestamp do ultimo alerta de pouca luz (evita spam)

void setup() {
  Serial.begin(9600);         // Inicia comunicacao serial a 9600 bps
  Serial.setTimeout(200);     // Define tempo limite de leitura serial em 200 ms

  // Configura entradas digitais
  pinMode(botaoPin, INPUT_PULLUP);      // Usa resistor interno de pull-up (pressionado = LOW)
  pinMode(inclinacaoPin, INPUT_PULLUP); // Usa resistor interno de pull-up
  pinMode(movimentoPin, INPUT);         // Entrada digital padrao para sensor de movimento

  // Configura saidas digitais / PWM
  pinMode(ledRPin, OUTPUT);
  pinMode(ledGPin, OUTPUT);
  pinMode(ledBPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  // Inicializa o servo motor na posicao fechada/inicial (0 graus)
  portaObjetos.attach(servoPin);
  portaObjetos.write(0);

  Serial.println(F("Sistema pronto. Pressione o botao para LIGAR."));
}

void loop() {
  verificarBotao(); // Permite ligar ou desligar o sistema a qualquer momento

  if (!sistemaLigado) {
    return; // Se estiver desligado, nao executa a logica da partida
  }

  if (!sistemaCalibrado) {
    calibrarSensores(); // Calibra luz e potenciometro ao iniciar o sistema
  }
  totalJogadoresSessao = 0; // Reinicia o ranking ao iniciar um novo ciclo de partidas

  numeroJogadores = definirNumeroJogadores(); // Pergunta quantos jogadores vao participar

  // Executa a rodada completa para cada jogador enquanto o sistema estiver ligado
  while (numeroJogadores > 0 && sistemaLigado) {
    numeroJogadores--;
    novoJogador();
    iniciarRodada();
    rodada();
    finalizarRodada();
  }

  gameOver(); // Exibe vencedor, ranking completo e pergunta se quer jogar novamente
}

void verificarBotao() {
  int leituraBotao = digitalRead(botaoPin);

  // Detecta borda de descida (transicao de solto/HIGH para pressionado/LOW)
  if (leituraBotao == LOW && estadoAnteriorBotao == HIGH) {
    delay(50); // Pequeno debounce para evitar trepidacao mecanica do botao
    sistemaLigado = !sistemaLigado; // Alterna entre ligado e desligado

    if (sistemaLigado) {
      Serial.println(F("\n=== SISTEMA LIGADO! ==="));
      Serial.println(F("Porta-objetos travado em 90 graus. Bom foco na leitura!"));
      portaObjetos.write(90); // Trava/posiciona a porta-objetos em 90 graus
      sistemaCalibrado = false; // Forca nova calibracao ao ligar
    } else {
      // Estado seguro ao desligar: libera servo, desliga som, apaga LED e encerra rodada
      Serial.println(F("\n=== SISTEMA DESLIGADO! ==="));
      portaObjetos.write(0);
      noTone(buzzerPin);
      atualizarLedRGB(0);
      rodadaAtiva = false;
      sistemaCalibrado = false;
    }
  }

  estadoAnteriorBotao = leituraBotao; // Atualiza estado anterior para a proxima verificacao
}

// Faz media de multiplas leituras analogicas e aplica filtro exponencial (EMA)
int lerAnalogicoFiltrado(int pino, float &estadoFiltro) {
  long soma = 0;
  const int amostras = 5;
  for (int i = 0; i < amostras; i++) {
    soma += analogRead(pino);
  }
  float mediaBruta = (float)soma / amostras;

  if (estadoFiltro == 0.0) {
    estadoFiltro = mediaBruta; // Primeira amostra inicializa o filtro
  } else {
    // Combina leitura atual com historico filtrado para reduzir ruidos
    estadoFiltro = (ALPHA_FILTRO * mediaBruta) + ((1.0 - ALPHA_FILTRO) * estadoFiltro);
  }
  return (int)round(estadoFiltro);
}

void calibrarSensores() {
  Serial.println(F("\n[Calibracao] Lendo ambiente e potenciometro... mantenha estavel."));
  long somaLuz = 0;
  long somaPot = 0;
  const int leiturasCalibracao = 10;

  // Reseta estados do filtro antes de calibrar
  luzFiltrada = 0.0;
  potFiltrada = 0.0;

  for (int i = 0; i < leiturasCalibracao; i++) {
    somaLuz += lerAnalogicoFiltrado(fotoresistorPin, luzFiltrada);
    somaPot += lerAnalogicoFiltrado(potenciometroPin, potFiltrada);
    delay(50);
  }

  // Calcula medias de referencia do ambiente
  baselineLuz = somaLuz / leiturasCalibracao;
  baselinePot = somaPot / leiturasCalibracao;
  sistemaCalibrado = true;

  Serial.print(F("[Calibracao concluida] Luz base (A2): "));
  Serial.print(baselineLuz);
  Serial.print(F(" | Potenciometro base (A3): "));
  Serial.println(baselinePot);
}

// Le uma linha de texto enviada pela Serial sem travar o botao liga/desliga
String lerLinha() {
  char buf[15];
  byte idx = 0;

  while (sistemaLigado) {
    // Aguarda chegar algum caractere, verificando o botao continuamente
    while (Serial.available() == 0) {
      verificarBotao();
      if (!sistemaLigado) return "";
    }

    unsigned long ultimoTempo = millis();
    while (sistemaLigado) {
      verificarBotao();
      if (!sistemaLigado) return "";

      if (Serial.available() > 0) {
        char c = Serial.read();
        // Finaliza a leitura ao encontrar quebra de linha (CR ou LF)
        if (c == '\n' || c == '\r') {
          delay(10);
          while (Serial.available() > 0 && (Serial.peek() == '\n' || Serial.peek() == '\r')) {
            Serial.read(); // Limpa caracteres residuais de nova linha
          }
          break;
        }
        if (idx < 14) {
          buf[idx++] = c; // Armazena caractere no buffer (deixando espaco para '\0')
        }
        ultimoTempo = millis();
      } else if (millis() - ultimoTempo > 300) {
        break; // Encerra se ficar 300 ms sem novos caracteres
      }
    }

    buf[idx] = '\0'; // Finaliza a string C
    String res = String(buf);
    res.trim(); // Remove espacos em branco nas pontas
    if (res.length() > 0) {
      return res;
    }
    idx = 0; // Se veio apenas vazio, tenta ler novamente
  }
  return "";
}

int definirNumeroJogadores() {
  int nJogadores = 0;
  // Repete ate receber um numero valido entre 1 e 10 (ou o sistema ser desligado)
  while ((nJogadores < 1 || nJogadores > 10) && sistemaLigado) {
    Serial.println(F("\nDigite o numero de leitores participantes (de 1 a 10):"));
    nJogadores = lerLinha().toInt();
  }
  if (sistemaLigado) {
    Serial.print(F("Sao "));
    Serial.print(nJogadores);
    Serial.println(F(" leitores na competicao!"));
  }
  return nJogadores;
}

void novoJogador() {
  if (!sistemaLigado) return;

  Serial.print(F("\nLeitor "));
  Serial.print(numeroJogadores + 1); // Exibe a ordem do leitor na rodada
  Serial.println(F(", digite seu nome (de 1 a 10 caracteres):"));

  jogadorAtual = lerLinha();
  if (!sistemaLigado) return;

  // Limita o nome a no maximo 10 caracteres para caber bem no buffer/exibicao
  if (jogadorAtual.length() > 10) {
    jogadorAtual = jogadorAtual.substring(0, 10);
  }
  Serial.print(F("Boas-vindas, "));
  Serial.print(jogadorAtual);
  Serial.println(F("! Prepare seu livro..."));
}

void iniciarRodada() {
  if (!sistemaLigado) return;

  // Contagem regressiva antes de iniciar a sessao de leitura
  Serial.print(F("Sua sessao de leitura comeca em 3..."));
  delay(1000);
  Serial.print(F("2..."));
  delay(1000);
  Serial.print(F("1..."));
  delay(1000);
  Serial.println(F("Lendo!"));

  // Zera contadores do jogador e atualiza o LED inicial
  livrosAtual = 0;
  pontosAtual = 0;
  Serial.println(F("-> Digite 'c' para recalibrar os sensores agora (opcional)."));
  atualizarLedRGB(livrosAtual);
  rodadaAtiva = true;

  // Instrucoes de comandos disponiveis durante a leitura
  Serial.println(F("-> Digite '+' para cada livro lido (ou digite o total de livros)."));
  Serial.println(F("-> Digite 'P' + valor (ex: P500) para regular o potenciometro (0 a 1023) ou 'P-1' para o fisico."));
  Serial.println(F("-> Digite 'f' quando terminar sua sessao."));
}

void rodada() {
  while (rodadaAtiva && sistemaLigado) {
    verificarBotao();
    if (!sistemaLigado) break;

    verificarSensores(); // Monitora postura/movimento e iluminacao do ambiente

    // Verifica se ha comandos enviados pelo Monitor Serial / Bluetooth
    if (Serial.available() > 0) {
      char cmdBuf[15];
      byte idx = 0;
      unsigned long ultimoTempo = millis();

      while (millis() - ultimoTempo <= 100) {
        if (Serial.available() > 0) {
          char c = Serial.read();
          if (c == '\n' || c == '\r') break;
          if (idx < 14) cmdBuf[idx++] = c;
          ultimoTempo = millis();
        }
      }
      cmdBuf[idx] = '\0';
      String comando = String(cmdBuf);
      comando.trim();

      if (comando == "+") {
        // Incrementa 1 livro lido
        livrosAtual++;
        registrarProgresso();
      } else if (comando == "f" || comando == "F") {
        // Finaliza a rodada do jogador atual
        rodadaAtiva = false;
      } else if (comando == "c" || comando == "C") {
        // Recalibra sensores sob demanda
        calibrarSensores();
      } else if (comando.length() > 1 && (comando[0] == 'P' || comando[0] == 'p')) {
        // Ajusta limite de luz via comando 'P<valor>' ou volta ao potenciometro com 'P-1'
        int val = atoi(comando.c_str() + 1);
        if (val < 0) {
          usarBluetooth = false;
          Serial.println(F("[Bluetooth] Potenciometro fisico ativado."));
        } else {
          limiteBluetooth = constrain(val, 0, 1023);
          usarBluetooth = true;
          Serial.print(F("[Bluetooth] Limite ajustado para: "));
          Serial.println(limiteBluetooth);
        }
      } else if (comando.toInt() > 0) {
        // Soma uma quantidade numerica de livros informada
        livrosAtual += comando.toInt();
        registrarProgresso();
      }
    }
  }
  noTone(buzzerPin); // Garante que o buzzer fique silencioso ao sair da rodada
}

void registrarProgresso() {
  // Calcula pontos base + bonus extra ao atingir a meta de livros
  pontosAtual = livrosAtual * PONTOS_POR_LIVRO;
  if (livrosAtual >= BONUS_META_LIVROS) {
    pontosAtual += 250;
  }

  Serial.print(F("Total de livros lidos por "));
  Serial.print(jogadorAtual);
  Serial.print(F(": "));
  Serial.println(livrosAtual);
  Serial.print(F("Pontuacao atual de "));
  Serial.print(jogadorAtual);
  Serial.print(F(": "));
  Serial.print(pontosAtual);
  Serial.println(F(" pts"));
  atualizarLedRGB(livrosAtual); // Atualiza a cor do LED conforme o progresso
}

void verificarSensores() {
  int estadoInclinacao = digitalRead(inclinacaoPin);
  int estadoMovimento = digitalRead(movimentoPin);

  // Aciona o buzzer se detectar inclinacao ou movimento fora do esperado
  if (estadoInclinacao == HIGH || estadoMovimento == HIGH) {
    tone(buzzerPin, 1000);
  } else {
    noTone(buzzerPin);
  }

  // Compara luminosidade atual com o limite definido (via Bluetooth ou potenciometro)
  int leituraLuz = lerAnalogicoFiltrado(fotoresistorPin, luzFiltrada);
  int limiteLuz = usarBluetooth ? limiteBluetooth : lerAnalogicoFiltrado(potenciometroPin, potFiltrada);

  // Emite aviso a cada 4 segundos se o ambiente estiver escuro demais
  if (leituraLuz < limiteLuz && (millis() - ultimoAvisoLuz > 4000)) {
    ultimoAvisoLuz = millis();
    Serial.println(F("[Alerta de Ambiente] Iluminacao abaixo do nivel regulado no potenciometro!"));
  }
}

void atualizarLedRGB(int livros) {
  // Atencao: abaixo de 10 livros, os dois 'if' estao com vermelho (255, 0, 0).
  // Se quiser diferenciar faixas, ajuste os valores RGB (ex.: azul ou amarelo entre 5 e 9).
  if (livros >= 10) {
    analogWrite(ledRPin, 0);
    analogWrite(ledGPin, 255); // Verde: nivel alto (10+ livros)
    analogWrite(ledBPin, 0);
  } else if (livros >= 5) {
    analogWrite(ledRPin, 255);
    analogWrite(ledGPin, 0);
    analogWrite(ledBPin, 0);
  } else {
    analogWrite(ledRPin, 255);
    analogWrite(ledGPin, 0);
    analogWrite(ledBPin, 0);
  }
}

void registrarNoRanking(String nome, int livros, int pontos) {
  if (totalJogadoresSessao >= MAX_JOGADORES) return; // Evita estourar o tamanho do vetor

  // Adiciona o novo jogador ao final da lista da sessao
  rankingNomes[totalJogadoresSessao] = nome;
  rankingLivros[totalJogadoresSessao] = livros;
  rankingPontos[totalJogadoresSessao] = pontos;
  totalJogadoresSessao++;

  // Ordena o ranking em ordem decrescente de pontos (Selection/Bubble sort simples)
  for (int i = 0; i < totalJogadoresSessao - 1; i++) {
    for (int j = i + 1; j < totalJogadoresSessao; j++) {
      if (rankingPontos[j] > rankingPontos[i]) {
        int tmpPts = rankingPontos[i];
        rankingPontos[i] = rankingPontos[j];
        rankingPontos[j] = tmpPts;

        int tmpLiv = rankingLivros[i];
        rankingLivros[i] = rankingLivros[j];
        rankingLivros[j] = tmpLiv;

        String tmpNome = rankingNomes[i];
        rankingNomes[i] = rankingNomes[j];
        rankingNomes[j] = tmpNome;
      }
    }
  }
}

void exibirRanking() {
  Serial.println(F("\n--- RANKING DE LEITORES (POR PONTOS) ---"));
  for (int i = 0; i < totalJogadoresSessao; i++) {
    Serial.print(i + 1);
    Serial.print(F("o lugar: "));
    Serial.print(rankingNomes[i]);
    Serial.print(F(" | "));
    Serial.print(rankingPontos[i]);
    Serial.print(F(" pts | "));
    Serial.print(rankingLivros[i]);
    Serial.println(F(" livro(s)"));
  }
  Serial.println(F("----------------------------------------"));
}

void finalizarRodada() {
  if (!sistemaLigado) return;

  Serial.print(F("\nSessao encerrada! "));
  Serial.print(jogadorAtual);
  Serial.print(F(" leu "));
  Serial.print(livrosAtual);
  Serial.println(F(" livro(s)."));

  // Calcula pontuacao final da rodada e registra no ranking
  pontosAtual = livrosAtual * PONTOS_POR_LIVRO;
  if (livrosAtual >= BONUS_META_LIVROS) {
    pontosAtual += 250;
  }
  Serial.print(F("Pontuacao final de "));
  Serial.print(jogadorAtual);
  Serial.print(F(": "));
  Serial.print(pontosAtual);
  Serial.println(F(" pts"));
  registrarNoRanking(jogadorAtual, livrosAtual, pontosAtual);

  // Atualiza recorde da sessao caso o jogador tenha lido mais livros
  if (livrosAtual > melhorPontuacao) {
    melhorPontuacao = livrosAtual;
    melhorJogador = jogadorAtual;
    Serial.println(F("*** NOVO RECORDE NO RANKING! ***"));
  }

  atualizarLedRGB(0); // Apaga/reseta o LED ao encerrar a rodada do jogador
}

void gameOver() {
  if (!sistemaLigado) return;

  // Exibe o lider da sessao e o placar completo
  Serial.println(F("\n=========================================="));
  Serial.print(F("Parabens, "));
  Serial.print(melhorJogador);
  Serial.print(F("! Voce lidera o ranking com "));
  Serial.print(melhorPontuacao);
  Serial.println(F(" livro(s) lido(s)!"));
  Serial.println(F("=========================================="));

  exibirRanking();

  // Reseta variaveis de recorde antes de perguntar se havera nova rodada
  melhorPontuacao = 0;
  melhorJogador = "-";

  Serial.println(F("Deseja iniciar uma nova rodada de ranking? Digite 'Y' para sim:"));
  while (Serial.available() == 0 && sistemaLigado) {
    verificarBotao();
  }

  if (sistemaLigado) {
    char resposta = Serial.read();
    // Se nao responder 'Y'/'y', fica aguardando o botao desligar o sistema
    if (resposta != 'Y' && resposta != 'y') {
      Serial.println(F("Aguardando... Pressione o botao para desligar."));
      while (sistemaLigado) {
        verificarBotao();
      }
    }
  }
}
