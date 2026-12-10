#include <Servo.h>

const byte botaoPin = 2;
const byte inclinacaoPin = 3;
const byte ledRPin = 5;
const byte ledBPin = 6;
const byte movimentoPin = 7;
const byte servoPin = 8;
const byte ledGPin = 9;
const byte buzzerPin = 10;
const byte fotoresistorPin = A2;
const byte potenciometroPin = A3;

const byte ajusteExtraPin = A1;
const int MAX_JOGADORES = 10;
const int PONTOS_POR_LIVRO = 100;
const int BONUS_META_LIVROS = 5;

String rankingNomes[MAX_JOGADORES];
int rankingLivros[MAX_JOGADORES];
int rankingPontos[MAX_JOGADORES];
int totalJogadoresSessao = 0;
int pontosAtual = 0;

bool sistemaCalibrado = false;
int baselineLuz = 0;
int baselinePot = 0;
float luzFiltrada = 0.0;
float potFiltrada = 0.0;
const float ALPHA_FILTRO = 0.25;

bool usarBluetooth = false;
int limiteBluetooth = 0;

bool sistemaLigado = false;
int estadoAnteriorBotao = HIGH;

Servo portaObjetos;

int numeroJogadores = 0;
int livrosAtual = 0;
bool rodadaAtiva = false;

String jogadorAtual = "";
String melhorJogador = "-";
int melhorPontuacao = 0;

unsigned long ultimoAvisoLuz = 0;

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(200);

  pinMode(botaoPin, INPUT_PULLUP);
  pinMode(inclinacaoPin, INPUT_PULLUP);
  pinMode(movimentoPin, INPUT);

  pinMode(ledRPin, OUTPUT);
  pinMode(ledGPin, OUTPUT);
  pinMode(ledBPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  portaObjetos.attach(servoPin);
  portaObjetos.write(0);

  Serial.println(F("Sistema pronto. Pressione o botao para LIGAR."));
}

void loop() {
  verificarBotao();

  if (!sistemaLigado) {
    return;
  }

  if (!sistemaCalibrado) {
    calibrarSensores();
  }
  totalJogadoresSessao = 0;

  numeroJogadores = definirNumeroJogadores();

  while (numeroJogadores > 0 && sistemaLigado) {
    numeroJogadores--;
    novoJogador();
    iniciarRodada();
    rodada();
    finalizarRodada();
  }

  gameOver();
}

void verificarBotao() {
  int leituraBotao = digitalRead(botaoPin);

  if (leituraBotao == LOW && estadoAnteriorBotao == HIGH) {
    delay(50);
    sistemaLigado = !sistemaLigado;

    if (sistemaLigado) {
      Serial.println(F("\n=== SISTEMA LIGADO! ==="));
      Serial.println(F("Porta-objetos travado em 90 graus. Bom foco na leitura!"));
      portaObjetos.write(90);
      sistemaCalibrado = false;
    } else {
      Serial.println(F("\n=== SISTEMA DESLIGADO! ==="));
      portaObjetos.write(0);
      noTone(buzzerPin);
      atualizarLedRGB(0);
      rodadaAtiva = false;
      sistemaCalibrado = false;
    }
  }

  estadoAnteriorBotao = leituraBotao;
}

int lerAnalogicoFiltrado(int pino, float &estadoFiltro) {
  long soma = 0;
  const int amostras = 5;
  for (int i = 0; i < amostras; i++) {
    soma += analogRead(pino);
  }
  float mediaBruta = (float)soma / amostras;

  if (estadoFiltro == 0.0) {
    estadoFiltro = mediaBruta;
  } else {
    estadoFiltro = (ALPHA_FILTRO * mediaBruta) + ((1.0 - ALPHA_FILTRO) * estadoFiltro);
  }
  return (int)round(estadoFiltro);
}

void calibrarSensores() {
  Serial.println(F("\n[Calibracao] Lendo ambiente e potenciometro... mantenha estavel."));
  long somaLuz = 0;
  long somaPot = 0;
  const int leiturasCalibracao = 10;

  luzFiltrada = 0.0;
  potFiltrada = 0.0;

  for (int i = 0; i < leiturasCalibracao; i++) {
    somaLuz += lerAnalogicoFiltrado(fotoresistorPin, luzFiltrada);
    somaPot += lerAnalogicoFiltrado(potenciometroPin, potFiltrada);
    delay(50);
  }

  baselineLuz = somaLuz / leiturasCalibracao;
  baselinePot = somaPot / leiturasCalibracao;
  sistemaCalibrado = true;

  Serial.print(F("[Calibracao concluida] Luz base (A2): "));
  Serial.print(baselineLuz);
  Serial.print(F(" | Potenciometro base (A3): "));
  Serial.println(baselinePot);
}

String lerLinha() {
  char buf[15];
  byte idx = 0;

  while (sistemaLigado) {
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
        if (c == '\n' || c == '\r') {
          delay(10);
          while (Serial.available() > 0 && (Serial.peek() == '\n' || Serial.peek() == '\r')) {
            Serial.read();
          }
          break;
        }
        if (idx < 14) {
          buf[idx++] = c;
        }
        ultimoTempo = millis();
      } else if (millis() - ultimoTempo > 300) {
        break;
      }
    }

    buf[idx] = '\0';
    String res = String(buf);
    res.trim();
    if (res.length() > 0) {
      return res;
    }
    idx = 0;
  }
  return "";
}

int definirNumeroJogadores() {
  int nJogadores = 0;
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
  Serial.print(numeroJogadores + 1);
  Serial.println(F(", digite seu nome (de 1 a 10 caracteres):"));

  jogadorAtual = lerLinha();
  if (!sistemaLigado) return;

  if (jogadorAtual.length() > 10) {
    jogadorAtual = jogadorAtual.substring(0, 10);
  }
  Serial.print(F("Boas-vindas, "));
  Serial.print(jogadorAtual);
  Serial.println(F("! Prepare seu livro..."));
}

void iniciarRodada() {
  if (!sistemaLigado) return;

  Serial.print(F("Sua sessao de leitura comeca em 3..."));
  delay(1000);
  Serial.print(F("2..."));
  delay(1000);
  Serial.print(F("1..."));
  delay(1000);
  Serial.println(F("Lendo!"));

  livrosAtual = 0;
  pontosAtual = 0;
  Serial.println(F("-> Digite 'c' para recalibrar os sensores agora (opcional)."));
  atualizarLedRGB(livrosAtual);
  rodadaAtiva = true;

  Serial.println(F("-> Digite '+' para cada livro lido (ou digite o total de livros)."));
  Serial.println(F("-> Digite 'P' + valor (ex: P500) para regular o potenciometro (0 a 1023) ou 'P-1' para o fisico."));
  Serial.println(F("-> Digite 'f' quando terminar sua sessao."));
}

void rodada() {
  while (rodadaAtiva && sistemaLigado) {
    verificarBotao();
    if (!sistemaLigado) break;

    verificarSensores();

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
        livrosAtual++;
        registrarProgresso();
      } else if (comando == "f" || comando == "F") {
        rodadaAtiva = false;
      } else if (comando == "c" || comando == "C") {
        calibrarSensores();
      } else if (comando.length() > 1 && (comando[0] == 'P' || comando[0] == 'p')) {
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
        livrosAtual += comando.toInt();
        registrarProgresso();
      }
    }
  }
  noTone(buzzerPin);
}

void registrarProgresso() {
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
  atualizarLedRGB(livrosAtual);
}

void verificarSensores() {
  int estadoInclinacao = digitalRead(inclinacaoPin);
  int estadoMovimento = digitalRead(movimentoPin);

  if (estadoInclinacao == HIGH || estadoMovimento == HIGH) {
    tone(buzzerPin, 1000);
  } else {
    noTone(buzzerPin);
  }

  int leituraLuz = lerAnalogicoFiltrado(fotoresistorPin, luzFiltrada);
  int limiteLuz = usarBluetooth ? limiteBluetooth : lerAnalogicoFiltrado(potenciometroPin, potFiltrada);

  if (leituraLuz < limiteLuz && (millis() - ultimoAvisoLuz > 4000)) {
    ultimoAvisoLuz = millis();
    Serial.println(F("[Alerta de Ambiente] Iluminacao abaixo do nivel regulado no potenciometro!"));
  }
}

void atualizarLedRGB(int livros) {
  if (livros >= 10) {
    analogWrite(ledRPin, 0);
    analogWrite(ledGPin, 255);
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
  if (totalJogadoresSessao >= MAX_JOGADORES) return;
  rankingNomes[totalJogadoresSessao] = nome;
  rankingLivros[totalJogadoresSessao] = livros;
  rankingPontos[totalJogadoresSessao] = pontos;
  totalJogadoresSessao++;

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

  if (livrosAtual > melhorPontuacao) {
    melhorPontuacao = livrosAtual;
    melhorJogador = jogadorAtual;
    Serial.println(F("* NOVO RECORDE NO RANKING! *"));
  }

  atualizarLedRGB(0);
}

void gameOver() {
  if (!sistemaLigado) return;

  Serial.println(F("\n=========================================="));
  Serial.print(F("Parabens, "));
  Serial.print(melhorJogador);
  Serial.print(F("! Voce lidera o ranking com "));
  Serial.print(melhorPontuacao);
  Serial.println(F(" livro(s) lido(s)!"));
  Serial.println(F("=========================================="));

  exibirRanking();

  melhorPontuacao = 0;
  melhorJogador = "-";

  Serial.println(F("Deseja iniciar uma nova rodada de ranking? Digite 'Y' para sim:"));
  while (Serial.available() == 0 && sistemaLigado) {
    verificarBotao();
  }

  if (sistemaLigado) {
    char resposta = Serial.read();
    if (resposta != 'Y' && resposta != 'y') {
      Serial.println(F("Aguardando... Pressione o botao para desligar."));
      while (sistemaLigado) {
        verificarBotao();
      }
    }
  }
}
