import supabase from '../config/supabaseCliente.js';


// Listar todos os visitantes
export const getVisitante = async (req, res) => {
  try {
    const { data, error } = await supabase
      .from('visitante')
      .select('*');

    if (error) {
      return res.status(400).json({ error: error.message });
    }

    res.status(200).json(data);
  } catch (err) {
    res.status(500).json({ error: 'Erro no servidor', details: err.message });
  }
};

// Criar um novo visitante
export const createVisitante = async (req, res) => {
  const {
    nome,
    data,
    horario_entrada,
    horario_saida,
    cpf,
    email,
    senha
  } = req.body;

  try {
    const { data: newVisitante, error } = await supabase
      .from('visitante')
      .insert([{
        nome,
        data,
        horario_entrada,
        horario_saida,
        cpf,
        email,
        senha
      }]);

    if (error) {
      return res.status(400).json({ error: error.message });
    }

    res.status(201).json({ 
      message: 'Visitante registrado com sucesso', 
      data: newVisitante 
    });
  } catch (err) {
    res.status(500).json({ 
      error: 'Erro no servidor', 
      details: err.message 
    });
  }
};

// Atualizar um visitante
export const updateVisitante = async (req, res) => {
  const { id } = req.params;
  const {
    nome,
    data,
    horario_entrada,
    horario_saida,
    cpf,
    email,
    senha
  } = req.body;

  try {
    const { data: updatedVisitante, error } = await supabase
      .from('visitante')
      .update({
        nome,
        data,
        horario_entrada,
        horario_saida,
        cpf,
        email,
        senha
      })
      .eq('id', id);

    if (error) {
      return res.status(400).json({ 
        success: false, 
        message: error.message 
      });
    }

    res.status(200).json({ 
      success: true, 
      data: updatedVisitante 
    });
  } catch (err) {
    console.error('Erro ao atualizar visitante:', err.message);
    res.status(500).json({ 
      success: false, 
      message: 'Erro ao atualizar visitante' 
    });
  }
};

// Deletar um visitante
export const deleteVisitante = async (req, res) => {
  const { id } = req.params;

  try {
    const { data, error } = await supabase
      .from('visitante')
      .delete()
      .eq('id', id);

    if (error) {
      return res.status(400).json({ 
        success: false, 
        message: error.message 
      });
    }

    res.status(200).json({ 
      success: true, 
      message: `Visitante com ID ${id} deletado com sucesso`, 
      data 
    });
  } catch (err) {
    console.error('Erro ao deletar visitante:', err.message);
    res.status(500).json({ 
      success: false, 
      message: 'Erro ao deletar visitante' 
    });
  }
};