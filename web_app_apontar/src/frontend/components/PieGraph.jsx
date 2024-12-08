import {Pie} from "react-chartjs-2";
import { Chart as ChartJS, Tooltip, Legend, ArcElement} from "chart.js";
import {pieGraphData} from "../services/dataForGraph"

ChartJS.register(Tooltip, Legend, ArcElement);

export const PieGraph = () => {
    const options = {};

    return <Pie options = {options} data = {pieGraphData}/>;
};

 