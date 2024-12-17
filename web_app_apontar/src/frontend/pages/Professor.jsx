import React from "react";
import "../../assets/styles/Professor.css"; // Importação do CSS ajustado

const Professor = () => {
  return (
    <div id="webcrumbs" className="flex">
      {/* Conteúdo Principal */}
      <main className="w-full p-6 flex flex-col ml-[250px]">
        <header className="flex justify-between items-center mb-6">
          <div className="flex gap-4">
            <select className="border rounded-md px-4 py-2 bg-white text-neutral-700">
              <option>10 alunos</option>
              <option>20 alunos</option>
              <option>50 alunos</option>
            </select>
            <input
              type="text"
              placeholder="Pesquisar por Nome ou CPF"
              className="border rounded-md px-4 py-2 bg-white text-neutral-700"
            />
            <button className="bg-primary-500 text-primary-50 rounded-md px-4 py-2">Filtrar</button>
          </div>
          <button className="bg-red-500 text-neutral-50 rounded-md flex items-center px-4 py-2">
            <span className="material-symbols-outlined mr-2">add</span>
            Add Professor
          </button>
        </header>

        {/* Tabela */}
        <div className="bg-white shadow rounded-lg p-4">
          <table className="w-full border-collapse">
            <thead>
              <tr className="border-b">
                <th className="px-4 py-2 text-left font-semibold text-neutral-700">ID</th>
                <th className="px-4 py-2 text-left font-semibold text-neutral-700">Nome</th>
                <th className="px-4 py-2 text-left font-semibold text-neutral-700">Responsável</th>
                <th className="px-4 py-2 text-left font-semibold text-neutral-700">Contato Responsável</th>
                <th className="px-4 py-2 text-left font-semibold text-neutral-700">Ações</th>
              </tr>
            </thead>
            <tbody>
              {Array.from({ length: 8 }).map((_, index) => (
                <tr key={index} className={index % 2 === 0 ? "bg-neutral-100" : "bg-neutral-50"}>
                  <td className="px-4 py-2">#73003</td>
                  <td className="px-4 py-2">Zé da Manga</td>
                  <td className="px-4 py-2">12/11/2024</td>
                  <td className="px-4 py-2 flex gap-2">
                    <span>08:43:12</span>
                    <span>16:34:48</span>
                  </td>
                  <td className="px-4 py-2 flex justify-start items-center gap-4">
                    <span className="text-green-500 bg-green-100 rounded-md px-2 py-1">História A</span>
                    <button className="ml-8">
                      <span className="material-symbols-outlined text-primary-500">edit</span>
                    </button>
                    <button>
                      <span className="material-symbols-outlined text-red-500">delete</span>
                    </button>
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      </main>
    </div>
  );
};

export default Professor;
