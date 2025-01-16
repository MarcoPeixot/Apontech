import supabase from '../config/supabaseCliente.js';
import mqtt from 'mqtt';

const brokerUrl = 'wss://test.mosquitto.org:8081/mqtt';
const presencaTopic = 'apontech/presenca';

const mqttClient = mqtt.connect(brokerUrl);

// Configuração do subscriber MQTT
mqttClient.on('connect', () => {
  console.log('Conectado ao broker MQTT para presença');
  mqttClient.subscribe(presencaTopic, (err) => {
    if (err) {
      console.error('Erro ao subscrever no tópico:', err);
    } else {
      console.log(`Subscrito no tópico: ${presencaTopic}`);
    }
  });
});

// Listener para mensagens de presença
mqttClient.on('message', async (topic, message) => {
  if (topic === presencaTopic) {
    try {
      const presencaData = JSON.parse(message.toString());
      await registrarPresenca(presencaData);
    } catch (error) {
      console.error('Erro ao processar mensagem de presença:', error);
    }
  }
});

// Função para registrar presença no banco
const registrarPresenca = async (presencaData) => {
  const { id_pessoa } = presencaData;

  try {
    // Verifica se a pessoa existe
    const { data: pessoa, error: pessoaError } = await supabase
      .from('pessoa')
      .select('*')
      .eq('id_pessoa', id_pessoa)
      .single();

    if (pessoaError || !pessoa) {
      throw new Error('Pessoa não encontrada');
    }

    // Verifica se já existe registro de entrada para hoje
    const hoje = new Date().toISOString().split('T')[0];
    const { data: registroExistente, error: registroError } = await supabase
      .from('access_logs')
      .select('*')
      .eq('id_pessoa', id_pessoa)
      .eq('data', hoje)
      .is('horario_saida', null)
      .single();

    const horaAtual = new Date().toLocaleTimeString();

    if (!registroExistente) {
      // Registra entrada
      const { error: createError } = await supabase
        .from('access_logs')
        .insert([{
          id_pessoa,
          data: hoje,
          horario_entrada: horaAtual,
          tipo_acesso: 'biometrico'
        }]);

      if (createError) throw createError;
      console.log(`Entrada registrada para pessoa ${id_pessoa}`);
    } else {
      // Registra saída
      const { error: updateError } = await supabase
        .from('access_logs')
        .update({ horario_saida: horaAtual })
        .eq('id', registroExistente.id);

      if (updateError) throw updateError;
      console.log(`Saída registrada para pessoa ${id_pessoa}`);
    }

  } catch (error) {
    console.error('Erro ao registrar presença:', error);
    throw error;
  }
};

// Endpoint para consultar presenças de uma pessoa
export const getPresencasPessoa = async (req, res) => {
  const { id_pessoa } = req.params;
  
  try {
    const { data, error } = await supabase
      .from('access_logs')
      .select('*')
      .eq('id_pessoa', id_pessoa)
      .order('data', { ascending: false });

    if (error) throw error;

    res.status(200).json({
      success: true,
      data
    });
  } catch (error) {
    res.status(500).json({
      success: false,
      message: 'Erro ao consultar presenças',
      error: error.message
    });
  }
};

// Endpoint para consultar presenças por período
export const getPresencasPeriodo = async (req, res) => {
  const { data_inicio, data_fim } = req.query;
  
  try {
    const { data, error } = await supabase
      .from('access_logs')
      .select(`
        *,
        pessoa:id_pessoa (
          nome,
          tipo_pessoa
        )
      `)
      .gte('data', data_inicio)
      .lte('data', data_fim)
      .order('data', { ascending: false });

    if (error) throw error;

    res.status(200).json({
      success: true,
      data
    });
  } catch (error) {
    res.status(500).json({
      success: false,
      message: 'Erro ao consultar presenças do período',
      error: error.message
    });
  }
};