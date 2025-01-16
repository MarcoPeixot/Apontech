import React, { useState, useEffect } from "react";

const Modal = ({ professor, onClose }) => {
  const [formData, setFormData] = useState({
    nome: professor?.nome || "",
    data_nascimento: professor?.data_nascimento || "",
    horarios: professor?.horarios || "",
    cpf: professor?.cpf || "",
    nome_emergencia: professor?.nome_emergencia || "",
    contato_emergencia: professor?.contato_emergencia || "",
    tipo_acesso: professor?.tipo_acesso || "biometria",
    uuid_acesso: professor?.uuid_acesso || "",
    tipo_pessoa: "professor"
  });

  const [errors, setErrors] = useState({});
  const [isLoading, setIsLoading] = useState(false);
  const [errorMessage, setErrorMessage] = useState("");

  const generateUUID = () => {
    return 'xxxxxxxx-xxxx-4xxx-yxxx-xxxxxxxxxxxx'.replace(/[xy]/g, function(c) {
      const r = Math.random() * 16 | 0;
      const v = c === 'x' ? r : (r & 0x3 | 0x8);
      return v.toString(16);
    });
  };

  useEffect(() => {
    if (!professor?.id_pessoa && !formData.uuid_acesso) {
      setFormData(prev => ({
        ...prev,
        uuid_acesso: generateUUID()
      }));
    }
  }, []);

  const validateForm = () => {
    const newErrors = {};

    // Validação do nome
    if (!formData.nome.trim()) {
      newErrors.nome = "Nome é obrigatório";
    } else if (formData.nome.length < 3) {
      newErrors.nome = "Nome deve ter no mínimo 3 caracteres";
    }

    // Validação do CPF
    const cpfRegex = /^\d{3}\.\d{3}\.\d{3}-\d{2}$|^\d{11}$/;
    if (!formData.cpf) {
      newErrors.cpf = "CPF é obrigatório";
    } else if (!cpfRegex.test(formData.cpf)) {
      newErrors.cpf = "CPF inválido (formato: 000.000.000-00)";
    }

    // Validação da data de nascimento
    if (!formData.data_nascimento) {
      newErrors.data_nascimento = "Data de nascimento é obrigatória";
    } else {
      const date = new Date(formData.data_nascimento);
      const today = new Date();
      if (date > today) {
        newErrors.data_nascimento = "Data de nascimento não pode ser futura";
      }
    }

    // Validação dos horários
    if (!formData.horarios) {
      newErrors.horarios = "Horários são obrigatórios";
    } else {
      
    }

    // Validação do contato de emergência
    if (!formData.nome_emergencia) {
      newErrors.nome_emergencia = "Nome do contato de emergência é obrigatório";
    }

    // Validação do telefone de emergência
    const phoneRegex = /^\(?[1-9]{2}\)? ?(?:[2-8]|9[1-9])[0-9]{3}-?[0-9]{4}$/;
    if (!formData.contato_emergencia) {
      newErrors.contato_emergencia = "Contato de emergência é obrigatório";
    } else if (!phoneRegex.test(formData.contato_emergencia)) {
      newErrors.contato_emergencia = "Telefone inválido";
    }

    // Validação do tipo de acesso
    const tiposAcessoValidos = ["biometria", "cartao", "senha"];
    if (!tiposAcessoValidos.includes(formData.tipo_acesso.toLowerCase())) {
      newErrors.tipo_acesso = "Tipo de acesso deve ser: biometria, cartao ou senha";
    }

    setErrors(newErrors);
    return Object.keys(newErrors).length === 0;
  };

  const handleChange = (e) => {
    const { name, value } = e.target;
    setFormData({ ...formData, [name]: value });
    // Limpa o erro do campo quando ele é modificado
    if (errors[name]) {
      setErrors(prev => ({...prev, [name]: null}));
    }
  };

  const handleSave = async () => {
    if (!validateForm()) {
      setErrorMessage("Por favor, corrija os erros antes de salvar.");
      return;
    }

    setIsLoading(true);
    setErrorMessage("");

    const dataToSend = {
      ...formData,
      horarios: formData.horarios
    };

    const isEditing = professor?.id_pessoa;
    const url = isEditing 
      ? `http://localhost:3000/api/pessoas/${professor.id_pessoa}`
      : "http://localhost:3000/api/pessoas";
    const method = isEditing ? "PUT" : "POST";

    try {
      const response = await fetch(url, {
        method,
        headers: {
          "Content-Type": "application/json",
        },
        body: JSON.stringify(dataToSend),
      });

      if (!response.ok) {
        const errorData = await response.json();
        throw new Error(errorData.message || "Erro ao salvar os dados.");
      }

      const result = await response.json();
      console.log("Dados salvos com sucesso:", result);
      onClose();
    } catch (error) {
      console.error("Erro ao salvar os dados:", error.message);
      setErrorMessage(error.message);
    } finally {
      setIsLoading(false);
    }
  };

  return (
    <div className="modal-overlay">
      <div className="modal-content">
        <h2 className="font-bold mb-4">{professor ? "Editar Professor" : "Adicionar Professor"}</h2>
        {errorMessage && <p className="text-red-500 mb-4">{errorMessage}</p>}
        
        <div className="mb-4">
          <label className="block mb-2">Nome:</label>
          <input
            className={`input-field w-full p-2 border rounded ${errors.nome ? 'border-red-500' : 'border-gray-300'}`}
            name="nome"
            value={formData.nome}
            onChange={handleChange}
            placeholder="Nome completo"
          />
          {errors.nome && <p className="text-red-500 text-sm mt-1">{errors.nome}</p>}
        </div>

        <div className="mb-4">
          <label className="block mb-2">CPF:</label>
          <input
            className={`input-field w-full p-2 border rounded ${errors.cpf ? 'border-red-500' : 'border-gray-300'}`}
            name="cpf"
            value={formData.cpf}
            onChange={handleChange}
            placeholder="000.000.000-00"
          />
          {errors.cpf && <p className="text-red-500 text-sm mt-1">{errors.cpf}</p>}
        </div>

        <div className="mb-4">
          <label className="block mb-2">Data de Nascimento:</label>
          <input
            className={`input-field w-full p-2 border rounded ${errors.data_nascimento ? 'border-red-500' : 'border-gray-300'}`}
            name="data_nascimento"
            value={formData.data_nascimento}
            onChange={handleChange}
            type="date"
          />
          {errors.data_nascimento && <p className="text-red-500 text-sm mt-1">{errors.data_nascimento}</p>}
        </div>

        <div className="mb-4">
          <label className="block mb-2">Horários:</label>
          <input
            className={`input-field w-full p-2 border rounded ${errors.horarios ? 'border-red-500' : 'border-gray-300'}`}
            name="horarios"
            value={formData.horarios}
            onChange={handleChange}
            placeholder="Ex: 08:00, 10:00, 14:00"
          />
          {errors.horarios && <p className="text-red-500 text-sm mt-1">{errors.horarios}</p>}
        </div>

        <div className="mb-4">
          <label className="block mb-2">Nome do Contato de Emergência:</label>
          <input
            className={`input-field w-full p-2 border rounded ${errors.nome_emergencia ? 'border-red-500' : 'border-gray-300'}`}
            name="nome_emergencia"
            value={formData.nome_emergencia}
            onChange={handleChange}
            placeholder="Nome do contato"
          />
          {errors.nome_emergencia && <p className="text-red-500 text-sm mt-1">{errors.nome_emergencia}</p>}
        </div>

        <div className="mb-4">
          <label className="block mb-2">Contato de Emergência:</label>
          <input
            className={`input-field w-full p-2 border rounded ${errors.contato_emergencia ? 'border-red-500' : 'border-gray-300'}`}
            name="contato_emergencia"
            value={formData.contato_emergencia}
            onChange={handleChange}
            placeholder="(00) 00000-0000"
          />
          {errors.contato_emergencia && <p className="text-red-500 text-sm mt-1">{errors.contato_emergencia}</p>}
        </div>

        <div className="mb-4">
          <label className="block mb-2">Tipo de Acesso:</label>
          <select
            className={`input-field w-full p-2 border rounded ${errors.tipo_acesso ? 'border-red-500' : 'border-gray-300'}`}
            name="tipo_acesso"
            value={formData.tipo_acesso}
            onChange={handleChange}
          >
            <option value="biometria">Biometria</option>
            <option value="cartao">Cartão</option>
            <option value="senha">Senha</option>
          </select>
          {errors.tipo_acesso && <p className="text-red-500 text-sm mt-1">{errors.tipo_acesso}</p>}
        </div>

        <div className="flex justify-end gap-4">
          <button 
            className="px-4 py-2 bg-gray-300 rounded hover:bg-gray-400"
            onClick={onClose}
          >
            Cancelar
          </button>
          <button 
            className="px-4 py-2 bg-blue-500 text-white rounded hover:bg-blue-600 disabled:bg-blue-300"
            onClick={handleSave}
            disabled={isLoading}
          >
            {isLoading ? "Salvando..." : "Salvar"}
          </button>
        </div>
      </div>
    </div>
  );
};

export default Modal;