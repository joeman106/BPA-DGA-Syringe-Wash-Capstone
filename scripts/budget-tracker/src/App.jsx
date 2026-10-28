import { useState } from 'react'
import { PieChart, Pie, Tooltip, Legend } from 'recharts'
import heroImg from './assets/hero.png'
import reactLogo from './assets/react.svg'
import viteLogo from './assets/vite.svg'
import './App.css'

function App() {
  const [count, setCount] = useState(0);

  //Example budget data for initial pi chart design
  //TODO: Replace value with function(s) accepting user input
  const budgetData =[
    {name: "Purchased", value: 850, fill: "#22c55e"},
    {name: "Planned", value: 950, fill: "#f59e0b"},
    {name: "Remaining", value: 400, fill: "#64748b"}
  ];

  //Individual component category data for actual purchases
  const componentDataPurchased = [
    {name: "Sensors", value: 25, fill: "#22c55e"},
    {name: "Wiring Components", value: 50, fill: "#f59e0b"},
    {name: "Controllers", value: 100, fill:"#7C3AED"},
    {name: "PCBs", value: 75, fill:"#64748b"},
    {name: "Pumps/Valves", value: 300, fill: "#2563EB"},
    {name: "Machining", value: 100, fill: "#DB2777"},
    {name: "Misc", value: 200, fill: "#dcdf33"}
  ];

  //Component category data for planned purchases
  const componentDataPlanned = [
    {name: "Sensors", value: 25, fill: "#22c55e"},
    {name: "Wiring Components", value: 50, fill: "#f59e0b"},
    {name: "Controllers", value: 25, fill:"#7C3AED"},
    {name: "PCBs", value: 75, fill:"#64748b"},
    {name: "Pumps/Valves", value: 100, fill: "#2563EB"},
    {name: "Machining", value: 100, fill: "#DB2777"},
    {name: "Misc", value: 25, fill: "#dcdf33"}
  ];

  //State variable for initial pi chart slices. When the main pi chart
  //slices are clicked, the idea is to display a new pi chart with the
  //category purchase data.

  //Pie chart data is decided based off of the selected slice
  const [selectedStatus, setSelectedStatus] = useState(null);
  const displayedData = 
    selectedStatus === "Purchased" ? componentDataPurchased :
    selectedStatus === "Planned" ? componentDataPlanned :
    budgetData;

  return (
    <>
      <section id="center">
        <div>
          <h1>DGA Syringe Wash Budget Tracker</h1>
          <p>
            Edit <code>src/App.jsx</code> and save to test <code>HMR</code>
          </p>
        </div>

        <PieChart width={400} height={300}>
            <Pie
                data={displayedData}
                dataKey="value"
                nameKey="name"
                cx="50%"
                cy="50%"
                outerRadius={100}
                label
                onClick={(data) => {
                if(selectedStatus === null) {
                    const category = data.payload.name;

                    if(category === "Purchased" || category === "Planned") {
                        setSelectedStatus(category);
                    }
                }
            }}
            />
            <Tooltip />
        </PieChart>

        <button
          type="button"
          className="counter"
          onClick={() => setCount((count) => count + 1)}
        >
          Count is {count}
        </button>
      </section>

      <div className="ticks"></div>

      <section id="next-steps">
        <div id="docs">
          <svg className="icon" role="presentation" aria-hidden="true">
            <use href="/icons.svg#documentation-icon"></use>
          </svg>
          <h2>Documentation</h2>
          <p>Your questions, answered</p>
          <ul>
            <li>
              <a href="https://vite.dev/" target="_blank">
                <img className="logo" src={viteLogo} alt="" />
                Explore Vite
              </a>
            </li>
            <li>
              <a href="https://react.dev/" target="_blank">
                <img className="button-icon" src={reactLogo} alt="" />
                Learn more
              </a>
            </li>
          </ul>
        </div>
        <div id="social">
          <svg className="icon" role="presentation" aria-hidden="true">
            <use href="/icons.svg#social-icon"></use>
          </svg>
          <h2>Connect with us</h2>
          <p>Join the Vite community</p>
          <ul>
            <li>
              <a href="https://github.com/vitejs/vite" target="_blank">
                <svg
                  className="button-icon"
                  role="presentation"
                  aria-hidden="true"
                >
                  <use href="/icons.svg#github-icon"></use>
                </svg>
                GitHub
              </a>
            </li>
            <li>
              <a href="https://chat.vite.dev/" target="_blank">
                <svg
                  className="button-icon"
                  role="presentation"
                  aria-hidden="true"
                >
                  <use href="/icons.svg#discord-icon"></use>
                </svg>
                Discord
              </a>
            </li>
            <li>
              <a href="https://x.com/vite_js" target="_blank">
                <svg
                  className="button-icon"
                  role="presentation"
                  aria-hidden="true"
                >
                  <use href="/icons.svg#x-icon"></use>
                </svg>
                X.com
              </a>
            </li>
            <li>
              <a href="https://bsky.app/profile/vite.dev" target="_blank">
                <svg
                  className="button-icon"
                  role="presentation"
                  aria-hidden="true"
                >
                  <use href="/icons.svg#bluesky-icon"></use>
                </svg>
                Bluesky
              </a>
            </li>
          </ul>
        </div>
      </section>

      <div className="ticks"></div>
      <section id="spacer"></section>
    </>
  )
}

export default App
