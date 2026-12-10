 <div align="center">

<img src="https://readme-typing-svg.demolab.com?font=Space+Grotesk&weight=700&size=38&duration=3000&pause=1000&color=9B8AFF&center=true&vCenter=true&width=850&height=75&lines=INCENTIVO+%C3%80+LEITURA" />

<h3>Sistema de Gamificação com Arduino</h3>

<p>
  Tecnologia aplicada à educação e ao desenvolvimento do hábito da leitura.
</p>

</div>

---
<img src="https://readme-typing-svg.demolab.com?font=Montserrat&weight=600&size=21&duration=3000&pause=1000&color=7C6CFF&center=true&vCenter=true&width=650&lines=Tecnologia+que+incentiva+o+conhecimento.;Cada+leitura+%C3%A9+uma+conquista.;Leia.+Participe.+Evolua." alt="Animação de apresentação"/>

<br/>

![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C%2FC%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Tinkercad](https://img.shields.io/badge/Tinkercad-1477D1?style=for-the-badge&logo=autodesk&logoColor=white)
![PUC Minas](https://img.shields.io/badge/PUC_Minas-Ciência_da_Computação-263B65?style=for-the-badge)

<br/>

**Transformando o hábito da leitura em uma experiência interativa, dinâmica e motivadora.**

</div>

---

## 📖 Sobre o projeto

O **Leitura em Jogo** é um projeto integrador desenvolvido com Arduino, programação e componentes eletrônicos, com o propósito de incentivar o hábito da leitura por meio da gamificação.

A proposta utiliza elementos como pontuação, bônus, níveis e ranking para transformar a leitura em uma atividade mais interativa, estimulando a participação e a competição saudável entre os jogadores.

A tecnologia é utilizada como ferramenta de incentivo à educação, tornando o acompanhamento das atividades mais dinâmico e organizado.

## 🎯 Objetivo

Desenvolver uma solução tecnológica capaz de estimular o interesse pela leitura, utilizando recursos de programação e eletrônica para criar uma experiência interativa.

### 🌍 Objetivo de Desenvolvimento Sustentável

<div align="center">

<img src="https://sdgs.un.org/sites/default/files/goals/E_SDG_Icons-04.jpg" width="130" alt="ODS 4 - Educação de Qualidade"/>

### ODS 4 — Educação de Qualidade

</div>

O projeto está relacionado ao Objetivo de Desenvolvimento Sustentável 4 da ONU, que busca assegurar uma educação inclusiva, equitativa e de qualidade, promovendo oportunidades de aprendizagem.

O incentivo à leitura contribui para a formação educacional, a ampliação do conhecimento e o desenvolvimento dos participantes.

---

## ⚙️ Funcionamento do sistema

O sistema permite a participação de 1 a 10 jogadores, que realizam rodadas individuais.

Seu funcionamento acontece da seguinte maneira:

1. **Inicialização:** o usuário aciona o botão para ligar o sistema.
2. **Configuração:** os sensores são calibrados e o sistema é preparado.
3. **Participantes:** são informadas a quantidade e os nomes dos jogadores.
4. **Rodada:** cada participante inicia sua atividade após uma contagem regressiva.
5. **Monitoramento:** os sensores acompanham as condições do ambiente.
6. **Pontuação:** os livros registrados são convertidos em pontos.
7. **Ranking:** os resultados são organizados e o vencedor é identificado.

## 🏆 Sistema de gamificação

A gamificação é o principal recurso utilizado para tornar a experiência de leitura mais motivadora.

| Elemento | Funcionamento |
|:---|:---|
| 📚 Pontuação | 100 pontos por livro registrado. |
| ⭐ Bônus | 250 pontos adicionais ao atingir 5 livros ou mais. |
| 🏅 Ranking | Organização dos participantes conforme a pontuação. |
| 📈 Níveis | Representação da progressão dos participantes. |

O objetivo é estimular a continuidade da leitura por meio de metas e conquistas.

---

## 🔌 Componentes eletrônicos

O protótipo utiliza diferentes componentes para controlar o sistema, monitorar o ambiente e fornecer respostas visuais e sonoras.

| Componente | Pino Arduino | Função |
|:---|:---:|:---|
| Botão | 2 | Liga e desliga o sistema |
| LED RGB | 5, 6 e 9 | Indicação visual |
| Micro servo motor | 8 | Travamento e destravamento |
| Sensor de inclinação | 3 | Detecta inclinação |
| Fotorresistor | A2 | Mede a luminosidade |
| Potenciômetro | A3 | Ajusta o limite de iluminação |
| Buzzer | 10 | Emite alertas sonoros |
| Sensor PIR | 7 | Detecta movimento |

### 🔍 Monitoramento e alertas

O sistema utiliza sensores para acompanhar as condições durante as rodadas:

- **Luminosidade:** o fotorresistor identifica a intensidade de luz, enquanto o potenciômetro permite ajustar o limite desejado.
- **Movimento e inclinação:** os sensores identificam alterações no ambiente e podem acionar o alerta sonoro.
- **Indicação visual:** o LED RGB fornece informações durante as atualizações da pontuação.

---

## 💻 Programação

O firmware foi desenvolvido em C/C++ para Arduino, sendo responsável pelo controle dos componentes e pela lógica de funcionamento do sistema.

Entre suas principais funcionalidades estão:

- Configuração e inicialização dos componentes.
- Controle do botão e do servo motor.
- Leitura, filtragem e calibração dos sensores.
- Monitoramento das condições ambientais.
- Registro dos livros informados pelos participantes.
- Cálculo automático da pontuação e dos bônus.
- Organização do ranking e atualização do recorde.

### ⌨️ Comandos do sistema

A interação com o programa acontece por meio do Monitor Serial.

| Comando | Ação |
|:---:|:---|
| `+` | Registra um livro |
| Número maior que zero | Registra a quantidade informada de livros |
| `c` | Recalibra os sensores |
| `f` | Finaliza a rodada |
| `Y` | Inicia uma nova competição |

---

## 🖥️ Demonstração

<div align="center">

### Conheça o funcionamento do projeto

**Simulação do circuito no Tinkercad**

[🔗 ACESSAR PROJETO NO TINKERCAD](https://www.tinkercad.com/things/dyzKhTfku37-projeto-4-ti)

<br/>

**Registro da montagem eletrônica**

<img src="assets/circuito.png" width="85%" alt="Montagem do circuito"/>

<br/>

**Demonstração em vídeo**

[▶️ Assistir à demonstração do projeto](LINK_DO_VIDEO)

<br/>

**Pitch de apresentação**

[🎬 Assistir ao pitch]([▶ Assistir ao pitch](assets/SISTEMA%20DE%20INCENTIVO%20%C3%80%20LEITURA.mp4))

</div>

---

## 📂 Estrutura do repositório

```text
pucminas-ti1-projeto-incentivo-leitura/
│
├── src/
│   ├── codigo.ino
│   └── ...
│
├── docs/
│   ├── relatorio.pdf
│   ├── algoritmo.pdf
│   └── apresentacao.pdf
│
├── assets/
│   ├── circuito.png
│   └── demo.gif
│
└── README.md
```

## 👩‍💻 Equipe de desenvolvimento

Projeto desenvolvido por estudantes do curso de Ciência da Computação da Pontifícia Universidade Católica de Minas Gerais.

| Integrante |
|:---|
| Ana Luiza Martins Pereira |
| Bianca Karoline Quaresma |
| Larissa Beatriz Miranda de Oliveira |
| Yan Costa Matos |

**Instituição:** PUC Minas  
**Curso:** Ciência da Computação  
**Disciplina:** TI I – Programação  
**Período:** 2026/2  
**Trabalho:** P4 – Projeto Integrador

---

<div align="center">

## 📚 LEITURA EM JOGO

### Mais conhecimento. Mais conquistas. Mais leitura.

**A tecnologia também pode transformar a maneira como aprendemos.**

<br/>

*Desenvolvido com dedicação pela equipe — PUC Minas, 2026.*

</div>
