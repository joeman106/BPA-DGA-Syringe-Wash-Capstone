import { useState } from 'react'
import { useNavigate } from 'react-router';
import ComponentInputPage from './ComponentInputPage.jsx';
import BudgetChart from '../components/BudgetChart'
import BudgetProgress from '../components/BudgetProgress'
import {getActualTotal, getCategoryTotals, getPlannedTotal, getRemainingBudget} from '../utils/budget.js'
import { categories } from '../data/categories'
import { initialManifest } from '../data/initialManifest'
import { componentTemplate } from '../data/componentTemplate'
import reactLogo from '../assets/react.svg'
import viteLogo from '../assets/vite.svg'
import '../App.css'
import '../styling/Dashboard.css'

export default function Dashboard({
  manifest,
  onAdjustQuantity
}){
  
  //The display string for the total budget, input and display of the budget will be shown in dollars
  const budgetDefaultDisplay = "5000"

  const[budgetInputDollars, setBudgetInputDollars] = useState(budgetDefaultDisplay);

  //Convert budget str in dollars to cents for util functions to help minimize accumulated float errors
  const budgetTotalCents = Math.round(Number(budgetInputDollars || 0) * 100);

  //Call utils to get budget data values, use them to define initial pi chart budget data
  const budgetPurchased = getActualTotal(manifest);
  const budgetPlanned = getPlannedTotal(manifest);
  const budgetRemaining = getRemainingBudget(manifest, budgetTotalCents);


  const catTotals = getCategoryTotals(manifest);

  //Convert raw categorical data into human-readable data for the charts
  const catDataPurchased = catTotals
      .filter(category => category.actual > 0)
      .map(category => ({
          name: categories.find(c => c.id === category.name)?.label
              ?? category.name,
          value: category.actual / 100,
          fill: categories.find(c => c.id === category.name)?.color
      }));

  const catDataPlanned = catTotals
      .filter(category => category.planned > 0)
      .map(category => ({
          name: categories.find(c => c.id === category.name)?.label
              ?? category.name,
          value: category.planned / 100,
          fill: categories.find(c => c.id === category.name)?.color
      }));


  const navigate = useNavigate();

  const budgetData = [
    {
      name: "Purchased",
      value: budgetPurchased / 100,
      fill: "#22c55e"
    },
    {
      name: "Planned",
      value: budgetPlanned / 100,
      fill: "#f59e0b"
    },
    {
      name: "Remaining",
      value: Math.max(0, budgetRemaining) / 100,
      fill: "#64748b"
    }
  ];
  

  return (
    <>
      <section id="center">
        <div>
          <h1>DGA Syringe Wash Budget Tracker</h1>
          <p>
            Current Budget: $
            <input
              className="budget-input"
              type="number"
              min="0"
              step="0.01"
              value={budgetInputDollars}
              onChange={(e) => setBudgetInputDollars(e.target.value)}
            />
          </p>
          <p>
            Remaining budget: ${(budgetRemaining / 100).toFixed(2)}
          </p>
        </div>

        <BudgetProgress
          budgetTotal={budgetTotalCents}
          budgetPurchased={budgetPurchased}
          budgetPlanned={budgetPlanned}
          />

        <BudgetChart
          budgetData={budgetData}
          catPurchased={catDataPurchased}
          catPlanned={catDataPlanned}/>

        <div className = "manifest-button-container">
            <button
              type="button"
              className="manifest-input-button"
              onClick={() => navigate('/add-component')}
            >
              Add Component
            </button>

            <button
              type="button"
              className="manifest-input-button"
              onClick={() => navigate('/manifest-view')}
            >
            View or Update Manifest
          </button>
        </div>

      </section>

      <div className="ticks"></div>

      <section id="next-steps">
        <div id="docs">
          <svg className="icon" role="presentation" aria-hidden="true">
            <use href="/icons.svg#documentation-icon"></use>
          </svg>
          <h2>Info here</h2>
          <p>View Manifest/export, component docs</p>
          <ul>
            <li>
              <a href="https://vite.dev/" target="_blank">
                <img className="logo" src={viteLogo} alt="" />
                Manifest
              </a>
            </li>
            <li>
              <a href="https://react.dev/" target="_blank">
                <img className="button-icon" src={reactLogo} alt="" />
                Docs
              </a>
            </li>
          </ul>
        </div>
        <div id="social">
          <svg className="icon" role="presentation" aria-hidden="true">
            <use href="/icons.svg#social-icon"></use>
          </svg>
          <h2>Social links here</h2>
          <p>Github/discord/canvas?</p>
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
                Canvas?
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
