import React, { useState, useEffect } from "react";
import { IconButton } from "@mui/material";
import { Delete, Edit } from "@mui/icons-material";
import "../../assets/styles/Visitas.css";

const Visitas = () => {
  const [filter, setFilter] = useState("");
  const [isModalOpen, setIsModalOpen] = useState(false);
  const [visits, setVisits] = useState([]);
  const [formData, setFormData] = useState({
    nome: "",
    cpf: "",
    email: ""
  });
  const [loading, setLoading] = useState(false);
  const [error, setError] = useState(null);
  const [editingVisit, setEditingVisit] = useState(null);

  // Função para gerar senha aleatória de 4 dígitos
  const generatePassword = () => {
    return Math.floor(1000 + Math.random() * 9000).toString();
  };

  // Função para atualizar a senha do visitante
  const handleGeneratePassword = async (visitId) => {
    try {
      const newPassword = generatePassword();
      const response = await fetch(`http://localhost:3000/api/visitante/${visitId}`, {
        method: 'PUT',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({ senha: newPassword }),
      });

      if (!response.ok) {
        throw new Error('Erro ao gerar senha');
      }

      await fetchVisits();
    } catch (err) {
      console.error("Erro ao gerar senha:", err);
      setError("Erro ao gerar senha. Tente novamente.");
    }
  };

  // Função para buscar as visitas
  const fetchVisits = async () => {
    try {
      const response = await fetch('http://localhost:3000/api/visitante');
      const data = await response.json();
      setVisits(data);
    } catch (err) {
      console.error("Erro ao buscar visitas:", err);
      setError("Erro ao carregar as visitas");
    }
  };

  useEffect(() => {
    fetchVisits();
  }, []);

  // Função para lidar com mudanças nos campos do formulário
  const handleInputChange = (e) => {
    const { name, value } = e.target;
    setFormData(prev => ({
      ...prev,
      [name]: value
    }));
  };

  // Função para deletar visitante
  const handleDelete = async (visitId) => {
    if (window.confirm("Tem certeza que deseja excluir este visitante?")) {
      try {
        const response = await fetch(`http://localhost:3000/api/visitante/${visitId}`, {
          method: 'DELETE'
        });

        if (!response.ok) {
          throw new Error('Erro ao deletar visitante');
        }

        setVisits(visits.filter(visit => visit.id !== visitId));
      } catch (err) {
        console.error("Erro ao deletar visitante:", err);
        setError("Erro ao deletar visitante. Tente novamente.");
      }
    }
  };

  // Função para iniciar edição
  const handleEdit = (visit) => {
    setEditingVisit(visit);
    setFormData({
      nome: visit.nome,
      cpf: visit.cpf,
      email: visit.email
    });
    setIsModalOpen(true);
  };

  // Função para lidar com o envio do formulário (criar ou editar)
  const handleSubmit = async (e) => {
    e.preventDefault();
    setLoading(true);
    setError(null);

    try {
      if (editingVisit) {
        // Atualizar visitante existente
        const response = await fetch(`http://localhost:3000/api/visitante/${editingVisit.id}`, {
          method: 'PUT',
          headers: {
            'Content-Type': 'application/json',
          },
          body: JSON.stringify(formData),
        });

        if (!response.ok) {
          throw new Error('Erro ao atualizar visitante');
        }
      } else {
        // Criar novo visitante
        const visitData = {
          ...formData,
          data: new Date().toISOString().split('T')[0],
          horario_entrada: new Date().toLocaleTimeString(),
          horario_saida: null
        };

        const response = await fetch('http://localhost:3000/api/visitante', {
          method: 'POST',
          headers: {
            'Content-Type': 'application/json',
          },
          body: JSON.stringify(visitData),
        });

        if (!response.ok) {
          throw new Error('Erro ao criar visitante');
        }
      }

      await fetchVisits();
      
      setFormData({
        nome: "",
        cpf: "",
        email: ""
      });
      setEditingVisit(null);
      setIsModalOpen(false);
    } catch (err) {
      console.error("Erro ao salvar visitante:", err);
      setError(`Erro ao ${editingVisit ? 'atualizar' : 'criar'} visitante. Tente novamente.`);
    } finally {
      setLoading(false);
    }
  };

  const visitantesFiltrados = visits.filter((visit) =>
    visit.nome.toLowerCase().includes(filter.toLowerCase())
  );

  return (
    <div className="attendance-page">
      <main className="main-content">
        <div className="search-bar-container">
          <div className="flex gap-4">
            <input
              type="text"
              placeholder="Filtrar por nome..."
              value={filter}
              onChange={(e) => setFilter(e.target.value)}
              className="px-4 py-2 border rounded"
            />
          </div>
          <button
            className="new-visit-button"
            onClick={() => {
              setEditingVisit(null);
              setFormData({ nome: "", cpf: "", email: "" });
              setIsModalOpen(true);
            }}
          >
            Criar nova visita
          </button>
        </div>
        
        {error && <div className="error-message">{error}</div>}
        
        <table className="visit-table">
          <thead>
            <tr>
              <th>ID</th>
              <th>Nome</th>
              <th>CPF</th>
              <th>Email</th>
              <th>Data da Visita</th>
              <th>Horário Entrada</th>
              <th>Horário Saída</th>
              <th>Senha</th>
              <th>Gerar Senha</th>
              <th>Ações</th>
            </tr>
          </thead>
          <tbody>
            {visitantesFiltrados.map((visit) => (
              <tr key={visit.id}>
                <td>{visit.id}</td>
                <td>{visit.nome}</td>
                <td>{visit.cpf}</td>
                <td>{visit.email}</td>
                <td>{new Date(visit.data).toLocaleDateString()}</td>
                <td>{visit.horario_entrada}</td>
                <td>{visit.horario_saida || '-'}</td>
                <td>{visit.senha || '-'}</td>
                <td>
                  <button 
                    onClick={() => handleGeneratePassword(visit.id)}
                    className="generate-password-button"
                    disabled={!!visit.senha}
                  >
                    {visit.senha ? 'Senha Gerada' : 'Gerar Senha'}
                  </button>
                </td>
                <td>
                  <IconButton color="primary" onClick={() => handleEdit(visit)}>
                    <Edit />
                  </IconButton>
                  <IconButton color="error" onClick={() => handleDelete(visit.id)}>
                    <Delete />
                  </IconButton>
                </td>
              </tr>
            ))}
          </tbody>
        </table>
      </main>

      {isModalOpen && (
        <div className="modal-overlay">
          <div className="modal-content">
            <h1>{editingVisit ? 'Editar Visitante' : 'Adicionar Visitante'}</h1>
            <form className="add-visit-form" onSubmit={handleSubmit}>
              <div className="form-group">
                <label>Nome completo:</label>
                <input
                  type="text"
                  name="nome"
                  value={formData.nome}
                  onChange={handleInputChange}
                  placeholder="Nome completo"
                  required
                />
              </div>
              <div className="form-group">
                <label>CPF:</label>
                <input
                  type="text"
                  name="cpf"
                  value={formData.cpf}
                  onChange={handleInputChange}
                  placeholder="CPF"
                  required
                />
              </div>
              <div className="form-group">
                <label>Email:</label>
                <input
                  type="email"
                  name="email"
                  value={formData.email}
                  onChange={handleInputChange}
                  placeholder="Email"
                  required
                />
              </div>
              <div className="form-buttons">
                <button 
                  type="submit" 
                  className="save-button"
                  disabled={loading}
                >
                  {loading ? 'Salvando...' : 'Salvar'}
                </button>
                <button
                  type="button"
                  className="cancel-button"
                  onClick={() => {
                    setIsModalOpen(false);
                    setEditingVisit(null);
                    setFormData({ nome: "", cpf: "", email: "" });
                  }}
                  disabled={loading}
                >
                  Cancelar
                </button>
              </div>
            </form>
          </div>
        </div>
      )}
    </div>
  );
};

export default Visitas;