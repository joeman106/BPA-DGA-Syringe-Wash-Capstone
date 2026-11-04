import { useState } from 'react'
import '../styling/ComponentInputForm.css'
import { componentTemplate } from '../data/componentTemplate.js'
import { categories } from '../data/categories.js'

function ComponentInputForm(){
    //Initialize new component manifest entry state via useState and the component template
    //for initial values.
    const [manifestEntry, setManifestEntry] = useState(
        () => ({ ...componentTemplate})
    )

    //Generic entry change handler, when new input of any type (categorical, numeric, text)
    //is inputted, the handler is called with the name, value, and type of value and uses the
    //manifest entry set state value to modify it
    const entryChangeHandler = (entry) => {
        const { name, value, type } = entry.target;
        setManifestEntry(prev => ({
            ...prev,
            [name]: type === "number"
            ? (value === ""?"": Number(value))
            : value
        }));
    };

    const handleSubmit = (event) => {
        event.preventDefault();
    };

    return(
        <form className="component-input-form" onSubmit={handleSubmit}>
           <div className='form-field'>
            <label htmlFor='component-name'>Component Name </label>
            <input
                id="component-id"
                name="name"
                type="text"
                placeholder="e.g Solenoid Valve"
                value={manifestEntry.name}
                onChange={entryChangeHandler}
                />
           </div>

           <div className='form-field'>
                <label htmlFor='component-status'>Planned or Actual Purchase? </label>
                <select
                    id="id" 
                    name="status"
                    value={manifestEntry.status}
                    onChange={entryChangeHandler}
                >
                    <option value="planned">Planned Purchase</option>
                    <option value="actual">Actual Purchase</option>
                </select>
           </div>

           <div className='form-field'>
                <label htmlFor='component-category'>Component Category? </label>
                <select
                    id="id"
                    name="category"
                    value={manifestEntry.category}
                    onChange={entryChangeHandler}
                >
                    <option value= "sensors">Sensors</option>
                    <option value= "wiring">Wiring</option>
                    <option value= "controllers">Controllers</option>
                    <option value= "pcbs">PCBs</option>
                    <option value= "pumps-valves">Pumps/Valves</option>
                    <option value= "machining">Machining (Inc. Material Costs)</option>
                    <option value= "misc">Misc</option>
                </select>
           </div>

            <div className='form-field'>
                <label htmlFor='component-quantity'>Planned/Actual Purchase Quantity </label>
                <input
                    id="id"
                    name="quantity"
                    min="1"
                    step="1"
                    value={manifestEntry.quantity}
                    onChange={entryChangeHandler}
                />
           </div>

            <div className='form-field'>
                <label htmlFor='est-unit-price'>Estimated Price Per Unit (If a Planned Purchase) $</label>
                <input
                    id="id"
                    name="estUnitPriceCents"
                    min="0"
                    step="0.01"
                    value={manifestEntry.estUnitPriceCents}
                    onChange={entryChangeHandler}
                />
           </div>

            <div className='form-field'>
                <label htmlFor='act-unit-price'>Actual Price Per Unit (If an Actual Purchase) $</label>
                <input
                    id="id"
                    name="actUnitPriceCents"
                    min="0"
                    step="0.01"
                    value={manifestEntry.actUnitPriceCents}
                    onChange={entryChangeHandler}
                />
           </div>

            <div className='form-field'>
                <label htmlFor='component-category'>URL/Link to Component Docs (If Available) </label>
                <input
                    id="id"
                    name="componentDocURL"
                    type="text"
                    value={manifestEntry.componentDocURL}
                    onChange={entryChangeHandler}
                />
           </div>
        </form>
    )
}

export default ComponentInputForm;