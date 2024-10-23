# Documentação IoTDoc - Módulo 4 - Inteli

**_Os trechos em itálico servem apenas como guia para o preenchimento da seção. Por esse motivo, não devem fazer parte da documentação final_**

## Nome do Grupo

#### Nomes dos integrantes do grupo

<img src="../assets/inteli.png">

## Sumário

[1. Introdução](#c1)

[2. Metodologia](#c2)

[3. Desenvolvimento e Resultados](#c3)

[4. Conclusões e Recomendações](#c4)

[5. Referências](#c5)

<br>


# <a name="c1"></a>1. Introdução (sprint 1)

&nbsp;&nbsp;&nbsp;&nbsp;O projeto consiste no desenvolvimento de uma solução de Internet das Coisas (IoT) em parceria com o Instituto Apontar, uma instituição fundada em 1950, dedicada a apoiar, auxiliar e acompanhar crianças e jovens com altas habilidades/superdotação. O Instituto é uma referência na área educacional e trabalha para promover o desenvolvimento dessas crianças e jovens, contribuindo para o fortalecimento de suas competências e habilidades.

&nbsp;&nbsp;&nbsp;&nbsp;O problema identificado no Instituto está relacionado à gestão manual da presença dos alunos. O processo atual de controle de entrada e saída nas dependências é pouco eficiente e suscetível a falhas. Assim, é necessária uma solução que automatize a metrificação da presença dos alunos e colaboradores de forma ágil e precisa, permitindo um acompanhamento mais eficiente.

## 1.1 Objetivos

&nbsp;&nbsp;&nbsp;&nbsp;O principal objetivo do Instituto Apontar é otimizar o acompanhamento e gestão do tempo de permanência dos alunos e colaboradores em suas instalações, garantindo maior controle, segurança e precisão nos registros de presença.

**Objetivo geral:**
Automatizar o controle de entrada e saída de alunos e colaboradores, melhorando a gestão de dados de presença e eliminando possíveis erros humanos.

**Objetivos específicos:**

- Monitorar de forma precisa os horários de entrada e saída dos alunos e dos colaboradores.
- Integrar as informações de presença em tempo real a uma planilha do Google.
- Proporcionar maior segurança no acesso às dependências.
- Reduzir o tempo gasto no processo manual de controle.
- Levantar métricas que permitem acompanhar melhor os alunos.

## 1.2 Proposta da solução

&nbsp;&nbsp;&nbsp;&nbsp;A solução proposta é um sistema de controle de presença que utiliza dispositivos de IoT e biometria, especificamente um leitor de impressões digitais. Este sistema será responsável por registrar automaticamente os horários de entrada e saída de alunos e colaboradores nas dependências do Instituto Apontar. Cada aluno e colaborador terá sua impressão digital cadastrada no sistema, permitindo que, ao realizar a leitura da digital, seja automaticamente registrado o horário de entrada ou saída no sistema.

&nbsp;&nbsp;&nbsp;&nbsp;O sistema integrará hardware (o leitor biométrico) com um software de gestão de presença, que, por sua vez, será vinculado a uma planilha do Google. Assim, todas as informações capturadas pelo leitor de digitais serão enviadas em tempo real para essa planilha, onde poderão ser acessadas e monitoradas pelos gestores e administradores do Instituto. Esse banco de dados será atualizado continuamente, permitindo consultas detalhadas sobre o tempo de permanência de cada aluno ou colaborador.

&nbsp;&nbsp;&nbsp;&nbsp;Além de registrar a frequência, o sistema também permitirá a geração de relatórios automáticos com base nos dados registrados, oferecendo uma visão clara de quantas vezes cada aluno compareceu ao Instituto em uma semana, mês ou ano, assim como possíveis atrasos ou faltas. Para o protótipo inicial, o foco será na implementação do controle de entrada por digital, junto à integração com a planilha de logs de horários.

&nbsp;&nbsp;&nbsp;&nbsp;Esse sistema será configurado para funcionar dentro dos horários estabelecidos pelo Instituto, permitindo a liberação de acesso apenas nos momentos programados. A solução visa não apenas substituir o controle manual de presença, mas também fornecer uma base de dados robusta que poderá ser usada para monitorar o desempenho de frequência dos alunos e a assiduidade dos colaboradores.

## 1.3 Justificativa

&nbsp;&nbsp;&nbsp;&nbsp;A implementação da solução proposta apresenta uma série de benefícios significativos para o Instituto Apontar. Primeiramente, o sistema de leitura de digitais automatiza um processo que atualmente é feito manualmente, reduzindo erros humanos, como registros incorretos ou a falta de dados completos. A digitalização do controle de presença também proporciona uma economia de tempo para os funcionários, permitindo que se concentrem em atividades mais importantes do que a coleta manual de informações.


&nbsp;&nbsp;&nbsp;&nbsp;A integração do sistema com o Google Planilhas permite uma gestão eficaz e transparente dos dados, com a vantagem de que todas as informações podem ser acessadas em tempo real por qualquer dispositivo conectado à internet. Essa funcionalidade facilita o acompanhamento diário, semanal e até anual da frequência dos alunos e colaboradores, gerando um histórico completo de acessos.

&nbsp;&nbsp;&nbsp;&nbsp;Além disso, a solução aumenta a segurança do ambiente, uma vez que o controle de acesso é feito de forma biométrica, o que garante que apenas indivíduos autorizados possam entrar nas dependências. Esse controle automatizado ajuda a evitar situações em que os alunos ou colaboradores possam deixar o local sem o devido registro de saída, contribuindo para uma gestão mais eficiente dos espaços.

&nbsp;&nbsp;&nbsp;&nbsp;Por fim, ao oferecer um sistema que pode ser expandido no futuro para outras tecnologias biométricas, como reconhecimento facial, a solução se mostra flexível e adaptável às necessidades futuras do Instituto. O diferencial dessa solução está em sua capacidade de integração com ferramentas já conhecidas pela equipe do Instituto, como o Google Workspace, e em sua potencial escalabilidade para incorporar novos recursos conforme o projeto evolui.

# <a name="c2"></a>2. Metodologia (sprint 3)

_Descreva as etapas da metodologia RM-ODP que foram utilizadas para o desenvolvimento, citando o referencial teórico. Você deve apenas enunciar os métodos, sem dizer ainda como ele foi aplicado e quais resultados obtidos._

# <a name="c3"></a>3. Desenvolvimento e Resultados 

## 3.1. Domínio de Fundamentos de Negócio

_Link para os templates de negócios: https://drive.google.com/drive/folders/1lTqisJ_gxxtc5J5aXM8ula2kQ4MsII_M?usp=sharing_

### 3.1.1. Contexto da Indústria (sprint 1)	

_O aluno deve fornecer informações sobre a concorrência (mínimo 3 competidores - 1 parágrafo; modelo de negócio - 1 parágrafo, e tendências - 1 parágrafo). Considere o setor do parceiro. Por exemplo, se o parceiro for a Rede Gazeta, o setor de Televisão.<br>
<br>
A análise de 5 forças deve ser feita considerando também o parceiro, o aluno deve preencher o template disponibilizado. No link a seguir há indicações de como avaliar as 5 forças: https://rockcontent.com/br/blog/5-forcas-de-porter/_

### 3.1.2. Análise SWOT (sprint 1)	

_A entrega deve ser realizada no formato de quadrante (template), semelhante ao template disponibilizado. Em forças e fraquezas considerar aspectos internos e em oportunidades e ameaças, aspectos externos. Essa análise deve ser feita com relação ao parceiro, por exemplo a Rede Gazeta._   

### 3.1.3. Descrição da Solução a ser Desenvolvida (sprint 1)	

#### 3.1.3.1 Qual é o problema a ser resolvido

#### 3.1.3.2 Qual a solução proposta (visão de negócios)

#### 3.1.3.3 Como a solução proposta deverá ser utilizada

#### 3.1.3.4 Quais os benefícios trazidos pela solução proposta

#### 3.1.3.5 Qual será o critério de sucesso e qual medida será utilizada para o avaliar
	
### 3.1.4. Value Proposition Canvas (sprint 1)	

_O Canvas da proposta de valor deve ser feito considerando a solução que vocês estão desenvolvendo. Usar o template disponível no drive da turma._     

### 3.1.5. Matriz de Riscos (sprint 1)	

_A Matriz de Risco deve ser desenhada considerando o projeto que os alunos estão criando. Deve ser entregue no template disponível no drive da turma. Os alunos devem enumerar os riscos, distribuí-los na matriz e justificar suas decisões._     

### 3.1.6. Política de Privacidade de acordo com a LGPD (sprint 1)	

_A Política de privacidade para o projeto de acordo com a LGPD deve ser escrita considerando o projeto que os alunos estão criando. Os pontos a seguir precisam ser apresentados. O aluno pode utilizar  o Gerador de Política de Privacidade (https://www.nuvemshop.com.br/ferramentas/gerador-politica-de-privacidade), criado pela Nuvemshop e, de acordo com a empresa, já adaptado a LGPD para ter uma prévia e ajustar de acordo com o seu projeto._

#### 3.1.6.1 Informações gerais sobre a empresa / organização

#### 3.1.6.2 Informações sobre o tratamento de dados

#### 3.1.6.3 Quais são os dados coletados

#### 3.1.6.4 Onde os dados são coletados 

#### 3.1.6.5 Para quais finalidades os dados serão utilizadas

#### 3.1.6.6 Onde os dados ficam armazenados 

#### 3.1.6.7 Qual o período de armazenamento dos dados (retenção)

#### 3.1.6.8 Uso de cookies e/ou tecnologias semelhantes

#### 3.1.6.9 Com quem esses dados são compartilhados (parceiros, fornecedores, subcontratados)

#### 3.1.6.10 Informações sobre medidas de segurança adotadas pela empresa

#### 3.1.6.11 Orientações sobre como a empresa/organização atende aos direitos dos usuários

#### 3.1.6.12 Informações sobre como o titular de dados pode solicitar e exercer os seus direitos

#### 3.1.6.13 Informações de contato do Data Protection Officer (DPO) ou encarregado de proteção de dados da organização


### 3.1.7. Bill of Material (BOM) (sprint 1)
_BOM (Bill of Material) pode ser definido como uma lista completa de materiais, que detalha todos os itens necessários para construir, fabricar ou reparar um produto. Deve-se preencher o template fornecido.




## 3.2. Domínio de Fundamentos de Experiência de Usuário 

### 3.2.1. Personas (sprint 1)	

_Coloque aqui suas Personas:_
- _Representação fictícia do público-alvo._
- _Baseada em dados reais e pesquisas._
- _Humaniza o público, facilitando decisões centradas no usuário._
- _Trabalhar na criação de pelo menos uma Persona_

### 3.2.2. Jornada do Usuário e Storyboard (sprint 2)	

_Coloque aqui seu Mapa de Jornada do Usuário:_
- _Ferramenta visual da sequência de interações do usuário._
- _Retrata sentimentos, obstáculos e satisfação ao longo de um processo._
- _Identifica oportunidades de melhoria na experiência._
- _Fazer pelo menos um mapa de jornada do usuário_

_Coloque aqui seu Storyboard:_
- _Ilustração sequencial da interação do usuário com a solução._
- _Enfatiza fluxo, interações e narrativa visual._
- _Destaca pontos de atrito ou oportunidades na experiência._
- _Criar ao menos um storyboard._

## 3.3. Solução Técnica	

_Nesta seção, detalhe a especificação da solução, de acordo com o disposto nas subseções._

### 3.3.1. Requisitos Funcionais (sprint 1)	
---
**RF01**: Coleta de dados

**Descrição:** O sistema deve realizar a leitura da digital de colaboradores e alunos da instituição.

**Regra de Negócio**: Apenas digitais previamente cadastradas serão reconhecidas pelo sistema.

**Prioridade:**

---
**RF02**: Registro de horário de entrada e saída

**Descrição:** O sistema deve registrar o horário exato de entrada e saída de cada colaborador e aluno ao realizar a leitura da digital.

**Regra de Negócio**: O registro deve ser automático e ocorrer imediatamente após a leitura da digital.

**Prioridade:**

---
**RF03**: Envio dos dados para a planilha

**Descrição:** O sistema deve enviar os dados de entrada e saída, incluindo o nome do usuário, para uma planilha do Google em tempo real.

**Regra de Negócio**: A conexão com a internet deve estar ativa e segura para que os dados sejam enviados corretamente para a planilha.

**Prioridade:**

---
**RF04**: Controle de Registro e Saída

**Descrição:** O sistema deve garantir que, ao sair, o colaborador ou aluno passe novamente pelo leitor de digital para registrar o horário de saída.

**Regra de Negócio**: Cada usuário deve ter tanto o horário de entrada quanto o de saída registrado para controle de presença completo.

**Prioridade:**

---
**RF05**: Consulta de registros em tempo real

**Descrição:** O sistema deve permitir que administradores consultem as planilhas de registros de entrada e saída em tempo real através de um dashboard.

**Regra de Negócio**: Apenas usuários com privilégios administrativos podem acessar e modificar as informações na planilha do Google.

**Prioridade:**

---
**RF06**: Alerta de falta de registro de saída

**Descrição:** O sistema deve alertar os administradores caso algum colaborador ou aluno não tenha registrado a saída após um determinado horário.

**Regra de Negócio**: O alerta será enviado somente se o horário de saída não for registrado até um limite pré-definido.

**Prioridade:**

---

**RF07:** Alerta de ausência de registro de entrada por muito tempo

**Descrição**: O sistema deve alertar os administradores caso algum colaborador ou aluno não esteja registrando alguma entrada durante um período de dias.

**Regra de Negócio:** O alerta será enviado apenas se não haver o registro de entrada de um aluno ou colaborador durante uma quantidade de dias pré-definidos.

**Prioridade:**

---

**RF08:**

Destravar porta de entrada do instituto para os colaboradores

**Descrição:**

O sistema deve destravar a porta de entrada do instituto automaticamente para colaboradores ao reconhecer o usuário.

**Regra de Negócio:**

A digital precisa estar previamente cadastrada no sistema, e o destravamento só ocorre em horários permitidos para entrada e saída.

**Prioridade:**

---

**RF09: Professor validar a presença novamente dos alunos**

**Descrição:**

Quando os alunos estiverem na sala, o professor deve validar novamente a presença, garantindo que alunos que não registraram a digital na entrada possam ter a presença confirmada.

**Regra de Negócio:**

A validação feita pelo professor substitui a leitura de digital, e apenas alunos presentes em sala podem ser validados.

**Prioridade:**


---
**RF10: Notificação e abertura de porta por maçaneta digital**

**Descrição:**

Ao colocar a digital na entrada do instituto, uma notificação deve ser enviada ao professor, que pode verificar as câmeras de segurança e liberar o aluno remotamente através de uma maçaneta digital. Alternativamente, o professor pode abrir a porta automaticamente ao colocar sua própria digital.

**Regra de Negócio:**

A digital do professor deve estar registrada no sistema para que ele possa abrir a porta remotamente, e apenas professores autorizados têm essa permissão.

**Prioridade:**

---

### 3.3.2. Requisitos Não Funcionais (sprint 2)	

_Descreva quais são os requisitos não funcionais e sua relação com aspectos de qualidade seguindo a norma ISO25010 (visão de aspectos de qualidade). Evolua estes requisitos conforme o desenvolvimento do projeto._

| **RNF#** | **Descrição** | **Aspecto de qualidade** | 
|----------|----------|----------|
|RNF01|Ex. O painel dashboard deve estar disponível 99% do tempo|Ex. Disponibilidade|
|RNF02|Preencha aqui seus requisitos|Preencha aqui o aspecto de qualidade|

### 3.3.4. Arquitetura da Solução (sprint 3)

_Vídeo de explicação sobre a arquitetura da solução: (coloque aqui o link do vídeo)_

_Descreva a arquitetura técnica da solução de forma detalhada (visão de arquitetura).

Justifique como a arquitetura suporta os requisitos funcionais e não funcionais.

O diagrama de arquitetura deve:_
- _Mostrar microcontroladores, incluindo descrições de sua função no sistema (por exemplo: "Irá processar o sinal dos sensores a cada X minutos")_
- _Mostrar sensores, incluindo descrição de função e especificações técnicas do tipo de informação que será coletada_
- _Mostrar apresentadores de informação (displays), incluindo descrição de que tipo de informação será apresentada (por exemplo, "Mostrar temperatura dos sensores")_
- _Mostrar atuadores, caso existam na solução, incluindo descrições do que irão acionar (por exemplo, "Ligar motor de irrigação durante x minutos")_
- _Mostrar o broker MQTT e o dashboard que é a interface do usuário_
- _Mostrar ligações entre os elementos (com fio ou sem fio) – incluindo conexões com sensores e atuadores, conexão com WiFi, entre outros_


### 3.3.5. Arquitetura do Protótipo(sprint 4)	

_Vídeo de explicação sobre a arquitetura do protótipo físico: (coloque aqui o link do vídeo)_

_Descreva as tecnologias utilizadas de forma detalhada (visão de tecnologia).

Descreva a arquitetura usando um diagrama de blocos similar à visão anterior, porém especificando as tecnologias utilizadas. O diagrama de arquitetura deve:_
- _Mostrar microcontroladores, incluindo descrições de sua função no sistema (por exemplo: "Irá processar o sinal dos sensores a cada X minutos")_
- _Mostrar sensores, incluindo descrição de função e especificações técnicas do tipo de informação que será coletada_
- _Mostrar apresentadores de informação (displays), incluindo descrição de que tipo de informação será apresentada (por exemplo, "Mostrar temperatura dos sensores")_
- _Mostrar atuadores, caso existam na solução, incluindo descrições do que irão acionar (por exemplo, "Ligar motor de irrigação durante x minutos")_
- _Mostrar o broker MQTT e o dashboard que é a interface do usuário_
- _Mostrar ligações entre os elementos (com fio ou sem fio) – incluindo conexões com sensores e atuadores, conexão com WiFi, entre outros._
_Faça uma tabela dos possíveis componentes utilizados. Todos os componentes devem estar presentes na arquitetura._

| **Componente** | **Descrição** | **Tipo** | 
|----------|----------|----------|
|E.g. ESP32 WROOM 32 Devkit|E.g. Trata-se de um microcontrolador amplamente usado na indústria e em projetos educacionais, que possui interfaces mais amigáveis para conexão de componentes diversos...|E.g. Microcontrolador|
|E.g. sensor XPTO|E.g. Este sensor mede o sinal de XYZ em unidades q/s, e possui tolerância de abcd...|E.g. Sensor|

### 3.3.6. Arquitetura Refinada da Solução (sprint 5)	

_Descreva a revisão da arquitetura técnica da solução de forma detalhada (visão de arquitetura). <br>

Justifique como a arquitetura suporta os requisitos funcionais e não funcionais. <br>

A revisão deverá incluir comentários sobre cada ponto levantado, mostrando como os ajustes foram realizados, além da descrição da arquitetura revisada._


## 3.4. Resultados	

_Nesta seção, detalhe os resultados obtidos com a implementação, de acordo com o disposto nas subseções._

### 3.4.1.Protótipo Inicial do Projeto usando o Simulador Wokwi (sprint 1)

_Preencha aqui o link para o protótipo inicial no Wokwi_

_Abaixo você deve registrar diversas situações de teste, indicando exemplos de leitura (entrada) e escrita (saída) apresentadas pelo seu sistema no simulador. Estes registros serão utilizados para testar seus componentes, portanto, descreva várias situações, incluindo não apenas casos de sucesso, mas também de possíveis falhas nas leituras de entradas e saídas. <br>
Siga as nomenclaturas e convenções já utilizadas anteriormente, e não se esqueça dos alinhamentos de negócios e experiência do usuário para pensar em situações representativas. Inclua figuras do simulador e descreva os testes realizados para ilustrar o funcionamento do protótipo simulado. A tabela a seguir serve como exemplo._

**#** | **Bloco** | **Componente de entrada** | **Leitura da entrada** | **Componente de saída** | **Leitura da saída** | **Descrição**
|----------|----------|----------|----------|----------|----------|----------|
|01|ex. medidor de umidade relativa do ar|ex. “sensor de umidade XPTO”| < 100 | ex. led amarelo | piscante em intervalo de 1s | quando a umidade está baixa, o led amarelo pisca

### 3.4.2. Protótipo Físico do Projeto (offline) (sprint 2)	

_Aqui você deve registrar diversas situações de teste, indicando exemplos de leitura (entrada) e escrita (saída) apresentadas pelo seu sistema físico. Estes registros serão utilizados para testar seus componentes, portanto, descreva várias situações, incluindo não apenas casos de sucesso, mas também de possíveis falhas nas leituras de entradas e saídas. <br>
Siga as nomenclaturas e convenções já utilizadas anteriormente, e não se esqueça dos alinhamentos de negócios e experiência do usuário para pensar em situações representativas. Inclua figuras do protótipo físico e descrições dos testes realizados para ilustrar o funcionamento do protótipo. A tabela a seguir serve como exemplo._

**#** | **Descrição** | **Pré-condição** | **Procedimento de teste** | **Pós-condição/Resultado esperado** | **Observações** (opcional)
|----------|----------|----------|----------|----------|----------|
|01|ex. Verificação de conexão de rede bem-sucedida. | ex. O dispositivo está desligado.| ex. Ligue o dispositivo, aguarde alguns segundos e verifique se ele estabelece uma conexão bem-sucedida com a rede Wi-Fi. | ex. O LED verde indicador de conexão acende de forma contínua, sinalizando uma conexão bem-sucedida à rede. |

### 3.4.3. Protótipo do Projeto com MQTT e I2C (sprint 3)	

_Aqui você deve registrar diversas situações de uso de seu sistema como um todo, indicando exemplos de ação do usuário e resposta do sistema, apontando como o ambiente deverá estar configurado para receber a ação e produzir a resposta. Estes registros serão utilizados para testar seu sistema, portanto, descreva várias situações, incluindo não apenas casos de sucesso, mas também de falha nos comportamentos do sistema. <br>
Siga as nomenclaturas e convenções já utilizadas anteriormente, e não se esqueça dos alinhamentos de negócios e experiência do usuário para pensar em situações representativas. Inclua figuras do protótipo físico e dashboards, além de descrições dos testes realizados para ilustrar o funcionamento do protótipo. A tabela a seguir serve como exemplo._

**#** | **Configuração do ambiente** | **Ação do usuário** | **Resposta esperada do sistema** 
|----------|----------|----------|----------|
|01|ex. precisa de um computador conectado na interface, dois ou mais dispositivos que simulem o posicionamento de um item X no espaço físico etc. | ex. usuário logado busca a localização do item X, que está ativo e operando normalmente | ex. interface do sistema acessa os dados da última localização registrada do item X e apresenta, constando local e horário de última atualização | 

### 3.4.4. Protótipo Físico do Projeto (online) (sprint 4)	

_Aqui você deve registrar diversas situações de uso de seu sistema como um todo, indicando exemplos de ação do usuário e resposta do sistema, apontando como o ambiente deverá estar configurado para receber a ação e produzir a resposta. Estes registros serão utilizados para testar seu sistema, portanto, descreva várias situações, incluindo não apenas casos de sucesso, mas também de falha nos comportamentos do sistema. <br>
**Desta vez, utilize diagramas de sequência UML para descrever os fluxos de teste do sistema.** <br>
Siga as nomenclaturas e convenções já utilizadas anteriormente, e não se esqueça dos alinhamentos de negócios e experiência do usuário para pensar em situações representativas. Inclua figuras do protótipo físico e dashboards, além de descrições dos testes realizados para ilustrar o funcionamento do protótipo._

### 3.4.5. Protótipo Final do Projeto (sprint 5)	

_Registre as situações de uso do sistema revisadas utilizando a modelagem UML para descrever os fluxos de teste. <br>
Também inclua figuras da versão final do protótipo físico e dashboards, além de descrições dos testes realizados para ilustrar o funcionamento do protótipo._

## <a name="c4"></a>4. Conclusões e Recomendações

_Escreva, de forma resumida, sobre os principais resultados do seu projeto e faça recomendações formais ao seu parceiro de projeto em relação ao uso dessa solução. Você pode aproveitar este espaço para comentar sobre possíveis materiais extras._

## <a name="c5"></a>5. Referências

_Incluir as principais referências de seu projeto, para que seu parceiro possa consultar caso ele se interessar em aprofundar. Um exemplo de referência de livro e de site: <br>
LUCK, Heloisa. Liderança em gestão escolar. 4. ed. Petrópolis: Vozes, 2010. <br>
SOBRENOME, Nome. Título do livro: subtítulo do livro. Edição. Cidade de publicação: Nome da editora, Ano de publicação. <br>
Disponível em: https://adalove.inteli.edu.br/feed. Acesso em: 1 out. 2023 <br>
Disponível em: LINK DO SITE. Acesso em: Dia Mês Ano_
