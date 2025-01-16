import React, { useState, useEffect } from "react";
import "../../assets/styles/Professor.css";
import { Edit, Delete, Fingerprint, CheckCircle, Cancel } from "@mui/icons-material";
import { IconButton, Tooltip, Chip } from "@mui/material";
import Modal from "../components/ModalProf";

const API_URL = 'http://localhost:3000/api/pessoas';

const Professor = () => {
  const [professores, setProfessores] = useState([]);
  const [filter, setFilter] = useState("");
  const [showModal, setShowModal] = useState(false);
  const [editProfessor, setEditProfessor] = useState(null);
  const [cadastrando, setCadastrando] = useState(false);

  const loadProfessores = async () => {
    try {
      const response = await fetch(`${API_URL}/professor`);
      const data = await response.json();
      setProfessores(data);
    } catch (error) {
      console.error('Erro ao carregar professores:', error);
    }
  };

  useEffect(() => {
    loadProfessores();
  }, []);

  const handleDelete = async (id) => {
    if (window.confirm("Deseja realmente excluir este professor?")) {
      try {
        const response = await fetch(`${API_URL}/${id}`, {
          method: 'DELETE'
        });
        if (response.ok) {
          setProfessores(professores.filter((prof) => prof.id_pessoa !== id));
        }
      } catch (error) {
        console.error('Erro ao deletar professor:', error);
      }
    }
  };

  const handleCadastroBiometria = async (professorId) => {
    try {
      setCadastrando(true);
      const response = await fetch('http://localhost:3000/api/pessoas/acionar-cadastro', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({ id_pessoa: professorId })
      });

      if (response.ok) {
        alert('Cadastro de digital iniciado. Siga as instruções no leitor biométrico.');
        loadProfessores();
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

  const renderBiometriaStatus = (professor) => {
    if (professor.biometria_em_cadastro === true) {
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

  const handleEdit = (professor) => {
    setEditProfessor(professor);
    setShowModal(true);
  };

  const handleCloseModal = () => {
    setEditProfessor(null);
    setShowModal(false);
    loadProfessores();
  };

  const filteredProfessores = professores.filter((prof) =>
    prof.nome.toLowerCase().includes(filter.toLowerCase())
  );

  return (
    <div id="webcrumbs" className="flex">
      <main className="w-full p-6 flex flex-col ml-[250px]">
        <header className="flex justify-between items-center mb-6">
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
            className="bg-red-500 text-neutral-50 rounded-md px-4 py-2 font-semibold" 
            onClick={() => setShowModal(true)}
          >
            + Add Professor
          </button>
        </header>

        <div className="bg-white shadow rounded-lg p-4">
          <table className="w-full border-collapse">
            <thead>
              <tr className="border-b bg-neutral-100">
                <th className="px-4 py-2">ID</th>
                <th className="px-4 py-2">Nome</th>
                <th className="px-4 py-2">Nome Emergência</th>
                <th className="px-4 py-2">Contato Emergência</th>
                <th className="px-4 py-2">Horário</th>
                <th className="px-4 py-2">Status Biometria</th>
                <th className="px-4 py-2">Ações</th>
              </tr>
            </thead>
            <tbody>
              {filteredProfessores.map((prof, index) => (
                <tr key={prof.id_pessoa} className={index % 2 === 0 ? "bg-neutral-50" : "bg-neutral-100"}>
                  <td className="px-4 py-2">{prof.id_pessoa}</td>
                  <td className="px-4 py-2">{prof.nome}</td>
                  <td className="px-4 py-2">{prof.nome_emergencia}</td>
                  <td className="px-4 py-2">{prof.contato_emergencia}</td>
                  <td className="px-4 py-2">{prof.horarios}</td>
                  <td className="px-4 py-2">{renderBiometriaStatus(prof)}</td>
                  <td className="px-4 py-2 flex gap-4">
                    <IconButton 
                      color="primary" 
                      onClick={() => handleEdit(prof)}
                    >
                      <Edit />
                    </IconButton>
                    <IconButton 
                      color="error" 
                      onClick={() => handleDelete(prof.id_pessoa)}
                    >
                      <Delete />
                    </IconButton>
                    <Tooltip title={prof.biometria_em_cadastro ? "Biometria já cadastrada" : "Cadastrar biometria"}>
                      <span>
                        <IconButton
                          color="secondary"
                          onClick={() => handleCadastroBiometria(prof.id_pessoa)}
                          disabled={cadastrando || prof.biometria_em_cadastro}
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
          <Modal 
            professor={editProfessor} 
            onClose={handleCloseModal}
          />
        )}
      </main>
    </div>
  );
};

export default Professor;