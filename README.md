# SISTEMA DE INCENTIVO À LEITURA

<p align="center">
  <img src="https://capsule-render.vercel.app/api?type=rect&color=0:17152E,50:552A83,100:00B8C8&height=190&section=header&text=SISTEMA%20DE%20INCENTIVO%20À%20LEITURA&fontSize=27&fontColor=FFFFFF&fontAlignY=40&desc=TECNOLOGIA%20%7C%20EDUCAÇÃO%20%7C%20GAMIFICAÇÃO&descSize=13&descAlignY=65" width="100%" alt="Sistema de Incentivo à Leitura">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/PUC%20MINAS-TI%20I-9B59B6?style=flat-square">
  <img src="https://img.shields.io/badge/PROJETO-INTEGRADOR-00B8C8?style=flat-square">
  <img src="https://img.shields.io/badge/ODS-04%20EDUCAÇÃO-FFC857?style=flat-square">
  <img src="https://img.shields.io/badge/STATUS-DESENVOLVIDO-9B59B6?style=flat-square">
</p>

---

## 01. VISÃO GERAL

A tecnologia pode transformar a maneira como aprendemos. Pensando nisso, desenvolvemos o **Sistema de Incentivo à Leitura**, um projeto que une programação, eletrônica e gamificação para estimular a criação e a continuidade do hábito da leitura.

Desenvolvido na disciplina de **TI I – Programação**, da PUC Minas, o projeto propõe uma experiência interativa na qual os participantes acompanham seu progresso por meio de pontuações, bônus e rankings.

## 02. O PROBLEMA

A leitura é fundamental para a aprendizagem, mas nem sempre desperta o interesse das pessoas. A falta de estímulo e de mecanismos de acompanhamento pode tornar a construção desse hábito mais difícil.

### NOSSA PROPOSTA

Utilizar recursos tecnológicos e elementos de gamificação para tornar o acompanhamento da leitura mais dinâmico, incentivando os participantes a estabelecer metas e reconhecer sua evolução.

---

## 03. FUNCIONAMENTO DO SISTEMA

O projeto combina um circuito eletrônico com um programa desenvolvido em C++ para Arduino.

| RECURSO | FUNCIONALIDADE |
|:--|:--|
| Pontuação | Cada livro registrado corresponde a 100 pontos. |
| Bônus | A partir de cinco livros, o participante recebe 250 pontos extras. |
| Ranking | Organiza os participantes conforme a pontuação. |
| Sensores | Monitoram as condições e interações previstas no circuito. |
| Sinalização | O LED RGB e o buzzer fornecem respostas ao usuário. |

---

## 04. CIRCUITO E DEMONSTRAÇÃO

<p align="center">
  <img src="assets/circuito.png" alt="Circuito eletrônico do projeto" width="90%">
</p>

<p align="center">
  <sub>CIRCUITO DESENVOLVIDO NO TINKERCAD</sub>
</p>

<p align="center">
  <a href="assets/SISTEMA%20DE%20INCENTIVO%20%C3%80%20LEITURA.mp4">
    <img src="https://img.shields.io/badge/ASSISTIR%20AO%20PITCH-8A2BE2?style=for-the-badge&logo=googleplay&logoColor=white" alt="Assistir ao pitch">
  </a>
</p>

---

## 05. DOCUMENTAÇÃO DO PROJETO

Todos os materiais produzidos durante o desenvolvimento estão organizados abaixo.

<p align="center">
  <img src="https://img.shields.io/badge/01-MVP-9B59B6?style=flat-square">
</p>

**Apresentação da proposta**

Documento com a identificação do problema, a solução proposta e a definição do produto mínimo viável.

[ACESSAR MVP](docs/MVP.pdf)

<p align="center">
  <img src="https://img.shields.io/badge/02-PSEUDOCÓDIGO-00B8C8?style=flat-square">
</p>

**Lógica de funcionamento**

Representação estruturada da lógica utilizada no desenvolvimento do programa.

[ACESSAR PSEUDOCÓDIGO](docs/Pseudoc%C3%B3digo%20-%20Trabalho%20Final%20%28P4%29%20%E2%80%93%20Projeto%20Integrador.pdf)

<p align="center">
  <img src="https://img.shields.io/badge/03-APRESENTAÇÃO-FFC857?style=flat-square">
</p>

**Apresentação acadêmica**

Slides utilizados para apresentar a proposta, o desenvolvimento e o funcionamento do projeto.

[ACESSAR APRESENTAÇÃO](docs/Apresenta%C3%A7%C3%A3o.pdf)

<p align="center">
  <img src="https://img.shields.io/badge/04-RELATÓRIO%20FINAL-9B59B6?style=flat-square">
</p>

**Registro do desenvolvimento**

Documento com o detalhamento das etapas, decisões e resultados do projeto.

[ACESSAR RELATÓRIO FINAL](docs/Relat%C3%B3rio%20Final.pdf)

---

## 06. CÓDIGO-FONTE

O programa foi desenvolvido em C++ para Arduino. Sua implementação reúne a leitura dos sensores, o processamento dos comandos e o controle dos componentes eletrônicos.

<p align="center">
  <a href="src/projeto_incentivo_leitura.ino">
    <img src="https://img.shields.io/badge/CONSULTAR%20CÓDIGO-FONTE-00B8C8?style=for-the-badge" alt="Consultar código-fonte">
  </a>
</p>

---

## 07. TECNOLOGIAS UTILIZADAS

<p align="center">
  <img src="https://img.shields.io/badge/ARDUINO-00979D?style=for-the-badge&logo=arduino&logoColor=white">
  <img src="https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white">
  <img src="https://img.shields.io/badge/TINKERCAD-1477D1?style=for-the-badge">
  <img src="https://img.shields.io/badge/GITHUB-181717?style=for-the-badge&logo=github&logoColor=white">
</p>

**Componentes eletrônicos:**

- Arduino
- Sensor de inclinação
- Sensor de movimento (PIR)
- Sensor de luminosidade (LDR)
- LED RGB
- Servo motor
- Buzzer
- Botão
- Potenciômetro

---

## 08. IMPACTO SOCIAL

<p align="center">
  <img src="https://sdgs.un.org/sites/default/files/goals/E_SDG_Icons-04.jpg" width="145" alt="Objetivo de Desenvolvimento Sustentável 4">
</p>

<p align="center">
  **ODS 4 — EDUCAÇÃO DE QUALIDADE**
</p>

O projeto está alinhado ao Objetivo de Desenvolvimento Sustentável 4, da Organização das Nações Unidas, que busca promover uma educação inclusiva, equitativa e de qualidade.

Por meio da tecnologia, buscamos contribuir para o incentivo à leitura e para o desenvolvimento de experiências de aprendizagem mais estimulantes.

---

## 09. EQUIPE DE DESENVOLVIMENTO

| INTEGRANTE |
|:--|
| Ana Luiza Martins Pereira |
| Bianca Karoline Quaresma |
| Larissa Beatriz Miranda de Oliveira |
| Yan Costa Matos |

<p align="center">
  <img src="https://capsule-render.vercel.app/api?type=rect&color=0:00B8C8,50:552A83,100:17152E&height=100&section=footer&text=PUC%20MINAS&fontSize=24&fontColor=FFFFFF&fontAlignY=55" width="100%" alt="PUC Minas">
</p>

<p align="center">
  <sub>TI I — PROGRAMAÇÃO | PROJETO INTEGRADOR</sub>
</p>
