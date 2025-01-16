import React, { useState } from "react";
import { v4 as uuidv4 } from 'uuid';

const Modal = ({ aluno, onClose }) => {
  const [formData, setFormData] = useState({
    nome: aluno?.nome || "",
    cpf: aluno?.cpf || "",
    data_nascimento: aluno?.data_nascimento || "",
    nome_emergencia: aluno?.nome_emergencia || "",
    contato_emergencia: aluno?.contato_emergencia || "",
    tipo_acesso: aluno?.tipo_acesso || "biometria",
    uuid_acesso: aluno?.uuid_acesso || uuidv4(),
    tipo_pessoa: aluno?.tipo_pessoa || "aluno",
  });

  const [errors, setErrors] = useState({});
  const [isLoading, setIsLoading] = useState(false);
  const [errorMessage, setErrorMessage] = useState("");

  // Função para validar CPF
  const validateCPF = (cpf) => {
    cpf = cpf.replace(/[^\d]/g, '');
    
    if (cpf.length !== 11) return false;
    
    if (/^(\d)\1{10}$/.test(cpf)) return false;
    
    let sum = 0;
    for (let i = 0; i < 9; i++) {
      sum += parseInt(cpf.charAt(i)) * (10 - i);
    }
    let digit = 11 - (sum % 11);
    if (digit > 9) digit = 0;
    if (digit !== parseInt(cpf.charAt(9))) return false;
    
    sum = 0;
    for (let i = 0; i < 10; i++) {
      sum += parseInt(cpf.charAt(i)) * (11 - i);
    }
    digit = 11 - (sum % 11);
    if (digit > 9) digit = 0;
    if (digit !== parseInt(cpf.charAt(10))) return false;
    
    return true;
  };

  // Função para validar telefone
  const validatePhone = (phone) => {
    const phoneRegex = /^\(?([0-9]{2})\)?[-. ]?([0-9]{4,5})[-. ]?([0-9]{4})$/;
    return phoneRegex.test(phone);
  };

  // Função para validar data de nascimento
  const validateBirthDate = (date) => {
    const birthDate = new Date(date);
    const today = new Date();
    const minDate = new Date(today.getFullYear() - 100, today.getMonth(), today.getDate());
    return birthDate <= today && birthDate >= minDate;
  };

  const validateForm = () => {
    const newErrors = {};

    // Validação do nome
    if (!formData.nome.trim()) {
      newErrors.nome = "Nome é obrigatório";
    } else if (formData.nome.trim().length < 3) {
      newErrors.nome = "Nome deve ter pelo menos 3 caracteres";
    }

    // Validação do CPF
    if (!formData.cpf) {
      newErrors.cpf = "CPF é obrigatório";
    } else if (!validateCPF(formData.cpf)) {
      newErrors.cpf = "CPF inválido";
    }

    // Validação da data de nascimento
    if (!formData.data_nascimento) {
      newErrors.data_nascimento = "Data de nascimento é obrigatória";
    } else if (!validateBirthDate(formData.data_nascimento)) {
      newErrors.data_nascimento = "Data de nascimento inválida";
    }

    // Validação do nome de emergência
    if (!formData.nome_emergencia.trim()) {
      newErrors.nome_emergencia = "Nome do contato de emergência é obrigatório";
    }

    // Validação do contato de emergência
    if (!formData.contato_emergencia) {
      newErrors.contato_emergencia = "Contato de emergência é obrigatório";
    } else if (!validatePhone(formData.contato_emergencia)) {
      newErrors.contato_emergencia = "Contato de emergência inválido";
    }

    setErrors(newErrors);
    return Object.keys(newErrors).length === 0;
  };

  const handleChange = (e) => {
    const { name, value } = e.target;
    setFormData({ ...formData, [name]: value });
    // Limpa o erro do campo quando o usuário começa a digitar
    if (errors[name]) {
      setErrors({ ...errors, [name]: "" });
    }
  };

  const handleSave = async () => {
    if (!validateForm()) {
      return;
    }

    setIsLoading(true);
    setErrorMessage("");

    const isEditing = aluno?.id_pessoa;
    const url = isEditing 
      ? `http://localhost:3000/api/pessoas/${aluno.id_pessoa}`
      : "http://localhost:3000/api/pessoas";
    const method = isEditing ? "PUT" : "POST";

    try {
      const response = await fetch(url, {
        method,
        headers: {
          "Content-Type": "application/json",
        },
        body: JSON.stringify(formData),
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
        <h2>{aluno ? "Editar Aluno" : "Adicionar Aluno"}</h2>
        {errorMessage && <p className="error-message">{errorMessage}</p>}
        
        <div className="form-group">
          <label>Nome:</label>
          <input
            name="nome"
            value={formData.nome}
            onChange={handleChange}
            placeholder="Nome completo"
            className={errors.nome ? "input-error" : ""}
          />
          {errors.nome && <span className="error-text">{errors.nome}</span>}
        </div>

        <div className="form-group">
          <label>CPF:</label>
          <input
            name="cpf"
            value={formData.cpf}
            onChange={handleChange}
            placeholder="CPF"
            className={errors.cpf ? "input-error" : ""}
          />
          {errors.cpf && <span className="error-text">{errors.cpf}</span>}
        </div>

        <div className="form-group">
          <label>Data de Nascimento:</label>
          <input
            name="data_nascimento"
            value={formData.data_nascimento}
            onChange={handleChange}
            type="date"
            className={errors.data_nascimento ? "input-error" : ""}
          />
          {errors.data_nascimento && <span className="error-text">{errors.data_nascimento}</span>}
        </div>

        <div className="form-group">
          <label>Nome do Contato de Emergência:</label>
          <input
            name="nome_emergencia"
            value={formData.nome_emergencia}
            onChange={handleChange}
            placeholder="Nome do contato"
            className={errors.nome_emergencia ? "input-error" : ""}
          />
          {errors.nome_emergencia && <span className="error-text">{errors.nome_emergencia}</span>}
        </div>

        <div className="form-group">
          <label>Contato de Emergência:</label>
          <input
            name="contato_emergencia"
            value={formData.contato_emergencia}
            onChange={handleChange}
            placeholder="(XX) XXXXX-XXXX"
            className={errors.contato_emergencia ? "input-error" : ""}
          />
          {errors.contato_emergencia && <span className="error-text">{errors.contato_emergencia}</span>}
        </div>

        <div className="form-group">
          <label>Tipo de Acesso:</label>
          <select
            name="tipo_acesso"
            value={formData.tipo_acesso}
            onChange={handleChange}
          >
            <option value="biometria">Biometria</option>
            <option value="cartao">Cartão</option>
            <option value="senha">Senha</option>
          </select>
        </div>
        
        <div className="form-group">
          <label>Tipo de Pessoa:</label>
          <select
            name="tipo_pessoa"
            value={formData.tipo_pessoa}
            onChange={handleChange}
          >
            <option value="aluno">Aluno</option>
            <option value="professor">Professor</option>
            <option value="funcionario">Funcionário</option>
            <option value="visitante">Visitante</option>
          </select>
        </div>

        <div className="modal-actions">
          <button 
            onClick={handleSave} 
            disabled={isLoading}
            className="save-button"
          >
            {isLoading ? "Salvando..." : "Salvar"}
          </button>
          <button 
            onClick={onClose}
            className="cancel-button"
          >
            Cancelar
          </button>
        </div>
      </div>
    </div>
  );
};

export default Modal;