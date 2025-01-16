import supabase from '../config/supabaseCliente.js';
import mqtt from 'mqtt';

// Configurações do broker MQTT
const brokerUrl = 'wss://test.mosquitto.org:8081/mqtt';
const topic = 'apontech/cadastro';


// Conecta ao broker MQTT
const mqttClient = mqtt.connect(brokerUrl);

// Lida com eventos de conexão
mqttClient.on('connect', () => {
  console.log('Conectado ao broker MQTT via WebSocket!');
});

mqttClient.on('error', (err) => {
  console.error('Erro na conexão MQTT:', err.message);
});

// Função para publicar mensagem no tópico MQTT
const publishMessage = (message) => {
  if (mqttClient.connected && message) {
    const messageString = JSON.stringify(message);
    mqttClient.publish(topic, messageString);
    console.log(`Mensagem enviada para o tópico "${topic}":`, message);
    return true;
  } else {
    console.warn('Cliente MQTT não conectado ou mensagem vazia');
    return false;
  }
};

// Controller para acionar o cadastro de biometria via MQTT
export const acionarCadastroBiometria = async (req, res) => {
  const { id_pessoa } = req.body;

  try {
    // Verifica se o ID da pessoa foi fornecido
    if (!id_pessoa) {
      return res.status(400).json({ 
        success: false, 
        message: 'ID da pessoa é obrigatório' 
      });
    }

    // Verifica se a pessoa existe no banco
    const { data: pessoa, error: pessoaError } = await supabase
      .from('pessoa')
      .select('*')
      .eq('id_pessoa', id_pessoa)
      .single();

    if (pessoaError || !pessoa) {
      return res.status(404).json({ 
        success: false, 
        message: 'Pessoa não encontrada' 
      });
    }

    // Mensagem para o ESP com os dados necessários
    const message = {
      action: 'cadastro_biometria',
      id_pessoa: id_pessoa,
      nome: pessoa.nome,
      timestamp: new Date().toISOString()
    };

    // Publica a mensagem no tópico MQTT
    const published = publishMessage(message);

    if (!published) {
      throw new Error('Falha ao publicar mensagem MQTT');
    }

    // Atualiza o status de cadastro da biometria no banco
    const { error: updateError } = await supabase
      .from('pessoa')
      .update({ biometria_em_cadastro: true })
      .eq('id_pessoa', id_pessoa);

    if (updateError) {
      console.error('Erro ao atualizar status de cadastro:', updateError);
    }

    res.status(200).json({ 
      success: true, 
      message: 'Ação de cadastro de biometria iniciada',
      data: message 
    });

  } catch (err) {
    console.error('Erro ao acionar cadastro de biometria:', err.message);
    res.status(500).json({ 
      success: false, 
      message: 'Erro ao acionar cadastro de biometria',
      error: err.message 
    });
  }
};


// Listar pessoas filtradas pelo tipo_pessoa (aluno, professor, visitante)
export const getPessoasByTipo = async (req, res) => {
  const { tipo_pessoa } = req.params; // Obtem o tipo_pessoa da URL
  try {
    const { data, error } = await supabase
      .from('pessoa')
      .select('*')
      .eq('tipo_pessoa', tipo_pessoa); // Filtra por tipo_pessoa

    if (error) {
      return res.status(400).json({ error: error.message });
    }

    res.status(200).json(data); // Retorna a lista filtrada
  } catch (err) {
    res.status(500).json({ error: 'Erro no servidor', details: err.message });
  }
};

// Criar uma nova pessoa
export const createPessoa = async (req, res) => {
  const {
    nome,
    cpf,
    data_nascimento,
    nome_emergencia,
    contato_emergencia,
    tipo_acesso,
    uuid_acesso,
    tipo_pessoa,
    horarios
  } = req.body; // Obtem os dados do corpo da requisição

  try {
    const { data, error } = await supabase.from('pessoa').insert([{
      nome,
      cpf,
      data_nascimento,
      nome_emergencia,
      contato_emergencia,
      tipo_acesso,
      uuid_acesso,
      tipo_pessoa,
      horarios
    }]);

    if (error) {
      return res.status(400).json({ error: error.message });
    }

    res.status(201).json({ message: 'Pessoa criada com sucesso', data });
  } catch (err) {
    res.status(500).json({ error: 'Erro no servidor', details: err.message });
  }
};

// Método para atualizar uma pessoa
export const updatePessoa = async (req, res) => {
    const { id } = req.params; // ID da pessoa para atualizar
    const {
      nome,
      cpf,
      data_nascimento,
      nome_emergencia,
      contato_emergencia,
      tipo_acesso,
      uuid_acesso,
      tipo_pessoa,
      horarios
    } = req.body;
  
    try {
      const { data, error } = await supabase
        .from('pessoa')
        .update({
          nome,
          cpf,
          data_nascimento,
          nome_emergencia,
          contato_emergencia,
          tipo_acesso,
          uuid_acesso,
          tipo_pessoa,
          horarios
        })
        .eq('id_pessoa', id); // Atualiza onde o ID corresponde
  
      if (error) {
        return res.status(400).json({ success: false, message: error.message });
      }
  
      res.status(200).json({ success: true, data });
    } catch (err) {
      console.error('Erro ao atualizar pessoa:', err.message);
      res.status(500).json({ success: false, message: 'Erro ao atualizar pessoa' });
    }
  };
  
  // Método para deletar uma pessoa
  export const deletePessoa = async (req, res) => {
    const { id } = req.params; // ID da pessoa para deletar
  
    try {
      const { data, error } = await supabase
        .from('pessoa')
        .delete()
        .eq('id_pessoa', id); // Deleta onde o ID corresponde
  
      if (error) {
        return res.status(400).json({ success: false, message: error.message });
      }
  
      res.status(200).json({ success: true, message: `Pessoa com ID ${id} deletada com sucesso`, data });
    } catch (err) {
      console.error('Erro ao deletar pessoa:', err.message);
      res.status(500).json({ success: false, message: 'Erro ao deletar pessoa' });
    }
  };
