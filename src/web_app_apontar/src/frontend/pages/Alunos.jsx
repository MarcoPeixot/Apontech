import React, { useState, useEffect } from "react";
import { IconButton, Tooltip, Chip } from "@mui/material";
import { Delete, Edit, Fingerprint, CheckCircle, Cancel } from "@mui/icons-material";
import Modal from "../components/ModalAlunos.jsx";
import "../../assets/styles/Alunos.css";

const API_URL = 'http://localhost:3000/api/pessoas';

const Alunos = () => {
  const [filter, setFilter] = useState("");
  const [alunos, setAlunos] = useState([]);
  const [showModal, setShowModal] = useState(false);
  const [editAluno, setEditAluno] = useState(null);
  const [cadastrando, setCadastrando] = useState(false);

  const loadAlunos = async () => {
    try {
      const response = await fetch(`${API_URL}/aluno`);
      const data = await response.json();
      setAlunos(data);
    } catch (error) {
      console.error('Erro ao carregar alunos:', error);
    }
  };

  const handleDelete = async (id) => {
    if (window.confirm("Tem certeza que deseja excluir este aluno?")) {
      try {
        const response = await fetch(`${API_URL}/${id}`, {
          method: 'DELETE'
        });
        if (response.ok) {
          setAlunos(alunos.filter((aluno) => aluno.id_pessoa !== id));
        }
      } catch (error) {
        console.error('Erro ao deletar aluno:', error);
      }
    }
  };

  const handleCadastroBiometria = async (alunoId) => {
    try {
      setCadastrando(true);
      const response = await fetch('http://localhost:3000/api/pessoas/acionar-cadastro', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({ id_pessoa: alunoId })
      });

      if (response.ok) {
        alert('Cadastro de digital iniciado. Siga as instruções no leitor biométrico.');
        // Recarrega a lista para atualizar o status
        loadAlunos();
      } else {
        throw new Error('Falha ao iniciar cadastro de digital');
      }
    } catch (error) {
      console.error('Erro ao acionar cadastro de biometria:', error);
      alert('Erro ao iniciar cadastro de digital. Tente novamente.');
    } finally {
      setCadastrando(false);
    }
  };

  // Função para renderizar o status da biometria
  const renderBiometriaStatus = (aluno) => {
    if (aluno.biometria_em_cadastro === true) {
      return (
        <Chip
          icon={<CheckCircle />}
          label="Cadastrada"
          color="success"
          size="small"
        />
      );
    } else {
      return (
        <Chip
          icon={<Cancel />}
          label="Não cadastrada"
          color="error"
          size="small"
        />
      );
    }
  };

  useEffect(() => {
    loadAlunos();
  }, []);

  const handleEdit = (aluno) => {
    setEditAluno(aluno);
    setShowModal(true);
  };

  const handleCloseModal = () => {
    setEditAluno(null);
    setShowModal(false);
    loadAlunos();
  };

  const alunosFiltrados = alunos.filter((aluno) =>
    aluno.nome.toLowerCase().includes(filter.toLowerCase())
  );

  return (
    <div className="main-content-aluno">
      <header className="header-container">
        <div className="flex gap-4">
          <input
            type="text"
            placeholder="Filtrar por nome..."
            value={filter}
            onChange={(e) => setFilter(e.target.value)}
            className="px-4 py-2 border rounded"
          />
        </div>
        <button className="add-aluno-button" onClick={() => setShowModal(true)}>
          Adicionar Aluno
        </button>
      </header>

      <div className="bg-white shadow rounded-lg p-4 table-container">
        <table className="w-full border-collapse">
          <thead>
            <tr className="border-b bg-neutral-100">
              <th>ID</th>
              <th>Nome</th>
              <th>Nome Emergência</th>
              <th>Contato Emergência</th>
              <th>Tipo de Acesso</th>
              <th>Status Biometria</th>
              <th>Ações</th>
            </tr>
          </thead>
          <tbody>
            {alunosFiltrados.map((aluno) => (
              <tr key={aluno.id_pessoa}>
                <td>{aluno.id_pessoa}</td>
                <td>{aluno.nome}</td>
                <td>{aluno.nome_emergencia}</td>
                <td>{aluno.contato_emergencia}</td>
                <td>{aluno.tipo_acesso}</td>
                <td>{renderBiometriaStatus(aluno)}</td>
                <td>
                  <IconButton 
                    color="primary" 
                    onClick={() => handleEdit(aluno)}
                  >
                    <Edit />
                  </IconButton>
                  <IconButton 
                    color="error" 
                    onClick={() => handleDelete(aluno.id_pessoa)}
                  >
                    <Delete />
                  </IconButton>
                  <Tooltip title={aluno.biometria_em_cadastro ? "Biometria já cadastrada" : "Cadastrar biometria"}>
                    <span>
                      <IconButton
                        color="secondary"
                        onClick={() => handleCadastroBiometria(aluno.id_pessoa)}
                        disabled={cadastrando || aluno.biometria_em_cadastro}
                      >
                        <Fingerprint />
                      </IconButton>
                    </span>
                  </Tooltip>
                </td>
              </tr>
            ))}
          </tbody>
        </table>
      </div>

      {showModal && (
        <Modal aluno={editAluno} onClose={handleCloseModal} />
      )}
    </div>
  );
};

export default Alunos;