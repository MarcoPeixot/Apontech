# Inteli - Instituto de Tecnologia e Liderança 

<p align="center">
<a href= "https://www.inteli.edu.br/"><img src="assets/inteli.png" alt="Inteli - Instituto de Tecnologia e Liderança" border="0" width=40% height=40%></a>
</p>

<br>

# Apontech

## Apontech

## 👨‍🎓 Integrantes: 
- <a href="https://www.linkedin.com/in/danielaraujogon%C3%A7alves/">Daniel Augusto de Araújo Gonçalves</a>
- <a href="https://www.linkedin.com/in/giovanna-britto/">Giovanna Fátima de Britto Vieira</a>
- <a href="https://www.linkedin.com/in/gucolombini/">Gustavo Colombini</a> 
- <a href="https://www.linkedin.com/in/isadoragatto/">Isadora Tribst Gatto</a> 
- <a href="https://www.linkedin.com/in/karine-victoria/">Karine Victoria Rosa da Paixão</a>
- <a href="https://www.linkedin.com/in/lucas-ramenzoni-jorge-083770302/">Lucas Ramenzoni Jorge</a> 
- <a href="https://www.linkedin.com/in/sophia-emanuele-de-senne-silva/">Sophia Emanuele de Senne Silva</a>

## 👩‍🏫 Professores:
### Orientador(a) 
- <a href="https://www.linkedin.com/in/fabiana-martins-de-oliveira-8993b0b2/">Fabiana Martins de Oliveira</a>
### Instrutores
- <a href="http://lattes.cnpq.br/3320717367822283">Bruna Mayer Costa</a>
- <a href="https://www.linkedin.com/in/fernando-pizzo-208b526a/">Fernando Pizzo Ribeiro</a>
- <a href="https://www.linkedin.com/in/filipe-gon%C3%A7alves-08a55015b/">Filipe Gonçalves de Souza Nogueira da Silva</a>
- <a href="https://www.linkedin.com/in/fillipe-resina-b2211a22/">Fillipe Manoel Xavier Resina</a>  
- <a href="https://www.linkedin.com/in/renato-penha/">Renato Penha</a> 
- <a href="https://www.linkedin.com/in/vthayashi/">Victor Takashi Hayashi</a>

## 📜 Descrição

Descreva seu projeto. (até 600 palavras)

Inclua um link para o vídeo de demonstração do funcionamento de seu projeto (sprint 5)


## 📁 Estrutura de pastas

Dentre os arquivos e pastas presentes na raiz do projeto, definem-se:

- <b>assets</b>: aqui estão os arquivos relacionados a parte gráfica do projeto, ou seja, as imagens e vídeos que os representam (O logo do grupo pode ser adicionado nesta pasta).

- <b>document</b>: aqui estão todos os documentos do projeto, incluindo o manual de instruções (se aplicável). Há também uma pasta denominada <b>outros</b> onde estão presentes outros documentos complementares.

- <b>src</b>: Todo o código fonte criado para o desenvolvimento do projeto, incluindo firmware, notebooks, backend e frontend, se aplicáveis.

- <b>README.md</b>: arquivo que serve como guia e explicação geral sobre o projeto (o mesmo que você está lendo agora).

## 🔧 Instalação

A fim de realizar a instalação do projeto, necessita-se de recursos específicos, os quais, descritos abaixo, possibilitam o funcionamento do sistema. Ademais, as versões de cada um desses recursos utilizadas pelo grupo estão também são apresentadas, dado que garantem a compatibilidade com o ambiente de desenvolvimento.

- **Node.js**: Utilizado para a execução do back-end do projeto.
   - Versão: v18.18.0
   - Download [aqui](https://nodejs.org).

- **Arduino IDE**: Software gratuito que facilita a gravação de códigos em microcontroladores.
   - Versão: 2.2.1
   - Download [aqui](https://www.arduino.cc/en/software).

- **Git**: Necessário para clonar e gerenciar o repositório do projeto.
   - Versão: 2.44.0.windows.1
   - Download [aqui](https://git-scm.com).

- **Visual Studio Code (VSCode)**: Editor de códigos utilizado para desenvolvimento e edições.
   - Versão: 1.96.0
   - Download [aqui](https://code.visualstudio.com).

- **React**

- **Wi-Fi Estável**
  - Certifique-se de ter uma rede Wi-Fi funcional, com SSID e senha definidos para configuração no ESP32.


Após garantir que todos os pré-requisitos estão sendo cumpridos, pode-se iniciar a instalação do projeto, a qual deve abranger os seguintes passos:

1. **Clonando o Projeto**
   - Abra o terminal e navegue até o diretório desejado:
     ```bash
     cd caminho/para/sua/pasta
     ```
   - Execute o comando para clonar o repositório:
     ```bash
     git clone "URL do Projeto"
     ```

2. **Instalação do Back-End**
   - Navegue até o diretório do back-end:
     ```bash
     cd src/backend
     ```
   - Instale as dependências do Node.js:
     ```bash
     npm install
     ```
   - Inicie o servidor:
     ```bash
     npm start
     ```

3. **Instalação do Front-End**
   - Navegue até o diretório do front-end:
     ```bash
     cd front-end
     ```
   - Instale as dependências:
     ```bash
     npm install
     ```
   - Execute o front-end em modo de desenvolvimento:
     ```bash
     npm run dev
     ```

4. **Configuração do Arduino IDE**
   - Instale a IDE do Arduino e configure o suporte ao ESP32:
     - Adicione a URL de suporte nas preferências:
       ```
       https://dl.espressif.com/dl/package_esp32_index.json
       ```
   - Instale a placa ESP32 no **Gerenciador de Placas**.
   - Conecte o ESP32 via USB e selecione a porta correta no menu **Ferramentas**.
 - Instale as seguintes bibliotecas:

5. **Carregamento do Código no ESP32**
   - Abra o projeto no Arduino IDE.
   - Ajuste as credenciais de rede no arquivo `config.h`:
     ```cpp
     #define SSID "Sua_Rede_WiFi"
     #define PASSWORD "Sua_Senha_WiFi"
     ```
   - Compile e carregue o código para o ESP32.

Com os pré-requisitos atendidos e a instalação básica concluída, o sistema estará pronto para ser utilizado ou ajustado conforme necessário. Para mais detalhes acesse o manual de instruções [aqui](linkmanual).


## 🗃 Histórico de lançamentos

* 0.5.0 - 19/12/2024
    * Versão Final do Protótipo
    * Definição da Arquitetura Refinada da Solução
    * Integração com a Aplicação Web
    * Revisões dos lançamentos anteriores
* 0.4.0 - 06/12/2024
    * Criação da Dashboard
    * Criação do Manual de Instruções
    * Definição da Arquitetura do Protótipo
* 0.3.0 - 22/11/2024
    * Definição da metodologia
    * Definição da Arquitetura da Solução
    * Implementação da conexão com Broker MQTT
* 0.2.0 - 08/11/2024
    * Primeira Versão do Protótipo Físico
    * Integração com o Google Sheets
    * Criação dos Mapas de Jornada do usuário
    * Definição dos Requisitos Não Funcionais
* 0.1.0 - 25/10/2024
    * Documentação de entendimento do negócio
    * Criação das personas
    * Definição dos Requisitos Funcionais
    * Protótipo no Simulador [Wokwi](https://wokwi.com/)

## 📋 Licença/License

<img style="height:22px!important;margin-left:3px;vertical-align:text-bottom;" src="https://mirrors.creativecommons.org/presskit/icons/cc.svg?ref=chooser-v1"><img style="height:22px!important;margin-left:3px;vertical-align:text-bottom;" src="https://mirrors.creativecommons.org/presskit/icons/by.svg?ref=chooser-v1"><p xmlns:cc="http://creativecommons.org/ns#" xmlns:dct="http://purl.org/dc/terms/"><a property="dct:title" rel="cc:attributionURL" href="https://github.com/Intelihub/Template_M4">MODELO GIT INTELI</a> by Inteli is licensed under <a href="http://creativecommons.org/licenses/by/4.0/?ref=chooser-v1" target="_blank" rel="license noopener noreferrer" style="display:inline-block;">Attribution 4.0 International</a>.</p>