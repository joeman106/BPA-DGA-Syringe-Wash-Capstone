import { useState } from 'react';
import { PieChart, Pie, Tooltip } from 'recharts';

function BudgetChart({
    budgetData,
    catPurchased,
    catPlanned
}) {
    // Track current data display in pi chart
    const [selectedStatus, setSelectedStatus] = useState(null);

    //Determine which dataset to display (Full overview vs categorical spending)
    const displayedData =
        selectedStatus === "Purchased" ? catPurchased :
        selectedStatus === "Planned" ? catPlanned :
        budgetData;

    return (
        <>  
            {selectedStatus !== null && (
                <button onClick={() => setSelectedStatus(null)}>
                    Back to Budget Overview
                </button>
            )}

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
                        if (selectedStatus === null) {
                            const category = data.payload.name;

                            if (category === "Purchased" || category === "Planned") {
                                setSelectedStatus(category);
                            }
                        }
                    }}
                />
                <Tooltip />
            </PieChart>
        </>
    );
}

export default BudgetChart;