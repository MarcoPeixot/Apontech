import supabase from "../config/supabaseCliente.js";

//Listar todos os acessos
export const getAccessLogs = async (req, res) => {
    try {
        const { data, error } = await supabase
            .from('access_logs')
            .select(`
                *,
                pessoa:id_pessoa (
                    nome
                )
            `);

        if (error) {
            return res.status(400).json({ error: error.message });
        }
        res.status(200).json(data);
    } catch (err) {
        res.status(500).json({ error: 'Erro no servidor', details: err.message });
    }
};

// Criar um novo acesso
export const createAccessLog = async (req, res) => {
    const {
        id_pessoa, // Incluído
        data,
        horario_entrada,
        horario_saida,
        tipo_acesso
    } = req.body;

    try {
        const { data: newAcesso, error } = await supabase
            .from('access_logs')
            .insert([{
                id_pessoa, // Incluído
                data,
                horario_entrada,
                horario_saida,
                tipo_acesso
            }]);

        if (error) {
            return res.status(400).json({ error: error.message });
        }

        res.status(201).json({
            message: 'Acesso registrado com sucesso',
            data: newAcesso
        });
    }
    catch (err) {
        res.status(500).json({
            error: 'Erro no servidor',
            details: err.message
        });
    }
};


