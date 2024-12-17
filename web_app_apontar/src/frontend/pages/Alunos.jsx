import React, { useState, useEffect } from "react";
import { IconButton } from "@mui/material";
import { Delete, Edit } from "@mui/icons-material";
import "../../assets/styles/Alunos.css";

const Alunos = () => {
  const [filter, setFilter] = useState("");
  const [alunos, setAlunos] = useState([]);

  const loadAlunos = () => {
    const data = [
      { id: "#20462", nome: "Zé da Manga", responsavel: "Maria", contato: "123456789" },
      { id: "#18933", nome: "Blessed", responsavel: "João", contato: "987654321" },
      { id: "#145169", nome: "Menino da Porteira", responsavel: "Pedro", contato: "567890123" },
      { id: "#34304", nome: "Daniel Augusto", responsavel: "Ana", contato: "789012345" },
      { id: "#17188", nome: "Gustavo Desenhos", responsavel: "Lucas", contato: "345678901" },
      { id: "#73003", nome: "Sophia Senne", responsavel: "Clara", contato: "901234567" },
    ];
    setAlunos(data);
  };

  useEffect(() => {
    loadAlunos();
  }, []);

  const handleDelete = (id) => {
    const confirmDelete = window.confirm("Tem certeza que deseja excluir este aluno?");
    if (confirmDelete) {
      setAlunos(alunos.filter((aluno) => aluno.id !== id));
    }
  };

  const alunosFiltrados = alunos.filter((aluno) =>
    aluno.nome.toLowerCase().includes(filter.toLowerCase())
  );

  return (
    <div className="main-content-aluno">
      <header className="header-container">
        <div className="filter-container">
          <select className="border rounded-md px-4 py-2 bg-neutral-50 text-neutral-700">
            <option>10</option>
            <option>25</option>
            <option>50</option>
            <option>100</option>
          </select>
          <input
            type="text"
            placeholder="Search..."
            className="border rounded-md px-4 py-2 bg-neutral-50 text-neutral-700"
            value={filter}
            onChange={(e) => setFilter(e.target.value)}
          />
        </div>
        <button className="add-aluno-button">
          Adicionar Aluno
        </button>
      </header>

      <div className="bg-white shadow rounded-lg p-4 table-container">
        <table className="w-full border-collapse">
          <thead>
            <tr className="border-b bg-neutral-100">
              <th className="px-4 py-2 text-left font-semibold text-neutral-700 w-[10%]">ID</th>
              <th className="px-4 py-2 text-left font-semibold text-neutral-700">Nome</th>
              <th className="px-4 py-2 text-left font-semibold text-neutral-700">Responsável</th>
              <th className="px-4 py-2 text-left font-semibold text-neutral-700">Contato</th>
              <th className="px-4 py-2 text-left font-semibold text-neutral-700 w-[15%]">Ações</th>
            </tr>
          </thead>
          <tbody>
            {alunosFiltrados.map((aluno, index) => (
              <tr
                key={aluno.id}
                className={`${index % 2 === 0 ? "bg-neutral-50" : "bg-neutral-100"}`}
              >
                <td className="px-4 py-2">{aluno.id}</td>
                <td className="px-4 py-2">{aluno.nome}</td>
                <td className="px-4 py-2">{aluno.responsavel}</td>
                <td className="px-4 py-2">{aluno.contato}</td>
                <td className="px-4 py-2 flex justify-start gap-2">
                  <IconButton color="primary">
                    <Edit />
                  </IconButton>
                  <IconButton color="error" onClick={() => handleDelete(aluno.id)}>
                    <Delete />
                  </IconButton>
                </td>
              </tr>
            ))}
          </tbody>
        </table>
      </div>

      <footer className="pagination-container">
        <p className="text-neutral-700">Previous</p>
        <div className="flex gap-2">
          <button className="bg-primary-500 w-[40px] h-[40px] text-primary-50 rounded-md">1</button>
          <button className="bg-neutral-200 w-[40px] h-[40px] text-neutral-700 rounded-md">2</button>
          <button className="bg-neutral-200 w-[40px] h-[40px] text-neutral-700 rounded-md">3</button>
        </div>
        <p className="text-neutral-700">Next</p>
      </footer>
    </div>
  );
};

export default Alunos;
